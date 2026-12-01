// https://codeforces.com/problemset/problem/2028/C
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 2e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

LL n,m,v;
LL a[N],pre[N],rp[N],s[N];

void solve(){
    cin>>n>>m>>v;
    s[0] = 0;
    for(int i=1;i<=n;i++){cin>>a[i]; s[i] = s[i-1] + a[i];}

    LL cnt = 0,sum=0;
    pre[0] = rp[n+1] = 0;
    for(int i=1;i<=n;i++){
        sum+=a[i];
        if(sum>=v){
            cnt++;
            sum=0;
        }
        pre[i] = cnt;
    }
    sum = cnt = 0;
    for(int i=n;i>=1;i--){
        sum+=a[i];
        if(sum>=v){
            cnt++;
            sum=0;
        }
        rp[i] = cnt;
    }
    if(pre[n]<m){
        cout<<-1<<qp;
        return;
    }
    LL ret = 0;
    for(int i=1;i<=n;i++){
        LL r = upper_bound(rp+1,rp+n+2,m-pre[i-1],greater<LL>())-rp-2;
        if(r>=i-1) ret = max(ret, s[r]-s[i-1]);
    }
    cout<<ret<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;cin>>t;
    while(t--)solve();
}