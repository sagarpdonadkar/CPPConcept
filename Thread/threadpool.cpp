#include<iostream>
#include<thread>
#include<mutex>
#include<condition_variable>
#include<functional>
#include<queue>

using namespace std;

class ThreadPool
{
    private:
    condition_variable cv;
    bool stop;
    std::mutex mtx;
    vector<thread> worker;
    queue<function<void()>> tasks;

    public:
    ThreadPool(int threadCount):stop(false)
    {
        for (size_t i = 0; i < threadCount; i++)
        {
            worker.emplace_back([this]{
                while(true)
                {
                    function<void()> task;
                    {
                        unique_lock<mutex> lock(mtx);
                        cv.wait(lock,[=]{return stop||!tasks.empty();});
                        if(stop && tasks.empty())
                        {
                            return;
                        }
                        task = move(tasks.front());
                        tasks.pop();
                    }
                    task();
                }
            });
        }
        


    }

    void enqueue(function<void()> task)
    {
        {
            lock_guard<std::mutex> lock(mtx);
            tasks.emplace(move(task));
        }
        cv.notify_one();
    }
    ~ThreadPool()
    {
        {
            unique_lock<mutex> lock(mtx);
            stop = true;
        }
        cv.notify_all();
        for(auto &thread : worker)
        {
            thread.join();
        }
    }


};

int main()
{
    ThreadPool pool(4);
    for (size_t i = 0; i < 4; i++)
    {
        pool.enqueue([i]{
            cout<<"Task is running : "<<i<<" Thread id : "<<this_thread::get_id()<<endl;
            this_thread::sleep_for(chrono::seconds(2));
            });
    }
    
    return 0;
}