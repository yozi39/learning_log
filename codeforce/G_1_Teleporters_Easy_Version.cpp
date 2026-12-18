// https://codeforces.com/problemset/problem/1791/G1
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 2e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

LL n,c;
LL a[N],b[N];

void solve(){
    cin>>n>>c;
    for(int i=1;i<=n;i++){
        cin>>a[i];
        b[i] = a[i]+i;
    }
    sort(b+1,b+1+n);

    LL ret = 0;
    for(int i=1;i<=n;i++){
        if(c<b[i])break;
        c-=b[i];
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