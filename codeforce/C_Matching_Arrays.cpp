// https://codeforces.com/problemset/problem/1896/c
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 2e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

LL n,x;
LL b[N],ans[N];
pair<LL,int> c[N];

void solve(){
    cin>>n>>x;
    for(int i=1;i<=n;i++){cin>>c[i].first;c[i].second = i;}
    for(int i=1;i<=n;i++)cin>>b[i];

    sort(c+1,c+1+n);
    sort(b+1,b+1+n);

    LL cnt = 0;
    for(int k=1;k<=x;k++){
        int i = n-x+k;
        ans[c[i].second] = b[k];
        if(c[i].first>b[k])cnt++;
    }
    for(int i=1;i<=n-x;i++){
        ans[c[i].second] = b[x+i];
        if(c[i].first>b[x+i])cnt++;
    }

    if(cnt!=x){ cout<<"NO"<<qp; return; }
    cout<<"YES"<<qp;
    for(int i=1;i<=n;i++)cout<<ans[i]<<' ';
    cout<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;cin>>t;
    while(t--)solve();
}