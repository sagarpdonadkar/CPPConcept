/******************************************************************************

Welcome to GDB Online.
GDB online is an online compiler and debugger tool for C, C++, Python, Java, PHP, Ruby, Perl,
C#, OCaml, VB, Swift, Pascal, Fortran, Haskell, Objective-C, Assembly, HTML, CSS, JS, SQLite, Prolog.
Code, Compile, Run and Debug online from anywhere in world.

*******************************************************************************/
#include <iostream>
#include <cstring>
using namespace std;

class Parent
{
    int i;
  public:
  virtual void fun()
  {
      cout<<"inside parent fun"<<endl;
  }
};
class Chiled:public Parent
{
    public:
    void fun()
    {
        cout<<"inside Chiled fun"<<endl;
    }
};

int main()
{
    Parent * obj = new Chiled();
    obj->fun();
    
    cout<<sizeof(*obj);

    return 0;
}