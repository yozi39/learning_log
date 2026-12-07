#include<bits/stdc++.h>
using namespace std;
typedef long long LL;

#define qp '\n'

const int N = 2e5+5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;

int n;
LL a[N];

bool check(LL x){
    int cnt = 0;
    for(int i=1;i<=n;i++){
        if(a[i]<=x)cnt++;
    }

    return cnt*2>=n;
}

void solve(){
    cin>>n;
    LL minn = LINF,maxn = -LINF;
    for(int i=1;i<=n;i++){
        cin>>a[i];
        minn = min(minn,a[i]);
        maxn = max(maxn,a[i]);
    }

    LL l = minn,r = maxn;
    while(l<r){
        LL mid = l+(r-l)/2;
        if(check(mid))r = mid;
        else l = mid+1;
    }

    LL ans = 0;
    for(int i=1;i<=n;i++)ans += abs(a[i]-l);

    cout<<ans<<' '<<maxn-minn<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;cin>>t;
    while(t--)solve();
}