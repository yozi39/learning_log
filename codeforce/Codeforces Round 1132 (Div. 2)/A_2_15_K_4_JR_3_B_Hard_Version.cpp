#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 2e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

void solve(){
    int n,cnt[25] = {};
    cin>>n;

    LL s = 0,x = 0;
    for(int i=1;i<=n;i++){
        int a;cin>>a;
        cnt[a]++;
        s += 1LL<<a;
    }

    for(int i=24;i>=0;i--){
        LL w = 1LL<<i;
        LL k = min(1LL*cnt[i],(s/2-x)/w);
        x += k*w;
    }

    cout<<x*(s-x)<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;cin>>t;
    while(t--)solve();
}