// https://codeforces.com/problemset/problem/1849/C
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 2e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

string s;
LL n,m;
LL l[N],r[N],cnt[N],L0[N],R1[N];
set<PII> mp;

void solve(){
    cin>>n>>m;
    cin>>s;
    mp.clear();
    s = " "+s;
    for(int i=1;i<=m;i++)cin>>l[i]>>r[i];

    cnt[0] = 0;
    for(int i=1;i<=n;i++) cnt[i] = cnt[i-1] + (s[i]=='1');
    for(int i=1;i<=n;i++) L0[i] = (i>1 && s[i-1]=='0') ? L0[i-1] : i;
    for(int i=n;i>=1;i--) R1[i] = (i<n && s[i+1]=='1') ? R1[i+1] : i;

    for(int i=1;i<=m;i++){
        int l = ::l[i],r = ::r[i];
        int k = cnt[r]-cnt[l-1];
        if(cnt[r]-cnt[r-k] == k){
            mp.insert({0,0});
            continue;
        }
        if(l>1 && s[l-1]=='0') l = L0[l-1];
        if(r<n && s[r+1]=='1') r = R1[r+1];
        mp.insert({l,r});
    }

    cout<<mp.size()<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    int t;cin>>t;
    while(t--)solve();
}