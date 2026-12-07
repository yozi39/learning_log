#include<bits/stdc++.h>
using namespace std;
typedef long long LL;

#define qp '\n'

const int N = 2e5+5;

int n;
LL a[N];

void solve(){
    cin>>n;
    for(int i=1;i<=n;i++){
        cin>>a[i];
        if(i%2==0)a[i] = -a[i];
    }

    sort(a+1,a+1+n);

    LL ans = 0;
    for(int i=1;i<=n;i++){
        if(i<=n/2)ans -= a[i];
        else ans += a[i];
    }
    cout<<ans<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;cin>>t;
    while(t--)solve();
}