// https://www.luogu.com.cn/problem/CF1706C
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 3e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

LL n;
LL h[N];
LL pre[N],rpre[N];

void solve(){
    cin>>n;
    for(int i=1;i<=n;i++)cin>>h[i];
    if(n%2){
        LL cnt = 0;
        for(int i=2;i<n;i+=2){
            if(max(h[i-1],h[i+1]) >= h[i]){
                cnt += max(h[i-1],h[i+1])-h[i]+1;
            }
        }
        cout<<cnt<<qp;
    } else {
        pre[0] = 0;rpre[n+1] = 0;
        for(int i=2;i<n;i+=2)pre[i] = pre[i-2]+max(0LL, max(h[i-1],h[i+1])-h[i]+1);
        for(int i=n-1;i>=3;i-=2)rpre[i] = rpre[i+2]+max(0LL, max(h[i-1],h[i+1])-h[i]+1);

        LL ret = LINF;
        for(int k = 2;k<=n;k+=2){
            ret = min(ret,pre[k-2] + rpre[k+1]);
        }
        cout<<ret<<qp;
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;cin>>t;
    while(t--)solve();
}