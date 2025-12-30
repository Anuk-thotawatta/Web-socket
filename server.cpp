#include <websocketpp/config/asio_no_tls.hpp>
#include <websocketpp/server.hpp>

#include <iostream>

typedef websocketpp::server<websocketpp::config::asio> server;
using websocketpp::connection_hdl;

server ws;

void on_message(connection_hdl hdl, server::message_ptr msg) {
    std::cout << "Received: " << msg->get_payload() << std::endl;

    ws.send(hdl, "Echo: " + msg->get_payload(),
            websocketpp::frame::opcode::text);
}

int main() {
    ws.init_asio();
    ws.set_message_handler(&on_message);

    ws.listen(8080);
    ws.start_accept();

    std::cout << "WebSocket server running on ws://localhost:8080\n";
    ws.run();
}
