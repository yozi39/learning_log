#include<bits/stdc++.h>
using namespace std;

const int N=1e6+10;
long long n,ans=0,t;
int a[N];

int main(){
    cin>>n>>t;
    for(int i=1;i<=n;i++)cin>>a[i];

    for(int i=2;i<=n;i++){
        if(max(a[i],a[i-1])<t){
            ans+=max((long long)0,t-max(a[i],a[i-1]));
        }
    }
    cout<<ans;
}