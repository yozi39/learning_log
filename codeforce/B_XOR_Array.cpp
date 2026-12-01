// https://codeforces.com/problemset/problem/2175/B
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 4e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

LL n;
LL l,r;
LL p[N];

void solve(){
    cin>>n;cin>>l>>r;
    for(int i=1;i<=n;i++)p[i] = i;
    p[r] = l-1;
    for(int i=1;i<=n;i++){
        cout<<(p[i]^p[i-1])<<' ';
    }
    cout<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    int t;cin>>t;
    while(t--)solve();
}