/******************************************************************************

Welcome to GDB Online.
GDB online is an online compiler and debugger tool for C, C++, Python, Java, PHP, Ruby, Perl,
C#, OCaml, VB, Swift, Pascal, Fortran, Haskell, Objective-C, Assembly, HTML, CSS, JS, SQLite, Prolog.
Code, Compile, Run and Debug online from anywhere in world.

*******************************************************************************/
#include <iostream>
using namespace std;

class Overload
{
  int i,j;
  public:
  Overload()
  {
      
  }
  Overload(int v1, int v2):i(v1),j(v2)
  {
      
  }
  Overload operator ++ (int)
  {
      cout<<"post is called"<<endl;
      Overload newObj;
      newObj.i = i++;
      newObj.j = j++;
      return newObj;
  }
  
  Overload operator ++ ()
  {
      Overload newObj;
      newObj.i = ++i;
      newObj.j = ++j;
      return newObj;
  }
  
  void display()
  {
      cout<<i<<" i ,j "<<j<<endl;
  }
};

int main()
{
    Overload obj(10,20);
    obj.display();
    Overload obj2 = ++obj;
    obj2.display();
    Overload obj3 = obj++;
    obj3.display();

    return 0;
}