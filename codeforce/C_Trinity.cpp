// https://codeforces.com/problemset/problem/2032/C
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
LL a[N];

void solve(){
    cin>>n;
    for(int i=1;i<=n;i++)cin>>a[i];

    sort(a+1,a+1+n);
    LL ret = LINF;
    for(int i=1;i<n;i++){
        auto pos = lower_bound(a+1,a+1+n,a[i]+a[i+1])-a;
        pos--;
        ret = min(ret,n - (pos-i+1));
    }
    cout<<ret<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    int t;cin>>t;
    while(t--)solve();
}