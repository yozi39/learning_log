// https://codeforces.com/problemset/problem/1904/C
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 2e3 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

LL n,k;
LL a[N];

void solve(){
    cin>>n>>k;
    for(int i=1;i<=n;i++)cin>>a[i];

    if(k>=3){cout<<0<<qp;return;}
    vector<LL> d;
    for(int i=1;i<=n;i++)
        for(int j=i+1;j<=n;j++)
            d.push_back(abs(a[i]-a[j]));
    sort(d.begin(),d.end());

    LL ret = *min_element(a+1,a+1+n);
    ret = min(ret, d[0]);

    if(k==2){
        for(int i=1;i<=n;i++){
            auto p = lower_bound(d.begin(),d.end(),a[i]);
            if(p!=d.end())   ret = min(ret, *p - a[i]);
            if(p!=d.begin()) ret = min(ret, a[i] - *prev(p));
        }
    }

    cout<<ret<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    int t;cin>>t;
    while(t--)solve();
}