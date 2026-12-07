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
LL a[N];

void solve(){
    cin>>n;
    LL minn = 1e18;
    for(int i=1;i<=n;i++){
        cin>>a[i];
        minn = min(minn,a[i]);
    }
    if(minn>=n)cout<<0<<qp;
    else cout<<n<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;cin>>t;
    while(t--)solve();
}