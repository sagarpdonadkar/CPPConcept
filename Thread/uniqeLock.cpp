#include<iostream>
#include<mutex>
#include<thread>

using namespace std;

class LockGuard 
{
    public:
    int num;
    int num2;
    mutex mtx;

    LockGuard()
    {
        num = 0;
        num2 = 0;
    }

    void increment()
    {
        unique_lock<mutex> lock(mtx); // it release mutex automatic if we are not unlocking manually;
        for (int i = 0; i < 10000; i++)
        {
            num ++;
        }
        cout<<num<<endl;
        lock.unlock(); // release mutex 

        cout<<"Hello world"<<endl;
        lock.lock(); // relock mutex for further usage

        lock.release();// relase mutex
    }

    // when to use :
    // when we dont want to lock mutex immidiatly. 
    // When we want to lock 2 mutex as same time to avide deadlock.
    // it is like reserve a meeting room for some when time comes we will utilize meeting room
    void increment_defer_lock()
    {
        unique_lock<mutex> lock(mtx,defer_lock); // mutex does not lock only object is created 
        mtx.lock(); // we can use std::lock as well to lock mutex
        for (int i = 0; i < 10000; i++)
        {
            num ++;
        }
        cout<<num<<endl;
        mtx.unlock();
    }

    void increment_try_to_lock1()
    {
        unique_lock<mutex> lock(mtx);
        std::this_thread::sleep_for(chrono::seconds(5));
        cout<<"lock 1 execute and mutex will release"<<endl;

    }
    void increment_try_to_lock2()
    {
        std::this_thread::sleep_for(chrono::seconds(1));
        unique_lock<mutex> lock(mtx,try_to_lock); // try to lock the mutex is not then it will skip that activity and procced for further action
        if (lock.owns_lock())
        {
            cout<<"got mutex"<<endl;
        }
        else 
        {
            cout<<"mutex is busy"<<endl;
        }
    }

    void increment_adopt_lock()
    {
        mtx.lock();
        unique_lock<mutex> lock(mtx,adopt_lock); // it will take care of mutex, even it is locked by std::lock adopt lock will make sure to unlock mutex and this will prevent deadlock
        cout<<"adopt lock will take care of mutex"<<endl;
    }

    //it use when we are working with old API like C API
    void increment_release()
    {
        unique_lock<mutex> lock(mtx);
        std::mutex *m1 = lock.release(); // transfer ownership to raw pointer
        m1->unlock();
        cout<<"adopt lock will take care of mutex"<<endl;
    }

};

int main()
{
    LockGuard obj;
    // normal lock
    thread t1(&LockGuard::increment,&obj);
    thread t2(&LockGuard::increment,&obj);
    t1.join();
    t2.join();

    // defer lock
    thread t3(&LockGuard::increment_defer_lock,&obj);
    thread t4(&LockGuard::increment_defer_lock,&obj);
    t3.join();
    t4.join();

    // try to lock
    thread t5(&LockGuard::increment_try_to_lock1,&obj);
    thread t6(&LockGuard::increment_try_to_lock2,&obj);
    t5.join();
    t6.join();

    // adopt lock 
    thread t7(&LockGuard::increment_adopt_lock,&obj);
    t7.join();


    return 0;
}