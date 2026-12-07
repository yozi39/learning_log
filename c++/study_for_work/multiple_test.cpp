#include<bits/stdc++.h>
#ifdef _WIN32
#include <windows.h>
#endif
using namespace std;


class person{
public:
    virtual void Buyticket(){
        cout<<"人\n";
    }
};

class student:public person{
public:
    void Buyticket() override{
        cout<<"学生\n";
    }
};

class soilder:public person{
public:
    void Buyticket() override{
        cout<<"军人\n";
    }
};

void func(person* ptr){
    ptr->Buyticket();
}

int main(){
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    person a;
    student b;
    soilder c;

    func(&a);
    func(&b);
    func(&c);
}