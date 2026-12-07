#include<bits/stdc++.h>
using namespace std;
#define qp '\n'

void solve(){
    int n;cin>>n;
    int l=INT_MAX,r=0;

    for(int i=1;i<=n;i++){
        int x;cin>>x;
        l=min(l,x);
        r=max(r,x);
    }

    int x=l^r,mask=0;
    while(x){
        mask=(mask<<1)|1;
        x>>=1;
    }

    cout<<(r|mask)<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;cin>>T;
    while(T--)solve();
}