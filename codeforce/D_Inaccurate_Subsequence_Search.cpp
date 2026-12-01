// https://codeforces.com/problemset/problem/1955/D
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 2e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

LL n,m,k;
LL a[N];
map<int,int> b;
LL ret;

void solve(){
    cin>>n>>m>>k;
    b.clear();ret = 0;
    for(int i=1;i<=n;i++)cin>>a[i];
    for(int i=1;i<=m;i++){
        int x;cin>>x;b[x]++;
    }

    map<int,int> cur;
    LL cnt = 0;
    for(int i=1;i<=m;i++){
        if(cur[a[i]] < b[a[i]])cnt++;
        cur[a[i]]++;
    }
    if(cnt>=k)ret++;

    for(int l=2;l<=n-m+1;l++){
        cur[a[l-1]]--;
        if(cur[a[l-1]] < b[a[l-1]])cnt--;
        int r = l+m-1;
        if(cur[a[r]] < b[a[r]])cnt++;
        cur[a[r]]++;
        if(cnt>=k)ret++;
    }
    cout<<ret<<'\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;cin>>t;
    while(t--)solve();
}