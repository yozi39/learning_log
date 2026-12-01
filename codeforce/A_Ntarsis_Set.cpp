// https://codeforces.com/problemset/problem/1852/a
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 2e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

LL n,k;
LL a[N],s[N/10],cnt[N];

void solve(){
    cin>>n>>k;
    for(int i=1;i<=n;i++)cin>>a[i];
    for(int i=1;i<=1e4;i++)s[i] = i;

    sort(a+1,a+1+n);
    
    LL pos = 1,j=0;
    for(int i=1;i<=k;i++){
        while(j<n&&a[j+1]<=pos+j)j++;
        pos+=j;
    }

    cout<<pos<<'\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;cin>>t;
    while(t--)solve();
}