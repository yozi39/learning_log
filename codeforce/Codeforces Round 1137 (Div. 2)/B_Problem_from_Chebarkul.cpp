// https://codeforces.com/contest/2289/problem/B
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 2e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

int n,k,a[N];

void solve(){
    cin>>n>>k;
    for(int i=1;i<=n;i++)cin>>a[i];

    int len=n-k+1,cnt=0,ret=0;
    for(int i=1;i<len;i++){
        if(a[i]!=a[i+1])cnt++;
    }

    for(int i=1;i<=k;i++){
        if(cnt==0)ret++;
        if(i==k)break;

        if(a[i]!=a[i+1])cnt--;
        if(a[i+len-1]!=a[i+len])cnt++;
    }
    cout<<ret<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    int t;cin>>t;
    while(t--)solve();
}