#include <mosquitto.h>

#include <chrono>
#include <csignal>
#include <cstring>
#include <iostream>
#include <stdexcept>
#include <string>
#include <thread>

namespace {

volatile std::sig_atomic_t g_running = 1;

void handle_signal(int) {
    g_running = 0;
}

void check_rc(int rc, const std::string& action) {
    if (rc != MOSQ_ERR_SUCCESS) {
        throw std::runtime_error(action + ": " + mosquitto_strerror(rc));
    }
}

void on_connect(mosquitto* client, void* userdata, int rc) {
    const auto* topic = static_cast<const char*>(userdata);
    if (rc != 0) {
        std::cerr << "connect failed: " << mosquitto_connack_string(rc) << std::endl;
        g_running = 0;
        return;
    }

    const int sub_rc = mosquitto_subscribe(client, nullptr, topic, 1);
    if (sub_rc != MOSQ_ERR_SUCCESS) {
        std::cerr << "subscribe failed: " << mosquitto_strerror(sub_rc) << std::endl;
        g_running = 0;
        return;
    }

    std::cout << "subscribed to topic: " << topic << std::endl;
}

void on_message(mosquitto*, void*, const mosquitto_message* msg) {
    std::string payload;
    if (msg->payload != nullptr && msg->payloadlen > 0) {
        payload.assign(static_cast<const char*>(msg->payload), msg->payloadlen);
    }

    std::cout << "topic=" << msg->topic
              << " qos=" << msg->qos
              << " retain=" << msg->retain
              << " payload=" << payload << std::endl;
}

}  // namespace

int main(int argc, char* argv[]) {
    const std::string host = argc > 1 ? argv[1] : "127.0.0.1";
    const int port = argc > 2 ? std::stoi(argv[2]) : 1883;
    const std::string topic = argc > 3 ? argv[3] : "demo/native/topic";
    const int keepalive = 60;

    std::signal(SIGINT, handle_signal);
    std::signal(SIGTERM, handle_signal);

    check_rc(mosquitto_lib_init(), "mosquitto_lib_init");

    mosquitto* client = mosquitto_new("cpp-native-sub", true, const_cast<char*>(topic.c_str()));
    if (client == nullptr) {
        mosquitto_lib_cleanup();
        std::cerr << "failed to create mosquitto client" << std::endl;
        return 1;
    }

    mosquitto_connect_callback_set(client, on_connect);
    mosquitto_message_callback_set(client, on_message);

    int exit_code = 0;
    try {
        check_rc(mosquitto_connect(client, host.c_str(), port, keepalive), "mosquitto_connect");
        check_rc(mosquitto_loop_start(client), "mosquitto_loop_start");

        std::cout << "waiting for messages on " << host << ':' << port << std::endl;
        while (g_running != 0) {
            std::this_thread::sleep_for(std::chrono::milliseconds(200));
        }

        const int disconnect_rc = mosquitto_disconnect(client);
        if (disconnect_rc != MOSQ_ERR_SUCCESS) {
            std::cerr << "disconnect warning: " << mosquitto_strerror(disconnect_rc) << std::endl;
        }

        const int loop_stop_rc = mosquitto_loop_stop(client, false);
        if (loop_stop_rc != MOSQ_ERR_SUCCESS) {
            std::cerr << "loop stop warning: " << mosquitto_strerror(loop_stop_rc) << std::endl;
        }
    } catch (const std::exception& ex) {
        std::cerr << ex.what() << std::endl;
        exit_code = 1;
    }

    mosquitto_destroy(client);
    mosquitto_lib_cleanup();
    return exit_code;
}