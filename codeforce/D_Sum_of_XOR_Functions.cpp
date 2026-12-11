// https://codeforces.com/problemset/problem/1879/D
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 3e5 + 5,MOD = 998244353;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

LL n,ret;
LL a[N],p[N],pre[N];
LL cnt[N][30],sum[N][30];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin>>n;
    for(int i=1;i<=n;i++){
        cin>>a[i];
        p[i]=p[i-1]^a[i];
        for(int k=0;k<30;k++){
            LL b=(p[i]>>k)&1;
            cnt[i][k]=cnt[i-1][k]+b;
            sum[i][k]=sum[i-1][k]+b*i;
        }
    }

    LL ret=0;
    for(int l=1;l<=n;l++){
        for(int k=0;k<30;k++){
            LL c=cnt[n][k]-cnt[l-1][k];
            LL s=sum[n][k]-sum[l-1][k];

            if((p[l-1]>>k)&1){
                c=n-l+1-c;
                s=(n+l)*(n-l+1)/2-s;
            }

            ret=(ret+(s-(l-1)*c)%MOD*(1LL<<k)%MOD)%MOD;
        }
    }
    cout<<ret<<qp;
}