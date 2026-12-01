// https://codeforces.com/problemset/problem/1854/A1
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 2e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

LL n;
LL a[30];
vector<pair<int,int>> ret;

void op(int i,int j){ a[i] += a[j]; ret.push_back({i,j}); }

void solve(){
    cin>>n;
    ret.clear();
    for(int i=1;i<=n;i++)cin>>a[i];

    int mxp = 1;
    for(int i=1;i<=n;i++) if(a[i]>a[mxp]) mxp = i;

    if(a[mxp]>0){
        while(a[mxp]<20) op(mxp,mxp);
        for(int i=1;i<=n;i++) if(a[i]<0) op(i,mxp);
        for(int i=2;i<=n;i++) op(i,i-1);
    } else {
        for(int i=n-1;i>=1;i--) op(i,i+1);
    }

    cout<<ret.size()<<'\n';
    for(auto [i,j]:ret) cout<<i<<' '<<j<<'\n';
}
int main(){
    int t;cin>>t;
    while(t--)solve();
}