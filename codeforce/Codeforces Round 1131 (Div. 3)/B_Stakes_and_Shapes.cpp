#include<bits/stdc++.h>
using namespace std;

#define qp '\n'

int a,b,c;

void solve(){
    cin>>a>>b>>c;

    char ch;
    if(a>=b && a>=c)ch = 'R';
    else if(b>=a && b>=c)ch = 'S';
    else ch = 'P';

    for(int i=1;i<=a+b+c;i++){
        if(ch=='R')cout<<'P';
        else if(ch=='S')cout<<'R';
        else cout<<'S';
    }
    cout<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;cin>>t;
    while(t--)solve();
}