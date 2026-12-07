// https://codeforces.com/contest/2294/problem/B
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

void solve(){
    cin>>n>>k;
    if(k&1){
        LL t=k/2;
        if(n>=3*t+1 && n<=5*t+3)cout<<"YES\n";
        else cout<<"NO\n";
    }else{
        LL t=k/2;
        if(n>=3*t && n<=5*t)cout<<"YES\n";
        else cout<<"NO\n";
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;cin>>t;
    while(t--)solve();
}