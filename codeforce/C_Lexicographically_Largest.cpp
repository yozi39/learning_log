#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 3e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

LL n;
LL a[N],cnt[N];

void solve(){
    cin>>n;
    memset(cnt,0,sizeof cnt);
    for(int i=1;i<=n;i++){
        cin>>a[i];
        a[i] += i;
    }

    sort(a+1,a+1+n,greater<LL>());

    LL last = LINF;
    for(int i=1;i<=n;i++){
        LL cur = min(a[i], last-1);
        cout<<cur<<' ';
        last = cur;
    }
    cout<<qp;
}

int main(){
    int t;cin>>t;
    while(t--)solve();
}