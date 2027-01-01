#define CATCH_CONFIG_MAIN
#include <catch2/catch.hpp>
#include "../simple_websocket.hpp"
#include <Poco/Net/HTTPRequestHandler.h>
#include <Poco/Net/HTTPRequestHandlerFactory.h>
#include <Poco/Net/HTTPServer.h>
#include <Poco/Net/HTTPServerParams.h>
#include <Poco/Net/HTTPServerRequest.h>
#include <Poco/Net/HTTPServerResponse.h>
#include <Poco/Net/NetException.h>
#include <Poco/Net/ServerSocket.h>
#include <Poco/Net/StreamSocket.h>
#include <Poco/ThreadPool.h>

struct TestFrameHandler final : SimpleWebSocket::FrameHandler {
  explicit TestFrameHandler(std::vector<std::string>& messages) : messages_(messages) {}

  void handlePing(const SimpleWebSocket::PingFrame &pingFrame) override {
    messages_.emplace_back(pingFrame.value());
  }

  void handlePong(const SimpleWebSocket::PongFrame &pongFrame) override {
    messages_.emplace_back(pongFrame.value());
  }

  void handleText(const SimpleWebSocket::TextFrame &textFrame) override {
    messages_.emplace_back(textFrame.value());
  }

  void handleBinary(const SimpleWebSocket::BinaryFrame &binaryFrame) override {
    std::stringstream ss;
    for (const auto& c : binaryFrame.value()) {
      ss << c;
    }
    messages_.emplace_back(ss.str());
  }

  void handleClose(const SimpleWebSocket::CloseFrame &closeFrame) override {
    messages_.emplace_back(closeFrame.value());
  }

  void handleUndefined(const SimpleWebSocket::UndefinedFrame &undefinedFrame) override {
    messages_.emplace_back("UNDEFINED");
  }

private:
  std::vector<std::string>& messages_;
};

struct TestFrameParser final : SimpleWebSocket::FrameParser<std::string> {
  std::string handlePing(const SimpleWebSocket::PingFrame &pingFrame) override {
    return pingFrame.value();
  }

  std::string handlePong(const SimpleWebSocket::PongFrame &pongFrame) override {
    return pongFrame.value();
  }

  std::string handleText(const SimpleWebSocket::TextFrame &textFrame) override {
    return textFrame.value();
  }

  std::string handleBinary(const SimpleWebSocket::BinaryFrame &binaryFrame) override {
    std::stringstream ss;
    for (const auto& c : binaryFrame.value()) {
      ss << c;
    }
    return ss.str();
  }

  std::string handleClose(const SimpleWebSocket::CloseFrame &closeFrame) override {
    return closeFrame.value();
  }

  std::string handleUndefined(const SimpleWebSocket::UndefinedFrame &undefinedFrame) override {
    return "";
  }
};

TEST_CASE("Handle PingFrame")
{
  std::vector<std::string> messages;
  SimpleWebSocket::MessageHandler messageHandler{std::make_unique<TestFrameHandler>(messages)};
  SimpleWebSocket::Message message{SimpleWebSocket::PingFrame{"ping"}};
  messageHandler.handle(message);

  REQUIRE(messages.size() == 1);
  CHECK(messages.at(0) == "ping");
}

TEST_CASE("Parse PingFrame")
{
  SimpleWebSocket::MessageParser<std::string> messageParser{std::make_unique<TestFrameParser>()};
  SimpleWebSocket::Message message{SimpleWebSocket::PingFrame{"ping"}};

  CHECK("ping" == messageParser.parse(message));
}

TEST_CASE("Handle PongFrame")
{
  std::vector<std::string> messages;
  SimpleWebSocket::MessageHandler messageHandler{std::make_unique<TestFrameHandler>(messages)};
  SimpleWebSocket::Message message{SimpleWebSocket::PongFrame{"pong"}};
  messageHandler.handle(message);

  REQUIRE(messages.size() == 1);
  CHECK(messages.at(0) == "pong");
}

TEST_CASE("Parse PongFrame")
{
  SimpleWebSocket::MessageParser<std::string> messageParser{std::make_unique<TestFrameParser>()};
  SimpleWebSocket::Message message{SimpleWebSocket::PongFrame{"pong"}};

  CHECK("pong" == messageParser.parse(message));
}

TEST_CASE("Handle TextFrame")
{
  std::vector<std::string> messages;
  SimpleWebSocket::MessageHandler messageHandler{std::make_unique<TestFrameHandler>(messages)};
  SimpleWebSocket::Message message{SimpleWebSocket::TextFrame{"text"}};
  messageHandler.handle(message);

  REQUIRE(messages.size() == 1);
  CHECK(messages.at(0) == "text");
}

