// https://codeforces.com/problemset/problem/1951/C
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 3e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

LL n,m,k;
LL a[N];

void solve(){
    cin>>n>>m>>k;
    for(int i=1;i<=n;i++)cin>>a[i];

    sort(a+1,a+1+n);
    LL ret = 0;
    LL at = k/m, r = k%m;
    for(int i=1;i<=at;i++){
        ret += a[i]*m;
    }
    if(r) ret += a[at+1]*r;

    LL sum = (k*k - at*m*m - r*r)/2;
    cout<<ret+sum<<'\n';
}


int main(){
    ios::sync_with_stdio(false);
    int t;cin>>t;
    while(t--)solve();
}