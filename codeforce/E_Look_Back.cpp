// https://codeforces.com/problemset/problem/1883/E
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
LL a[N];
LL k[N];

void solve(){
    cin>>n;
    for(int i=1;i<=n;i++)cin>>a[i];

    LL ans = 0;
    k[1] = 0;
    for(int i=2;i<=n;i++){
        int x = a[i],y = a[i-1],d = 0;
        while(x<y){x*=2;d++;}
        while(y*2<=x){y*=2;d--;}
        k[i] = max(0ll,k[i-1]+d);
        ans+=k[i];
    }

    cout<<ans<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    int t;cin>>t;
    while(t--)solve();
}