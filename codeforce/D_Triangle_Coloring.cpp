// https://codeforces.com/problemset/problem/1795/D
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 3e5 + 5,MOD = 998244353;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

LL n;
int w[N];

LL qpow(LL a,LL b){
    LL r=1; a%=MOD;
    while(b){ if(b&1) r=r*a%MOD; a=a*a%MOD; b>>=1; }
    return r;
}

LL C(LL n,LL k){
    LL up=1, down=1;
    for(LL i=1;i<=k;i++){
        up = up*((n-k+i)%MOD)%MOD;
        down = down*(i%MOD)%MOD;
    }
    return up*qpow(down,MOD-2)%MOD;
}

void solve(){
    cin>>n;
    LL grpc = n/3;
    for(int i=1;i<=n;i++)cin>>w[i];
    /*
        如果三个一样那么就是3
        如果两个长一样那么就是1
        两个短一样2
        三个都不一样选长的两个就是1
    */
    LL ret = 1;
    for(int i=1;i<=n;i+=3){
        vector<LL> tmp(3);
        for(int j=0;j<=2;j++){
            tmp[j]=w[i+j];
        }
        sort(tmp.begin(),tmp.end());
        bool lng=0,srt=0;
        if(tmp[1] == tmp[0])srt = 1;
        if(tmp[2] == tmp[1])lng = 1;

        LL sum = 0;
        if(lng&&srt){
            sum+=3;
        } else if(lng) {
            sum+=1;
        } else if(srt) {
            sum+=2;
        } else {
            sum+=1;
        }

        ret = (ret*sum)%MOD;
    }

    ret = ret * C(grpc, grpc/2) % MOD;
    cout<<ret%MOD;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t=1;
    while(t--)solve();
}