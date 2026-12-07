#include<bits/stdc++.h>
using namespace std;

const int N=1e6+10;
int a[N];

int main(){
    int n;cin>>n;
    for(int i=1;i<=n;i++)cin>>a[i];
    int c,b;
    int tmp;
    cin>>tmp;
    while(tmp--){
        cin>>c>>b;
        sort(a+c,a+1+b);
    }
    for(int i=1;i<=n;i++)cout<<a[i]<<' ';
}