#include <iostream>
#include <cstring>
using namespace std;

class Demo
{
    string *name;
    int *num;
    char * chname;
    public:
    Demo()
    {
        cout<<"In default constructor"<<endl;
    }
    Demo(char* val) //(int val)
    {
        chname = new char[strlen(val)+1];
        strcpy(chname,val);
        // num = new int(val);
        // name = new string(val);
        
    }
    
    Demo(Demo &obj)
    {
        chname = new char[strlen(obj.chname)+1];
        strcpy(chname, obj.chname);
        // name = new int(*obj.num);
        // name = new string(*obj.name);
    }
    
    void display()
    {
        cout<<"Value of num is: "<<chname<<endl;
    }
    ~Demo()
    {
        delete []chname;
    }
};

int main()
{
    Demo obj;
    Demo obj2("Sagar");
    Demo obj3(obj2);
    obj2.display();
    obj3.display();

    return 0;
}