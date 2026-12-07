// https://codeforces.com/problemset/problem/1946/D
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 2e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

LL n,x;
LL a[N];
LL pre[N];

LL calc(LL mask){
    if(pre[n]&mask) return -1;
    LL cnt = 0;
    for(int i=1;i<=n;i++){
        if((pre[i]&mask)==0) cnt++;
    }
    return cnt;
}

void solve(){
    cin>>n>>x;
    for(int i=1;i<=n;i++){
        cin>>a[i];
        pre[i] = pre[i-1]^a[i];
    }

    LL tmask = 0;
    for(int i=0;i<30;i++){
        if(!(x&(1LL<<i))) tmask |= (1LL<<i);
    }

    LL ret = calc(tmask);
    for(int i=0;i<30;i++){
        if(x&(1LL<<i)){
            LL mask = 0;
            for(int j=i+1;j<30;j++){
                if(!(x&(1LL<<j))) mask |= (1LL<<j);
            }
            mask |= (1LL<<i);
            ret = max(ret,calc(mask));
        }
    }
    cout<<ret<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;cin>>t;
    while(t--)solve();
}