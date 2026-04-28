#include <mosquitto.h>

#include <cstdlib>
#include <iostream>
#include <stdexcept>
#include <string>

namespace {

void check_rc(int rc, const std::string& action) {
    if (rc != MOSQ_ERR_SUCCESS) {
        throw std::runtime_error(action + ": " + mosquitto_strerror(rc));
    }
}

}  // namespace

int main(int argc, char* argv[]) {
    const std::string host = argc > 1 ? argv[1] : "127.0.0.1";
    const int port = argc > 2 ? std::stoi(argv[2]) : 1883;
    const std::string topic = argc > 3 ? argv[3] : "demo/native/topic";
    const std::string payload = argc > 4 ? argv[4] : "hello from native mqtt c++";
    const int qos = argc > 5 ? std::stoi(argv[5]) : 1;
    const bool retain = argc > 6 ? std::stoi(argv[6]) != 0 : false;
    const int keepalive = 60;

    check_rc(mosquitto_lib_init(), "mosquitto_lib_init");

    mosquitto* client = mosquitto_new("cpp-native-pub", true, nullptr);
    if (client == nullptr) {
        mosquitto_lib_cleanup();
        std::cerr << "failed to create mosquitto client" << std::endl;
        return 1;
    }

    int exit_code = 0;
    try {
        check_rc(mosquitto_connect(client, host.c_str(), port, keepalive), "mosquitto_connect");

        int mid = 0;
        check_rc(
            mosquitto_publish(
                client,
                &mid,
                topic.c_str(),
                static_cast<int>(payload.size()),
                payload.c_str(),
                qos,
                retain),
            "mosquitto_publish");

        check_rc(mosquitto_loop(client, 1000, 1), "mosquitto_loop");
        std::cout << "published message id=" << mid
                  << " topic=" << topic
                  << " payload=" << payload << std::endl;

        const int disconnect_rc = mosquitto_disconnect(client);
        if (disconnect_rc != MOSQ_ERR_SUCCESS) {
            std::cerr << "disconnect warning: " << mosquitto_strerror(disconnect_rc) << std::endl;
        }
    } catch (const std::exception& ex) {
        std::cerr << ex.what() << std::endl;
        exit_code = 1;
    }

    mosquitto_destroy(client);
    mosquitto_lib_cleanup();
    return exit_code;
}