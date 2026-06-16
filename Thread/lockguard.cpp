#include<iostream>
#include<mutex>
#include<thread>

using namespace std;

class LockGuard 
{
    public:
    int num;
    mutex mtx;

    LockGuard()
    {
        num = 0;
    }

    void increment()
    {
        lock_guard<mutex> lock(mtx);
        for (int i = 0; i < 10000; i++)
        {
            num ++;
        }
        cout<<num<<endl;
    }
};

int main()
{
    LockGuard obj;

    thread t1(&LockGuard::increment,&obj);
    thread t2(&LockGuard::increment,&obj);

    t1.join();
    t2.join();
    return 0;
}