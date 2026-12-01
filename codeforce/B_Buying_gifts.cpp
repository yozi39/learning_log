#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
const int N = 5e5+5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;

int n;
struct node{ LL a,b; }p[N];
LL suf[N];

void solve(){
    cin>>n;
    for(int i=1;i<=n;i++)cin>>p[i].a>>p[i].b;
    sort(p+1,p+1+n,[](node x,node y){return x.a<y.a;});

    suf[n+1] = -LINF;
    for(int i=n;i>=1;i--) suf[i] = max(suf[i+1], p[i].b);

    set<LL> s;          // 前面（a 更小）柜台的 b
    LL ans = LINF;
    for(int i=1;i<=n;i++){
        LL A = p[i].a, M = suf[i+1];
        if(M > -LINF) ans = min(ans, abs(A-M));
        auto it = s.lower_bound(A);
        if(it!=s.end() && *it>=M) ans = min(ans, *it-A);
        if(it!=s.begin() && *prev(it)>=M) ans = min(ans, A-*prev(it));
        s.insert(p[i].b);
    }
    cout<<ans<<'\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;cin>>t;
    while(t--)solve();
    return 0;
}
