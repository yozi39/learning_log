#include<bits/stdc++.h>
using namespace std;

typedef long long LL;
const LL LINF = 0x3f3f3f3f3f3f3f3f;

void solve(){
    int n;cin>>n;
    LL mn = LINF,mn2 = LINF,sum = 0;

    for(int i=1;i<=n;i++){
        int m;cin>>m;
        vector<LL> p(m);
        for(auto &x:p)cin>>x;
        sort(p.begin(),p.end());

        mn = min(mn,p[0]);
        mn2 = min(mn2,p[1]);
        sum += p[1];
    }

    cout<<sum-mn2+mn<<'\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;cin>>t;
    while(t--)solve();
}