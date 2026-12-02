# [Events]
## Roblox style event system that is easy to use and thread safe

## Components : 

### Events [namepsace] : Contains EventLoop, Connection, and Event classes
### Events::EventLoop : Handles event call functions and makes events run in their respective thread
### Events::Event : Basic event object that can fire events, recieve events, connect to events, and disconnect.

### [EXAMPLE]
```c++
#include <iostream>
#include <string>
#include <latch>
#include <thread>
#include "EVENTS.h>

int main() {

    Events::Event<int, std::string> coolEvent;

    std::latch ready(1);
    
    std::thread coolThread([&]() {
        coolEvent.onEvent([](const int a, const std::string& b) {
            std::cout << a << " -> " << b << '\n';
        });
        
        ready.count_down();
        Events::EventLoop::run();
    });

    ready.wait();
    
    coolEvent.fireEvent(9, "un-cool");
    
    Events::EventLoop::stopAll();
    if (coolThread.joinable()) {
        coolThread.join();
    }

    return 0;
}
```

## More examples in repo