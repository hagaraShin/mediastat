
#include <boost/asio.hpp>
#include <boost/beast.hpp>
#include <memory>
#include <sstream>

#include "server.hpp"

namespace asio = boost::asio;

using tcp = asio::ip::tcp;

Session::Session(tcp::socket socket, std::shared_ptr<Stats> stats)
    : socket_(std::move(socket)), stats{stats} {}
void Session::run() { read_request(); }
void Session::read_request() {

  auto self = shared_from_this();

  http::async_read(socket_, buffer_, req_,
                   [self](beast::error_code ec, std::size_t bytes) {
                     if (ec)
                       return;

                     self->handle_request();
                   });
}

void Session::handle_request() {

  res_.version(req_.version());
  res_.set(http::field::server, "Boost.Beast");

  // Route: GET /media_files
  if (req_.method() == http::verb::get && req_.target() == "/media_files") {

    res_.result(http::status::ok);

    res_.set(http::field::content_type, "application/json");

    std::ostringstream str;
    stats->write(str);
    res_.body() = str.str();
  } else {

    res_.result(http::status::not_found);

    res_.set(http::field::content_type, "text/plain");

    res_.body() = "404 Not Found";
  }

  res_.prepare_payload();

  write_response();
}

void Session::write_response() {

  auto self = shared_from_this();

  http::async_write(
      socket_, res_, [self](beast::error_code ec, std::size_t bytes) {
        beast::error_code ignored;

        auto _ = self->socket_.shutdown(tcp::socket::shutdown_send, ignored);
      });
}

// ====================== SERVER ======================

Server::Server(asio::io_context &io, uint16_t port, std::shared_ptr<Stats>stats)
    : acceptor_(io, tcp::endpoint(tcp::v4(), port)), stats(stats) {

  accept();
}

Server::~Server() { acceptor_.close(); }

void Server::accept() {

  acceptor_.async_accept([this](beast::error_code ec, tcp::socket socket) {
    if (!ec) {
      std::make_shared<Session>(std::move(socket), this->stats)->run();
    }

    accept();
  });
}
