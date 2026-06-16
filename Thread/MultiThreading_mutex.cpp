#include<iostream>
#include<thread>
#include<mutex>
using namespace std;


class Mthread
{
    public:
    mutex mtx;
    int num;
    
    Mthread()
    {
        num =0;
    }

    void doMath()
    {
        mtx.lock();
        for(int i =0; i<10000;i++)
        {
            num++;
        }
        std::cout << num << std::endl;
        mtx.unlock();
    }

};

int main()
{
    Mthread obj;

    thread t1(&Mthread::doMath, &obj);
    thread t2(&Mthread::doMath, &obj);
    
    t1.join();
    t2.join();
    return 0;
}