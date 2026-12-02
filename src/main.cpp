#include <iostream>
#include "EVENTS.h"
#include <thread>
#include <string>
#include <latch>

int main() {
    Events::Event<int> counterEvent;
    Events::Event<std::string> displayRand;

    std::latch ready(1);

    std::thread th1([&]() {
        counterEvent.onEvent([](const int x) {
            std::cout << x << '\n';
        });
        displayRand.onEvent([](const std::string& rand) {
            std::cout << rand << '\n';
        });

        Events::Connection connection;
        connection = displayRand.connect([&connection](const std::string& rand) {
            std::cout << "Connection ran ONCE\n";
            connection.disconnect();
        });

        displayRand.once([](const std::string& rand) {
            std::cout << "Once event ran ONCE\n";
        });

        ready.count_down();
        Events::EventLoop::run();
    });

    ready.wait();

    for (int i = 0; i < 10; i++) {
        counterEvent.fireEvent(i + 1);
        displayRand.fireEvent("cool -> " + std::to_string(i + 1));
    }

    Events::EventLoop::stopAll();
    if (th1.joinable()) {
        th1.join();
    }

    return 0;
}
