// https://codeforces.com/problemset/problem/1624/D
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
LL cnt[26];

void solve(){
    cin>>n>>k;
    string s;cin>>s;s = " "+s;
    memset(cnt,0,sizeof cnt);
    for(int i=1;i<=n;i++){
        char ch = s[i];
        cnt[ch-'a']++;
    }

    LL p=0;
    for(int i=0;i<26;i++)p+=cnt[i]/2;

    LL ans=p/k*2;
    if(n-ans*k>=k)ans++;
    cout<<ans<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;cin>>t;
    while(t--)solve();
}