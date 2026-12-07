// https://codeforces.com/contest/2288/problem/B2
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

    string s;
    for(int i=1;i<=n;i++)s+="+--";
    cout<<s<<endl;

    LL k;cin>>k;

    LL y=0;
    if(k>0)y=(k+2)/3;

    cout<<n+y<<endl;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;cin>>t;
    while(t--)solve();
}
