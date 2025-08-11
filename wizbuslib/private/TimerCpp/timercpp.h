#include <iostream>
#include <thread>
#include <chrono>
#include <atomic>
#include <functional>

using funcCallback=std::function<void()>;
class Timer {
	std::atomic<bool> active{true};
	
    public:
        void setTimeout(funcCallback function, int delay);
        void setInterval(funcCallback function, int interval);
        void stop();

};

void Timer::setTimeout(funcCallback function, int delay) {
    active = true;
    std::thread t([=]() {
        if(!active.load()) return;
        std::this_thread::sleep_for(std::chrono::milliseconds(delay));
        if(!active.load()) return;
        function();
    });
    t.detach();
}

void Timer::setInterval(funcCallback function, int interval) {
    active = true;
    std::thread t([=]() {
        while(active.load()) {
            std::this_thread::sleep_for(std::chrono::milliseconds(interval));
            if(!active.load()) return;
            function();
        }
    });
    t.detach();
}

void Timer::stop() {
    active = false;
}