TEST_CASE("Parse TextFrame")
{
  SimpleWebSocket::MessageParser<std::string> messageParser{std::make_unique<TestFrameParser>()};
  SimpleWebSocket::Message message{SimpleWebSocket::TextFrame{"text"}};

  CHECK("text" == messageParser.parse(message));
}

TEST_CASE("Handle BinaryFrame")
{
  std::vector<std::string> messages;
  SimpleWebSocket::MessageHandler messageHandler{std::make_unique<TestFrameHandler>(messages)};
  SimpleWebSocket::Message message{SimpleWebSocket::BinaryFrame{{'b', 'i', 'n', 'a', 'r', 'y'}}};
  messageHandler.handle(message);

  REQUIRE(messages.size() == 1);
  CHECK(messages.at(0) == "binary");
}

TEST_CASE("Parse BinaryFrame")
{
  SimpleWebSocket::MessageParser<std::string> messageParser{std::make_unique<TestFrameParser>()};
  SimpleWebSocket::Message message{SimpleWebSocket::BinaryFrame{{'b', 'i', 'n', 'a', 'r', 'y'}}};

  CHECK("binary" == messageParser.parse(message));
}

TEST_CASE("Handle CloseFrame")
{
  std::vector<std::string> messages;
  SimpleWebSocket::MessageHandler messageHandler{std::make_unique<TestFrameHandler>(messages)};
  SimpleWebSocket::Message message{SimpleWebSocket::CloseFrame{"close"}};
  messageHandler.handle(message);

  REQUIRE(messages.size() == 1);
  CHECK(messages.at(0) == "close");
}

TEST_CASE("Parse CloseFrame")
{
  SimpleWebSocket::MessageParser<std::string> messageParser{std::make_unique<TestFrameParser>()};
  SimpleWebSocket::Message message{SimpleWebSocket::CloseFrame{"close"}};

  CHECK("close" == messageParser.parse(message));
}

TEST_CASE("Handle UndefinedFrame")
{
  std::vector<std::string> messages;
  SimpleWebSocket::MessageHandler messageHandler{std::make_unique<TestFrameHandler>(messages)};
  SimpleWebSocket::Message message{SimpleWebSocket::UndefinedFrame{}};
  messageHandler.handle(message);

  REQUIRE(messages.size() == 1);
  CHECK(messages.at(0) == "UNDEFINED");
}

TEST_CASE("Parse UndefinedFrame")
{
  SimpleWebSocket::MessageParser<std::string> messageParser{std::make_unique<TestFrameParser>()};
  SimpleWebSocket::Message message{SimpleWebSocket::UndefinedFrame{}};

  CHECK(messageParser.parse(message).empty());
}

TEST_CASE("Handle Mixed Frames")
{
  std::vector<std::string> messages;
  SimpleWebSocket::MessageHandler messageHandler{std::make_unique<TestFrameHandler>(messages)};
  SimpleWebSocket::Message ping{SimpleWebSocket::PingFrame{"ping"}};
  SimpleWebSocket::Message text{SimpleWebSocket::TextFrame{"text"}};
  SimpleWebSocket::Message close{SimpleWebSocket::CloseFrame{"close"}};
  messageHandler.handle(ping);
  messageHandler.handle(text);
  messageHandler.handle(close);

  REQUIRE(messages.size() == 3);
  CHECK(messages.at(0) == "ping");
  CHECK(messages.at(1) == "text");
  CHECK(messages.at(2) == "close");
}

TEST_CASE("Parse MixedFrames")
{
  SimpleWebSocket::MessageParser<std::string> messageParser{std::make_unique<TestFrameParser>()};
  SimpleWebSocket::Message ping{SimpleWebSocket::PingFrame{"ping"}};
  SimpleWebSocket::Message text{SimpleWebSocket::TextFrame{"text"}};
  SimpleWebSocket::Message close{SimpleWebSocket::CloseFrame{"close"}};

  CHECK("ping" == messageParser.parse(ping));
  CHECK("text" == messageParser.parse(text));
  CHECK("close" == messageParser.parse(close));
}

TEST_CASE("Poco PING_FRAME")
{
  int flags = 137;
  char buf[5] = "ping";
  int size = 4;

  SimpleWebSocket::Message actual = SimpleWebSocket::Poco::fromPoco(flags, buf, size);
  SimpleWebSocket::Message expected = SimpleWebSocket::Message{SimpleWebSocket::PingFrame{"ping"}};
  CHECK(expected == actual);
}

