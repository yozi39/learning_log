// https://codeforces.com/problemset/problem/1957/D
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
LL a[N],px[N];
int pre[N][31];

void solve(){
    cin>>n;
    for(int i=1;i<=n;i++)cin>>a[i];

    px[0] = 0;
    for(int i=1;i<=n;i++) px[i] = px[i-1]^a[i];

    for(int j=0;j<30;j++){
        pre[0][j] = ((px[0]>>j&1) == 0);
        for(int i=1;i<=n;i++){
            pre[i][j] = pre[i-1][j] + ((px[i]>>j&1) == 0);
        }
    }

    LL ret = 0;
    for(int i=1;i<=n;i++){
        int hbit = __lg(a[i]);

        LL l0 = pre[i-1][hbit];
        LL l1 = i - l0;
        LL r0 = pre[n][hbit] - pre[i-1][hbit];
        LL r1 = (n-i+1) - r0;

        ret += l0*r0 + l1*r1;
    }

    cout<<ret<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;cin>>t;
    while(t--)solve();
}