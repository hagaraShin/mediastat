#include <boost/asio/io_context.hpp>
#include <boost/asio/ip/tcp.hpp>
#include <boost/asio/steady_timer.hpp>
#include <boost/filesystem/directory.hpp>
#include <boost/filesystem/exception.hpp>
#include <boost/filesystem/operations.hpp>
#include <boost/filesystem/path.hpp>
#include <boost/json/array.hpp>
#include <boost/json/object.hpp>
#include <boost/system/detail/error_code.hpp>
#include <chrono>
#include <cstdlib>
#include <exception>
#include <fstream>
#include <iostream>

#include <boost/asio.hpp>
#include <boost/filesystem.hpp>
#include <boost/json.hpp>
#include <memory>
#include <ostream>
#include <shared_mutex>
#include <sstream>
#include <string>
#include <thread>
#include <unordered_set>
#include <vector>

#include "main.hpp"
#include "server.hpp"

using boost::asio::io_context;
using boost::filesystem::path;
using boost::filesystem::recursive_directory_iterator;
using boost::filesystem::relative;
using std::endl;
using std::ofstream;
using std::string;

using tcp = boost::asio::ip::tcp;

using namespace std::chrono_literals;

Stats::Stats(path workdir, io_context &io, unsigned long long interval)
    : timer(io) {
  this->workdir = workdir;
  this->first_run();
}

void Stats::read_new() {
  recursive_directory_iterator it(workdir.string());
  recursive_directory_iterator end;

  boost::system::error_code ec;
  while (it != end) {
    try {
      auto entry = *it;
      auto filename = entry.path().filename().string();
      if (filename[0] == '.' && entry.is_directory()) {
        it.disable_recursion_pending();

      } else if (entry.is_regular_file()) {

        const auto p = entry.path();
        this->push_path(relative(p, workdir));
      }

      it.increment(ec);
      if (ec)
        ec.clear();

    } catch (std::exception e) {
      continue;
    }
  }
  boost::json::object res;
  res["images"].emplace_array();
  for (auto img : this->images) {
    res["images"].as_array().emplace_back(img);
  }
  res["video"].emplace_array();
  for (auto vid : this->video) {
    res["video"].as_array().emplace_back(vid);
  }
  res["audio"].emplace_array();
  for (auto aud : this->audio) {
    res["audio"].as_array().emplace_back(aud);
  }
  this->write_lock();
  this->res_json = res;
}

void Stats::write(std::ostream &out) {
  this->write_lock();
  out << this->res_json << endl;
}

void Stats::push_path(path p) {
  if (video_extensions.count(p.extension().string())) {
    this->video.push_back(p.string());
  } else if (audio_extensions.count(p.extension().string())) {
    this->audio.push_back(p.string());
  } else if (image_extensions.count(p.extension().string())) {
    this->images.push_back(p.string());
  }
}

void Stats::schedule() {
  this->timer.expires_after(std::chrono::seconds(this->seconds));
  this->timer.async_wait([this](const boost::system::error_code &ec) {
    this->read_new();
    this->schedule();
  });
}
void Stats::first_run() {
  this->timer.expires_after(100ms);
  this->timer.async_wait([this](const boost::system::error_code &ec) {
    ofstream media(this->workdir / ".media_files");
    this->read_new();
    this->write(media);
    this->schedule();
  });
}
std::shared_lock<std::shared_mutex> Stats::read_lock() {
  return std::shared_lock(this->lock_);
}
std::unique_lock<std::shared_mutex> Stats::write_lock() {
  return std::unique_lock(this->lock_);
}

int main(int argc, char **argv) {
  io_context stat_io;
  path workdir(getenv("HOME"));
  unsigned long long seconds = 5;
  if (argc >= 2) {
    workdir = path(argv[1]);
  }
  if (argc >= 3) {
    try {
      seconds = std::stoull(argv[2]);
    } catch (std::exception e) {
    }
  }
  auto stats = std::make_shared<Stats>(workdir, stat_io, seconds);
  io_context http_io;
  Server serv(http_io, 1234, stats);
  std::thread http([&] { http_io.run(); });
  std::thread http2([&] { http_io.run(); });
  stat_io.run();
}
