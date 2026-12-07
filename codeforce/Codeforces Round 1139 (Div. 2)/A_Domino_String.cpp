// https://codeforces.com/contest/2294/problem/A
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
    cin>>n;
    string s;cin>>s;s=" "+s;

    LL ret=1;
    for(int i=2;i<=n;i++){
        if(s[i]!=s[1])break;
        ret++;
    }
    cout<<ret<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;cin>>t;
    while(t--)solve();
}