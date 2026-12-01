// https://codeforces.com/problemset/problem/401/C
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 2e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

LL n,m;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin>>n>>m;
    if(m<n-1 || m>2*(n+1)){cout<<-1<<qp;return 0;}
    if(m==n-1){
        cout<<0;
        for(int i=1;i<=n-1;i++) cout<<"10";
        cout<<qp; return 0;
    }
    LL g = n+1;
    LL base = m/g, ex = m%g;
    for(int j=1;j<=g;j++){
        LL c = base + (j<=ex);
        for(int i=1;i<=c;i++) cout<<1;
        if(j<=n) cout<<0;
    }
    cout<<qp;
}