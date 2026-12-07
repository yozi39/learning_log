#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;
const int N = 3e5 + 5;

int n;
LL a[N],mx[N],rmx[N];

LL calc(int l,int r,LL cur){
    LL ret = max({mx[l-1],rmx[r+1],2*cur});

    if(l>1)ret = max(ret,abs(a[l-1]-2*a[r]));
    if(r<n)ret = max(ret,abs(2*a[l]-a[r+1]));
    return ret;
}

void solve(){
    cin>>n;
    for(int i=1;i<=n;i++)cin>>a[i];

    int pos = 1;
    mx[0] = mx[1] = 0;
    for(int i=2;i<=n;i++){
        LL d = abs(a[i]-a[i-1]);
        if(d>mx[i-1])pos = i-1;
        mx[i] = max(mx[i-1],d);
    }

    rmx[n] = rmx[n+1] = 0;
    for(int i=n-1;i>=1;i--){
        rmx[i] = max(rmx[i+1],abs(a[i+1]-a[i]));
    }

    LL ans = mx[n],cur = 0;

    int l = pos+1;
    for(int r=l;r<=n;r++){
        if(r>l)cur = max(cur,abs(a[r]-a[r-1]));
        ans = min(ans,calc(l,r,cur));
    }

    cur = 0;
    int r = pos;
    for(int l=r;l>=1;l--){
        if(l<r)cur = max(cur,abs(a[l+1]-a[l]));
        ans = min(ans,calc(l,r,cur));
    }

    cout<<ans<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;cin>>t;
    while(t--)solve();
}