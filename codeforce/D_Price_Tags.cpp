// https://codeforces.com/problemset/problem/2144/D
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 2e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

LL n,y;
LL c[N],cnt[N],pre[N];

void solve(){
    cin>>n>>y;
    fill(cnt,cnt+N,0);
    for(int i=1;i<=n;i++){
        cin>>c[i];
        cnt[c[i]]++;
    }
    pre[0] = 0;
    for(int i=1;i<=N-5;i++){
        pre[i] = pre[i-1] + cnt[i];
    }

    LL ret = -LINF;
    for(LL x=2;x<=N-5;x++){
        LL sum = 0;
        for(LL i=x;i-x<N-5;i+=x){//
            LL nu = pre[min(i,N-5)]-pre[i-x];
            LL have = cnt[i/x];

            sum -= max(0LL,nu-have)*y; 
            sum += nu*(i/x);
        }
        ret = max(ret,sum);
    }
    cout<<ret<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;cin>>t;
    while(t--)solve();
}