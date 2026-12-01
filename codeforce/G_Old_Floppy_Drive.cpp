#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 2e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

LL n,m,maxn;
LL a[N],b[N],pre[N],mx[N];
vector<LL> ret;

void solve(){
    cin>>n>>m;
    ret.clear();
    pre[0] = 0;
    maxn = -LINF;
    for(int i=1;i<=n;i++){
        cin>>a[i];
        pre[i] = pre[i-1] + a[i];
        if(maxn == -LINF)maxn = a[i];
        maxn = max(maxn,pre[i]);
        mx[i] = maxn;
    }
    for(int i=1;i<=m;i++)cin>>b[i];
    if(maxn<=0){
        for(int i=1;i<=m;i++)cout<<-1<<' ';
        cout<<qp;
        return;
    }

    for(int i=1;i<=m;i++){
        LL sum = 0,cnt = 0,time = 0;
        if(b[i]>maxn && pre[n]<=0){ ret.push_back(-1); continue; }
        if(sum+maxn<b[i])cnt += (b[i]-maxn+pre[n]-1)/pre[n];
        sum += cnt*pre[n];
        time += cnt*n;
        int pos = lower_bound(mx+1,mx+1+n,b[i]-sum) - mx;
        time += pos-1;
        ret.push_back(time);
    }
    for(auto t:ret)cout<<t<<' ';
    cout<<qp;
}

int main(){
    int t;cin>>t;
    while(t--)solve();
}