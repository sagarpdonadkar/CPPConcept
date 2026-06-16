/******************************************************************************

Welcome to GDB Online.
GDB online is an online compiler and debugger tool for C, C++, Python, Java, PHP, Ruby, Perl,
C#, OCaml, VB, Swift, Pascal, Fortran, Haskell, Objective-C, Assembly, HTML, CSS, JS, SQLite, Prolog.
Code, Compile, Run and Debug online from anywhere in world.

*******************************************************************************/
#include <iostream>
#include <memory>
using namespace std;

class demo
{
    public:
    int i, j;
    demo(int a, int b) : i(a), j(b)
    {
        
    }
};
int main()
{
    shared_ptr<demo> sp1(new demo(10,20));
    shared_ptr<demo> sp2 = make_shared<demo>(20,30);
    shared_ptr<demo> sp3(sp2);
    
    cout<<sp3.use_count()<<endl;;
    
    weak_ptr<demo> wp1(sp2);
    
    unique_ptr<demo> up1(new demo(10,20));
    unique_ptr<demo> up2 = make_unique<demo>(20,30);
    std::cout<<"Hello World";

    return 0;
}