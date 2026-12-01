// https://codeforces.com/problemset/problem/1909/c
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
LL l[N],r[N],c[N];
vector<LL> s;

void solve(){
    cin>>n;s.clear();
    for(int i=1;i<=n;i++)cin>>l[i];
    for(int i=1;i<=n;i++)cin>>r[i];
    for(int i=1;i<=n;i++)cin>>c[i];

    sort(l+1,l+1+n);
    sort(r+1,r+1+n);

    int pl=1,pr=1;vector<LL> L;
    for(int i=1;i<=2*n;i++){
        if(pl<=n && l[pl]<r[pr]){
            L.push_back(l[pl++]);
        } else {
            s.push_back({r[pr++]-L.back()});
            L.pop_back();
        }
    }

    sort(s.begin(),s.end());
    sort(c+1,c+1+n,greater<LL>());

    LL ret = 0;
    for(int i=1;i<=n;i++){
        ret += s[i-1]*c[i];
    }
    cout<<ret<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;cin>>t;
    while(t--)solve();
}