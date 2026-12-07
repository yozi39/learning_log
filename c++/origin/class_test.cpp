#include<iostream>
#include<cstdio>
using namespace std;

class Clock{
    private:
        int H,M,S;
    public:
        Clock(int h=0,int m=0,int s=0){
            set_time(h,m,s);
        }
        void set_time(int h=0,int m=0,int s=0){
            H=h;
            M=m;
            S=s;
        }
        void show_time(){
            printf("%d\n%d\n%d\n",H,M,S);
        }
};

int main(void){
    Clock test;
    test.show_time();
    Clock Test(1,2,3);
    Test.show_time();
    Test = Clock();
    Test.show_time();
    //Test.Clock();
}