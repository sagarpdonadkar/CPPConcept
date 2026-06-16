#include<iostream>
#include<thread>
#include<mutex>
#include<condition_variable>

using namespace std;

class CondtionalVariable
{
    public:
    int money;
    condition_variable cv;
    mutex mtx;

    CondtionalVariable()
    {
        money = 200;
    }

    void deposit(int depositmoney)
    {
        lock_guard<mutex> lg(mtx);
        if(depositmoney>0)
        {
            money = money + depositmoney;
            cout<<"money has been deposited : "<<depositmoney<<endl;
        }

        cout<<"Current balance is : "<<money<<endl;
        cv.notify_one();

    }

    void withdraw(int withdrawmoney)
    {
        unique_lock<mutex> ul(mtx);
        cv.wait(ul,[=] {return (money!= 0)? true:false;});

        if(withdrawmoney<= money)
        {
            money = money - withdrawmoney;
            cout<<"money has been withdraw : "<<withdrawmoney<<endl;
            cout<<"Balance after withdraw is : "<<money<<endl;
        }
        else{
            cout<<"money can not withdraw due to insufficiant balance"<<endl;
            cout<<"Current balance is : "<<money<<endl;
        }
    }

};

int main()
{
    CondtionalVariable obj;

    thread t1(&CondtionalVariable::withdraw,&obj, 600);
    thread t2(&CondtionalVariable::deposit,&obj, 500);

    t1.join();
    t2.join();
    return 0;
}