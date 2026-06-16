#include<iostream>

class One
{
    public:
    One()
    {
        std::cout<<"One\n";
    }

    Virtual ~One()
    {
        std::cout<<"- One\n";
    }
};

class Two : public One
{
    public:
    Two()
    {
        std::cout<<"Two\n";
    }

    ~Two()
    {
        std::cout<<"- Two\n";
    }
};

class Three : public Two
{
    public:
    Three()
    {
        std::cout<<"Three\n";
    }

    ~Three()
    {
        std::cout<<"- Three\n";
    }
};

int main()
{
    One* obj = new Three();
    return 0;
}