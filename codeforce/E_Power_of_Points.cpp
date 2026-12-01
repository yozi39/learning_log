// https://codeforces.com/problemset/problem/1857/E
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
LL a[N],b[N],t[N];

void solve(){
    cin>>n;
    for(int i=1;i<=n;i++){cin>>a[i];t[i]=a[i]; }

    sort(t+1,t+1+n);
    b[0] = 0;
    for(int i=1;i<=n;i++){
        b[i] = b[i-1] + t[i];
    }

    for(int i=1;i<=n;i++){
        LL ret = 0, s = a[i];
        auto l = lower_bound(t+1,t+1+n,a[i])-t;
        ret = s*(l-1) - b[l-1];             // 改③：左边的点到 s 的距离之和
        ret += (b[n]-b[l-1]) - s*(n-l+1);   //       右边的点到 s 的距离之和
        ret += n;
        cout<<ret<<' ';
    }
    cout<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    int t;cin>>t;
    while(t--)solve();
}