#include<bits/stdc++.h>
using namespace std;
#define qp '\n'

void solve(){
    int n,m;
    cin>>n>>m;

    int len=n/2;
    int k=n-len;

    if(n==1){
        cout<<0<<qp;
        return;
    }

    cout<<k<<qp;
    for(int i=2;i<=k+1;i++){
        cout<<i<<" "<<i+len-1<<qp;
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;cin>>T;
    while(T--)solve();
}