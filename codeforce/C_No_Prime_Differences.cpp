#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 2e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

int n,m;

void solve(){
    cin>>n>>m;
    for(int k=2;k>=1;k--)for(int i=k;i<=n;i+=2){for(int j=1;j<=m;j++)cout<<(i-1)*m+j<<' ';cout<<qp;}
}

int main(){
    int t;cin>>t;
    while(t--)solve();
}