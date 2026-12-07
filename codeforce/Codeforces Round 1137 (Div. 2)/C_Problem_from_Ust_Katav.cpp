// https://codeforces.com/contest/2289/problem/C
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 2e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

int n,a[N],L[N],R[N],stk[N],tt;

void solve(){
    cin>>n;
    for(int i=1;i<=n;i++)cin>>a[i];

    tt=0;
    for(int i=1;i<=n;i++){
        while(tt && a[stk[tt]]>a[i])tt--;
        L[i]=tt?stk[tt]:0;
        stk[++tt]=i;
    }

    tt=0;
    for(int i=n;i>=1;i--){
        while(tt && a[stk[tt]]>a[i])tt--;
        R[i]=tt?stk[tt]:n+1;
        stk[++tt]=i;
    }

    LL ans=0;
    for(int i=1;i<=n;i++){
        int l=i-L[i]-1,r=R[i]-i-1;
        if(l==0 || r==0)ans+=l+r+1;
        else ans+=2;
    }
    cout<<ans<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    int t;cin>>t;
    while(t--)solve();
}