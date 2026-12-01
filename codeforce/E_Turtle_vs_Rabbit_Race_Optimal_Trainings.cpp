#include<bits/stdc++.h>
using namespace std;
typedef long long LL;

const int N = 1e6+5;

LL n,q;
LL a[N],pre[N];

LL f(LL k,LL u){ return k*u - k*(k-1)/2; }

void solve(){
    cin>>n;
    for(int i=1;i<=n;i++){
        cin>>a[i];
        pre[i] = pre[i-1]+a[i];
    }

    cin>>q;
    while(q--){
        LL l,u;cin>>l>>u;

        LL r = lower_bound(pre+l,pre+n+1,pre[l-1]+u)-pre;

        LL ans = -1,best = LLONG_MIN;
        if(r-1>=l){
            LL v = f(pre[r-1]-pre[l-1],u);
            if(v>best){best = v;ans = r-1;}
        }
        if(r<=n){
            LL v = f(pre[r]-pre[l-1],u);
            if(v>best){best = v;ans = r;}
        }
        cout<<ans<<' ';
    }
    cout<<'\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;cin>>t;
    while(t--)solve();
    return 0;
}