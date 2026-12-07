#include<bits/stdc++.h>
using namespace std;

const int N=25;
int f[N][N];

int sg(int o,int e){
    if(f[o][e]!=-1)return f[o][e];

    unordered_set<int> mp;

    for(int a=0;a<=o;a++){
        for(int b=0;b<=e;b++){
            if(a+b==0)continue;

            if(a+b==1 || a%2==0){
                mp.insert(sg(o-a,e-b));
            }
        }
    }

    for(int i=0;;i++){
        if(!mp.count(i))
            return f[o][e]=i;
    }
}

int main(){
    memset(f,-1,sizeof f);

    cout<<"o/e ";
    for(int e=0;e<=20;e++)cout<<e<<" ";
    cout<<'\n';

    for(int o=0;o<=20;o++){
        cout<<o<<"   ";
        for(int e=0;e<=20;e++){
            cout<<(sg(o,e)? 1:0)<<" ";
        }
        cout<<'\n';
    }
}