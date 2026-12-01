#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
#define qp '\n'

const int N = 60,MOD = 998244353;
int n,m,rk,cnt[N];
LL b[N],v[N],C[N][N],ans[N];

LL qpow(LL a,LL k){
    LL ret = 1;
    while(k){
        if(k&1)ret = ret*a%MOD;
        a = a*a%MOD;
        k >>= 1;
    }
    return ret;
}

void insert(LL x){
    for(int i=m-1;i>=0;i--){
        if(!(x>>i&1))continue;
        if(b[i])x ^= b[i];
        else {
            b[i] = x;
            rk++;
            return;
        }
    }
}

void calc(int d){
    LL x = 0;
    cnt[0] = 1;
    for(LL i=1;i<(1LL<<d);i++){
        x ^= v[__builtin_ctzll(i)];
        cnt[__builtin_popcountll(x)]++;
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin>>n>>m;
    for(int i=1;i<=n;i++){
        LL x;cin>>x;
        insert(x);
    }

    // 消去其他主元，保留主元位与自由位。
    for(int i=0;i<m;i++){
        if(!b[i])continue;
        for(int j=i+1;j<m;j++){
            if(b[j]>>i&1)b[j] ^= b[i];
        }
    }

    int d = 0;
    if(rk <= m-rk){
        for(int i=0;i<m;i++)if(b[i])v[d++] = b[i];
        calc(d);
        for(int i=0;i<=m;i++)ans[i] = cnt[i];
    } else {
        // 每次令一个自由位为1，求出与原空间正交的向量。
        for(int i=0;i<m;i++){
            if(b[i])continue;
            LL x = 1LL<<i;
            for(int j=0;j<m;j++){
                if(b[j]>>i&1)x |= 1LL<<j;
            }
            v[d++] = x;
        }
        calc(d);

        C[0][0] = 1;
        for(int i=1;i<=m;i++){
            C[i][0] = 1;
            for(int j=1;j<=i;j++){
                C[i][j] = (C[i-1][j-1]+C[i-1][j])%MOD;
            }
        }

        // 累加 cnt[w]*(1+z)^(m-w)*(1-z)^w。
        for(int w=0;w<=m;w++){
            if(!cnt[w])continue;
            for(int j=0;j<=w;j++){
                for(int k=0;k<=m-w;k++){
                    LL t = cnt[w]*C[w][j]%MOD*C[m-w][k]%MOD;
                    if(j&1)ans[j+k] = (ans[j+k]-t+MOD)%MOD;
                    else ans[j+k] = (ans[j+k]+t)%MOD;
                }
            }
        }
        LL inv = qpow(qpow(2,d),MOD-2);
        for(int i=0;i<=m;i++)ans[i] = ans[i]*inv%MOD;
    }

    LL t = qpow(2,n-rk);
    for(int i=0;i<=m;i++){
        cout<<ans[i]*t%MOD<<(i==m?qp:' ');
    }
}