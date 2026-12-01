// https://codeforces.com/problemset/problem/1918/C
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
LL a,b,r,x;

void solve(){
    cin>>a>>b>>r;
    x = 0;
    if(a<b) swap(a,b);

    LL t = a^b;
    if(t==0){ cout<<0<<qp; return; }
    int pos = __lg(t);
    for(int i=pos-1;i>=0;i--){
        LL tmp = (1LL<<i);
        if(!(t>>i&1) || !(a>>i&1)) continue;
        if((x|tmp)>r) continue;
        x |= tmp;
    }

    cout<<(a^x)-(b^x)<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    int t;cin>>t;
    while(t--)solve();
}