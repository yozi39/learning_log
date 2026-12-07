#include<bits/stdc++.h>
using namespace std;
typedef long long LL;

const int N=1e6+10;
int T,n,x;


//操作一是*2   操作二是单个*x;

int main(){
    cin>>T;
    while(T--){
        cin>>n>>x;
        int sum=0;
        if(n%(2*x)==0){
            cout<<"Yes";
        }
        else if(n & (n-1)==0){
            cout<<"Yes";
        }
        else{
            cout<<"No";
        }

        

        cout<<'\n';
    }
}