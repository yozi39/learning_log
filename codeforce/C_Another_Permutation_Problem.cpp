#include<iostream>
using namespace std;
typedef long long LL;

int n;

void solve(){
    cin>>n;

    LL ret = 0;
    for(LL i=1;i<=n-2;i++)ret+=i*i;
    ret+=n*(n-1);
    cout<<ret<<'\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;cin>>t;
    while(t--)solve();
}