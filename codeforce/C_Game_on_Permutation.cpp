// https://codeforces.com/problemset/problem/1860/c
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 3e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

LL n;
LL p[N];

void solve(){
    cin>>n;
    for(int i=1;i<=n;i++)cin>>p[i];

    LL mn = 1e18, lk = 1e18, ans = 0;
    for(int i=1;i<=n;i++){
        if(p[i] > mn && p[i] < lk){
            ans++;
            lk = p[i];
        }
        mn = min(mn,p[i]);
    }

    cout<<ans<<'\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;cin>>t;
    while(t--)solve();
}
