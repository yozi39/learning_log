#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
#define qp '\n'

LL n,x;

void solve(){
    cin>>n>>x;

    LL ans = 0;
    for(LL b=1;b<=n;b++){
        for(LL c=1;b*c<=n;c++){
            LL t = b+c;
            if(t>=x) break;
            LL mx = min((n-b*c)/t, x-t);
            if(mx<=0) break;
            ans += mx;
        }
    }

    cout<<ans<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;cin>>T;
    while(T--)solve();
    return 0;
}