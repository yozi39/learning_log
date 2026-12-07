#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 2e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;
const LL mod = 998244353;

LL calc(LL x){
    if(x<=1)return x;
    if(x==2)return 3;
    if(x==3)return 2;

    int k = 63-__builtin_clzll(x); // 满足2^k<=x<2^(k+1)

    LL a = calc(x-(1LL<<k)+2)+k+1;
    LL b = (1LL<<(k+1))-x+k;
    return min(a,b);
}

void solve(){
    LL l,r;cin>>l>>r;
    LL ret = 0;
    for(LL i=l;i<=r;i++){
        ret = (ret+calc(i))%mod;
    }
    cout<<ret<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;cin>>t;
    while(t--)solve();
}