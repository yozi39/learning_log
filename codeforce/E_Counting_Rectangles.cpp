#include<bits/stdc++.h>
using namespace std;
typedef long long LL;

#define qp '\n'

const int M = 1005;

int n,q;
LL s[M][M];

void solve(){
    cin>>n>>q;
    for(int i=0;i<=1000;i++)
        for(int j=0;j<=1000;j++)
            s[i][j] = 0;

    for(int i=1;i<=n;i++){
        int h,w;cin>>h>>w;
        s[h][w] += 1LL*h*w;
    }

    for(int i=1;i<=1000;i++)
        for(int j=1;j<=1000;j++)
            s[i][j] += s[i-1][j]+s[i][j-1]-s[i-1][j-1];

    while(q--){
        int hs,ws,hb,wb;cin>>hs>>ws>>hb>>wb;
        cout<<s[hb-1][wb-1]-s[hs][wb-1]-s[hb-1][ws]+s[hs][ws]<<qp;
    }
}

int main(){
    ios::sync_with_stdio(false);cin.tie(nullptr);
    int t;cin>>t;
    while(t--)solve();
}