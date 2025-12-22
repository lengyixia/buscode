import threading
import time

# 自定义定时器类型，使用独立线程来执行定时任务
# 该线程可以在指定次数后停止，或者无限循环执行任务

class TimerThread(threading.Thread):
    def __init__(self, function_name,num,period):
        super().__init__()
        self.num = num
        print("33333")
        self.function_name = function_name
        self.period = period
        self._stop_thread = False
        if num==0:
            self._run_forever = True
        else:
            self._run_forever = False
    
    def run(self):
        while self.num > 0 or self._run_forever:
            print("Example function executed.",self.num)
            self.function_name()
            self.num -= 1
            time.sleep(self.period)
            if self._stop_thread:
                print("TimerThread stopped by request.")
                break

    def stop(self):
        self._stop_thread = True
        print("TimerThread stopped.")


def example_function():
    print("Example function executed.")

if __name__ == "__main__":
    thread = TimerThread(example_function,3,1)
    thread.start()
    thread.join()