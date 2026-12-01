// https://codeforces.com/problemset/problem/1851/F
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 2e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

LL n,k;
PLL a[N];

void solve(){
    cin>>n>>k;
    for(int i=1;i<=n;i++){
        cin>>a[i].first;
        a[i].second = i;
    }

    LL ret = LINF, ra = 0, rb = 0, rv = 0;
    sort(a+1,a+1+n);
    for(int i=1;i<n;i++){
        LL t = a[i].first ^ a[i+1].first;
        if(t < ret){
            ret = t;
            ra = a[i].second;
            rb = a[i+1].second;
            rv = a[i].first;
        }
    }

    LL x = (~rv) & ((1LL<<k) - 1);
    cout<<ra<<' '<<rb<<' '<<x<<'\n';
}

int main(){
    ios::sync_with_stdio(false);
    int t;cin>>t;
    while(t--)solve();
}