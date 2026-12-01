// https://codeforces.com/problemset/problem/1795/C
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
LL a[N],b[N],pre[N],cnt[N],ext[N];

void solve(){
    cin>>n;
    for(int i=1;i<=n;i++)cin>>a[i];
    for(int i=1;i<=n;i++)cin>>b[i];
    for(int i=0;i<=n+1;i++){cnt[i]=0;ext[i]=0;}
    pre[0]=0;
    for(int i=1;i<=n;i++)pre[i]=pre[i-1]+b[i];

    for(int j=1;j<=n;j++){
        LL r = upper_bound(pre+j,pre+n+1,a[j]+pre[j-1])-pre-1;
        cnt[j]++; cnt[r+1]--;
        if(r<n) ext[r+1] += a[j]-(pre[r]-pre[j-1]);
    }

    LL c=0;
    for(int i=1;i<=n;i++){
        c+=cnt[i];
        cout<<c*b[i]+ext[i]<<' ';
    }
    cout<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;cin>>t;
    while(t--)solve();
}