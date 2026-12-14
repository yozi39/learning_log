// https://codeforces.com/contest/2293/problem/A
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 2e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

LL n;

void solve(){
    cin>>n;string s;cin>>s;

    LL ans=0;
    for(int i=0;i<n;i++){
        if(s[i]==s[i+1]&&(i==0||s[i]!=s[i-1]))
            ans++;
    }
    cout<<ans<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;cin>>t;
    while(t--)solve();
}