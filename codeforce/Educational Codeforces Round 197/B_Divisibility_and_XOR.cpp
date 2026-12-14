// https://codeforces.com/contest/2293/problem/B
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
    if(k>n+1){
        cout<<"NO"<<qp;
        return;
    }
    cout<<"YES"<<qp;
    cout<<n+1<<qp;
    cout<<1<<' ';
    LL x=3;
    for(int i=1;i<=n;i++){
        cout<<x<<' ';
        x<<=1;
    }
    cout<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;cin>>t;
    while(t--)solve();
}