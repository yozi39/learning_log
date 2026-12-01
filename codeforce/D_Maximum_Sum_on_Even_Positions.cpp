#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 2e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

int n;
LL a[N],pre[N];

void solve(){
    cin >> n;
    for (int i = 1; i <= n; i++) cin >> a[i];

    LL mn[2] = {LINF, LINF};
    pre[0] = 0;
    mn[0] = 0;
    LL add = 0;
    for (int i = 1; i <= n; i++) {
        pre[i] = pre[i-1] + ((i & 1) ? -a[i] : a[i]);
        add = max(add, pre[i] - mn[i & 1]);
        mn[i & 1] = min(mn[i & 1], pre[i]);
    }

    LL ret = 0;
    for (int i = 1; i <= n; i += 2) ret += a[i];

    cout << ret + add << qp;
}

int main(){
    int t;cin>>t;
    while(t--)solve();
}