#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 1e6 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;
const LL MOD = 998244353;

int n;
bool has[N];
LL T1[N],T11[N],G2[N];

void solve(){
    cin>>n;
    for(int v=0;v<=3*n;v++){has[v]=0;T1[v]=T11[v]=G2[v]=0;}
    for(int i=1;i<=n;i++){int a;cin>>a;has[a]=1;}

    LL ans = (n + 1LL*n*(n-1)/2) % MOD;
    for(int v=1;v<=3*n;v++){
        if(!has[v])continue;
        if(v>=2 && has[v-1]){
            T1[v]  = (1 + G2[v-1]) % MOD;
            T11[v] = T1[v-1];
        }
        if(v>=3 && has[v-2]){
            G2[v] = (1 + T1[v-2] + T11[v-2]) % MOD;
        }
        LL len3 = (T1[v] + T11[v] + G2[v]) % MOD;
        if(v>=2 && has[v-1]) len3--;
        if(v>=3 && has[v-2]) len3--;
        ans = ((ans + len3) % MOD + MOD) % MOD;
    }
    cout<<ans<<qp;
}

int main(){
    int t;cin>>t;
    while(t--)solve();
}