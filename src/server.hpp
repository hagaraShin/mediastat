#pragma once
#include "main.hpp"
#include <boost/asio.hpp>
#include <boost/beast.hpp>
#include <memory>

namespace beast = boost::beast;
namespace http = beast::http;
class Server {
public:
  Server(boost::asio::io_context &io, uint16_t port, std::shared_ptr<Stats> stats);
  ~Server();

private:
  boost::asio::ip::tcp::acceptor acceptor_;
  std::shared_ptr<Stats>stats;
  void accept();
};


class Session : public std::enable_shared_from_this<Session> {
public:
  Session(boost::asio::ip::tcp::socket socket, std::shared_ptr<Stats> stats);

  void run();

private:
  boost::asio::ip::tcp::socket socket_;
  beast::flat_buffer buffer_;

  std::shared_ptr<Stats>stats;
  http::request<http::string_body> req_;
  http::response<http::string_body> res_;

  void read_request();

  void handle_request();

  void write_response();
};
