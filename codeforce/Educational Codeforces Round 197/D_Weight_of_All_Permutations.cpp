#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 3e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;
const LL MOD = 998244353;

LL n;
LL a[N],f[N];
map<LL,LL> mp;

void init(){
    f[0] = 1;
    for(int i=1;i<N;i++){
        f[i] = f[i-1]*i%MOD;
    }
}

void solve(){
    mp.clear();
    cin>>n;
    for(int i=1;i<=n;i++){
        cin>>a[i];
        mp[a[i]]++;
    }

    LL sum = 0;
    for(auto [x,c]:mp){
        if(c==1)continue;
        LL cnt = c*(c-1)/2;
        sum = (sum+cnt)%MOD;
    }

    LL ret = n*f[n]%MOD;
    LL tmp = 2*f[n-1]%MOD;
    sum = sum*tmp%MOD;

    ret = (ret-sum+MOD)%MOD;
    cout<<ret<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    init();
    int t;cin>>t;
    while(t--)solve();
}