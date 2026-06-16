#include<iostream>
using namespace std;
class Vehical
{
    public:
    virtual void start() = 0;
    virtual ~Vehical()
    {

    }
};

class car : public Vehical
{
    public:
    void start()
    {
        std::cout<<"Car stated"<<std::endl;
    }
};

class bike :public Vehical
{
    public:
    void start()
    {
        std::cout<<"bike stated"<<std::endl;
    }
};

class VehicalFactory
{
    public:
    static Vehical* createVehical(string name)
    {
        if("car" == name)
        {
            return new car;
        }

        if("bike" == name)
        {
            return new bike;
        }
        return nullptr;
    }
};

int main()
{
    Vehical* v1 = VehicalFactory::createVehical("bike");
    v1->start();
    Vehical* v2 = VehicalFactory::createVehical("car");
    v2->start();

    delete v1, v2;
    return 0;
}