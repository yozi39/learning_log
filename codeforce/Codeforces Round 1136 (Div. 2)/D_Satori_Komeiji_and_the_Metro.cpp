// https://codeforces.com/contest/2288/problem/D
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
LL a[N],pre[N],suf[N];

bool check(LL x){
    LL sum = 0;
    for(int i=1;i<=n;i++){
        if(max(pre[i],suf[i]) > x)sum+=a[i];
    }

    return sum<=x;
}

void solve(){
    cin>>n;
    for(int i=1;i<=n;i++){
        cin>>a[i];
        pre[i] = pre[i-1] + a[i];
    }
    suf[n+1] = 0;
    for(int i=n;i>=1;i--){
        suf[i] = suf[i+1] + a[i];
    }

    LL l=0,r=1e14;
    while(l<r){
        LL mid = (l+r)/2;
        check(mid)? r=mid:l=mid+1;
    }
    cout<<l<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    int t;cin>>t;
    while(t--)solve();
}