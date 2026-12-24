// https://codeforces.com/problemset/problem/1552/D
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 15;  
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

LL n;
LL a[N];
bool ok;

void dfs(int i,LL sum,int cnt){
    if(i>n){
        if(cnt>0 && sum==0)ok = 1;
        return;
    }
    dfs(i+1,sum,cnt);
    dfs(i+1,sum+a[i],cnt+1);
    dfs(i+1,sum-a[i],cnt+1);
}

void solve(){
    cin>>n;
    for(int i=1;i<=n;i++)cin>>a[i];

    ok = 0;
    dfs(1,0,0);

    cout<<(ok? "YES":"NO")<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;cin>>t;
    while(t--)solve();
}