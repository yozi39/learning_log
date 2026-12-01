#include<bits/stdc++.h>
using namespace std;
typedef long long LL;

const int N = 2e5+5;

LL n;
LL hi[N],lo[N],a[N];

void solve(){
    cin>>n;
    for(int i=1;i<=n;i++)cin>>a[i];

    LL lo = 0, hi = 1e9;
    for(int i=1;i<n;i++){
        if(a[i] < a[i+1]) hi = min(hi, (a[i]+a[i+1])/2);
        if(a[i] > a[i+1]) lo = max(lo, (a[i]+a[i+1]+1)/2);
    }

    if(lo <= hi) cout<<lo<<'\n';
    else cout<<-1<<'\n';
}


int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;cin>>t;
    while(t--)solve();
    return 0;
}