TEST_CASE("Poco PONG_FRAME")
{
  int flags = 138;
  char buf[5] = "pong";
  int size = 4;

  SimpleWebSocket::Message actual = SimpleWebSocket::Poco::fromPoco(flags, buf, size);
  SimpleWebSocket::Message expected = SimpleWebSocket::Message{SimpleWebSocket::PongFrame{"pong"}};
  CHECK(expected == actual);
}

TEST_CASE("Poco TEXT_FRAME")
{
  int flags = 129;
  char buf[5] = "text";
  int size = 4;

  SimpleWebSocket::Message actual = SimpleWebSocket::Poco::fromPoco(flags, buf, size);
  SimpleWebSocket::Message expected = SimpleWebSocket::Message{SimpleWebSocket::TextFrame{"text"}};
  CHECK(expected == actual);
}

TEST_CASE("Poco BINARY_FRAME")
{
  int flags = 130;
  char buf[7] = "binary";
  int size = 6;

  SimpleWebSocket::Message actual = SimpleWebSocket::Poco::fromPoco(flags, buf, size);
  SimpleWebSocket::Message expected = SimpleWebSocket::Message{SimpleWebSocket::BinaryFrame{{'b', 'i', 'n', 'a', 'r', 'y'}}};
  CHECK(expected == actual);
}

TEST_CASE("Poco CLOSE_FRAME")
{
  int flags = 136;
  char buf[6] = "close";
  int size = 5;

  SimpleWebSocket::Message actual = SimpleWebSocket::Poco::fromPoco(flags, buf, size);
  SimpleWebSocket::Message expected = SimpleWebSocket::Message{SimpleWebSocket::CloseFrame{"close"}};
  CHECK(expected == actual);
}

TEST_CASE("Poco Undefined")
{
  int flags = 0;
  char buf[1] = "";
  int size = 1;

  SimpleWebSocket::Message actual = SimpleWebSocket::Poco::fromPoco(flags, buf, size);
  SimpleWebSocket::Message expected = SimpleWebSocket::Message{SimpleWebSocket::UndefinedFrame{}};
  CHECK(expected == actual);
}

using Bytes = std::vector<char>;
using ReceiveResult = decltype(std::declval<SimpleWebSocket::Poco::Wrapper<1024> &>().receive(std::declval<int &>()));
static_assert(std::is_same_v<ReceiveResult, Bytes>);
static_assert(!std::is_convertible_v<ReceiveResult, std::span<char>>);

// Sends the frames selected by the request URI, then waits for the client to close.
struct LoopbackHandler final : Poco::Net::HTTPRequestHandler {
  void handleRequest(Poco::Net::HTTPServerRequest &request, Poco::Net::HTTPServerResponse &response) override {
    try {
      Poco::Net::WebSocket webSocket{request, response};
      webSocket.setReceiveTimeout(Poco::Timespan(5, 0));
      webSocket.setSendTimeout(Poco::Timespan(5, 0));

      const auto send = [&webSocket](const std::string &payload, int flags) {
        webSocket.sendFrame(payload.data(), static_cast<int>(payload.size()), flags);
      };
      const std::string &uri = request.getURI();

      if (uri == "/two") {
        send("first message", Poco::Net::WebSocket::FRAME_TEXT);
        send("second", Poco::Net::WebSocket::FRAME_TEXT);
      } else if (uri == "/types") {
        send("hello", Poco::Net::WebSocket::FRAME_TEXT);
        send(std::string("a\0b", 3), Poco::Net::WebSocket::FRAME_BINARY);
      } else if (uri == "/empty") {
        send("", Poco::Net::WebSocket::FRAME_TEXT);
      } else if (uri == "/oversized") {
        send(std::string(1025, 'x'), Poco::Net::WebSocket::FRAME_TEXT);
      } else if (uri == "/close") {
        webSocket.close();
        return;
      }

      char buffer[16];
      int flags;
      webSocket.receiveFrame(buffer, sizeof(buffer), flags);
    } catch (const Poco::Exception &) {
      // The client side of the test reports any failure this causes.
    }
  }
};

struct LoopbackHandlerFactory final : Poco::Net::HTTPRequestHandlerFactory {
  Poco::Net::HTTPRequestHandler *createRequestHandler(const Poco::Net::HTTPServerRequest &) override {
    return new LoopbackHandler;
  }
};

// Declare before any client, so that the client closes before the server stops.
struct LoopbackServer final {
  LoopbackServer() {
    server_.start();
  }

