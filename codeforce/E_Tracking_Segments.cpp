// https://codeforces.com/problemset/problem/1843/e
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 2e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

LL n,m,q;
LL l[N],r[N],x[N],a[N],pre[N];

bool check(int k){
    for(int i=1;i<=n;i++)a[i] = 0;
    for(int i=1;i<=k;i++)a[x[i]] = 1;

    for(int i=1;i<=n;i++)pre[i] = pre[i-1] + a[i];

    for(int i=1;i<=m;i++){
        LL one = pre[r[i]] - pre[l[i]-1];
        LL len = r[i] - l[i] + 1;
        if(one*2 > len)return true;
    }
    return false;
}

void solve(){
    cin>>n>>m;
    for(int i=1;i<=m;i++)cin>>l[i]>>r[i];
    cin>>q;
    for(int i=1;i<=q;i++)cin>>x[i];

    if(!check(q)){ cout<<-1<<'\n';return; }

    int L = 1, R = q;
    while(L<R){
        int mid = (L+R)/2;
        if(check(mid))R = mid;
        else L = mid+1;
    }

    cout<<L<<'\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;cin>>t;
    while(t--)solve();
}