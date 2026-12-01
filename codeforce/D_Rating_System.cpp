#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 3e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

int n;
LL a[N],pre[N],mx=-LINF;

void solve(){
    cin>>n;
    LL hi = 0;
    LL mx = 0;
    LL ans = 0;
    pre[0] = 0;

    for(int i=1;i<=n;i++){
        cin>>a[i];
        pre[i] = pre[i-1]+a[i];

        LL loss = hi-pre[i];
        if(loss>mx){
            mx = loss;
            ans = hi;
        }

        hi = max(hi,pre[i]);
    }

    cout<<ans<<qp;
}

int main(){
    int t;cin>>t;
    while(t--)solve();
}