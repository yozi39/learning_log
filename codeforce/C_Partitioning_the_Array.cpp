// https://codeforces.com/problemset/problem/1920/C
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

void solve(){
    cin>>n;
    for(int i=1;i<=n;i++)cin>>a[i];

    LL ret = 0;
    for(int k=1;k<=n;k++){
        if(n%k)continue;
        LL g = 0;
        for(int i=1;i+k<=n;i++){
            g = __gcd(g, abs(a[i]-a[i+k]));
        }
        if(g!=1)ret++;
    }

    cout<<ret<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    int t;cin>>t;
    while(t--)solve();
}