  ~LoopbackServer() {
    server_.stop();
    pool_.joinAll();
  }

  [[nodiscard]] Poco::UInt16 port() const {
    return socket_.address().port();
  }

private:
  Poco::ThreadPool pool_;
  Poco::Net::ServerSocket socket_{Poco::Net::SocketAddress{"127.0.0.1", 0}};
  Poco::Net::HTTPServer server_{new LoopbackHandlerFactory, pool_, socket_, new Poco::Net::HTTPServerParams};
};

static SimpleWebSocket::Message toMessage(int flags, const Bytes &bytes) {
  return SimpleWebSocket::Poco::fromPoco(flags, bytes.data(), static_cast<int>(bytes.size()));
}

TEST_CASE("Poco Wrapper receive returns data owned by the caller")
{
  const LoopbackServer server;
  const std::string expected = "first message";
  Bytes first;
  {
    auto client = SimpleWebSocket::Poco::wrapper<1024>("127.0.0.1", server.port(), "/two");
    int flags = 0;
    first = client.receive(flags);
    const Bytes second = client.receive(flags);

    CHECK(second == Bytes{'s', 'e', 'c', 'o', 'n', 'd'});
    CHECK(first == Bytes(expected.begin(), expected.end()));
  }

  CHECK(first == Bytes(expected.begin(), expected.end()));
}

TEST_CASE("Poco Wrapper receive returns text and binary frames")
{
  const LoopbackServer server;
  auto client = SimpleWebSocket::Poco::wrapper<1024>("127.0.0.1", server.port(), "/types");

  int flags = 0;
  const auto text = client.receive(flags);
  CHECK(flags == SimpleWebSocket::Poco::TEXT_FRAME);
  CHECK(text == Bytes{'h', 'e', 'l', 'l', 'o'});
  CHECK(toMessage(flags, text) == SimpleWebSocket::Message{SimpleWebSocket::TextFrame{"hello"}});

  const auto binary = client.receive(flags);
  CHECK(flags == SimpleWebSocket::Poco::BINARY_FRAME);
  CHECK(binary == Bytes{'a', '\0', 'b'});
  CHECK(toMessage(flags, binary) == SimpleWebSocket::Message{SimpleWebSocket::BinaryFrame{{'a', '\0', 'b'}}});
}

TEST_CASE("Poco Wrapper receive returns nothing for an empty text frame")
{
  const LoopbackServer server;
  auto client = SimpleWebSocket::Poco::wrapper<1024>("127.0.0.1", server.port(), "/empty");

  int flags = 0;
  const auto result = client.receive(flags);

  CHECK(result.empty());
  CHECK(flags == SimpleWebSocket::Poco::TEXT_FRAME);
  CHECK(toMessage(flags, result) == SimpleWebSocket::Message{SimpleWebSocket::TextFrame{""}});
}

TEST_CASE("Poco Wrapper receive returns nothing when the peer closes")
{
  const LoopbackServer server;
  auto client = SimpleWebSocket::Poco::wrapper<1024>("127.0.0.1", server.port(), "/close");

  int flags = -1;
  const auto result = client.receive(flags);

  CHECK(result.empty());
  CHECK(flags == 0);
}

TEST_CASE("Poco Wrapper receive propagates the oversized frame exception")
{
  const LoopbackServer server;
  auto client = SimpleWebSocket::Poco::wrapper<1024>("127.0.0.1", server.port(), "/oversized");

  int flags = 0;
  CHECK_THROWS_AS(client.receive(flags), Poco::Net::WebSocketException);
}

TEST_CASE("Poco Wrapper receive returns nothing when a non-blocking read has no data")
{
  const LoopbackServer server;
  Poco::Net::StreamSocket socket{Poco::Net::SocketAddress{"127.0.0.1", server.port()}};
  socket.setReceiveTimeout(Poco::Timespan(5, 0));
  Poco::Net::HTTPClientSession session{socket};
  Poco::Net::HTTPRequest request{Poco::Net::HTTPRequest::HTTP_GET, "/silent", Poco::Net::HTTPMessage::HTTP_1_1};
  Poco::Net::HTTPResponse response;
  Poco::Net::WebSocket webSocket{session, request, response};
  // Poco 1.12.4 only reports "no data" as a negative count when the socket under
  // the WebSocket is non-blocking too.
  socket.setBlocking(false);
  webSocket.setBlocking(false);
  SimpleWebSocket::Poco::Wrapper<1024> client{webSocket};

  int flags = 0;
  const auto result = client.receive(flags);

  CHECK(result.empty());
}
