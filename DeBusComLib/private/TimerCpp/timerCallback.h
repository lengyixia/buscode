#ifndef TIMERCALLBACK_H
#define TIMERCALLBACK_H

#include <functional>
#include <future>
#include <thread>
#include <mutex>
#include <memory>
typedef std::function<void()> FCallback;
class TimerClock {
public:
    TimerClock(uint32_t delay,FCallback cb){
        delay_in_seconds=delay;
        fcb=cb;
    }
    ~TimerClock(){
        stop();
    }

    void stop() {
        if(!timer_future.valid())
            return;
        std::lock_guard<std::mutex> lock(timer_mutex);
        is_running = false;
        timer_future.wait();
    }

    void start() {
        std::lock_guard<std::mutex> lock(timer_mutex);
        is_running = true;
        timer_future = std::async(std::launch::async, [this]() {
            for (uint32_t i = 0; i < delay_in_seconds; ++i) {
                std::this_thread::sleep_for(std::chrono::milliseconds(1));
                if (!is_running) {
                    return;
                }
            }
            if (is_running) {
                fcb();
            }
        });
    }

    void reStart(){
        stop();
        start();
    }

private:
    std::mutex timer_mutex;
    std::future<void> timer_future;
    bool is_running = false;
    uint32_t delay_in_seconds;
    FCallback fcb;
};

using Ptime=std::unique_ptr<TimerClock>;
#endif // TIMERCALLBACK_H
