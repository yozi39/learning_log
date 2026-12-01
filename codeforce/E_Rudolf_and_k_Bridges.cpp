// https://codeforces.com/problemset/problem/1941/E
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 2e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

LL n,m,k,d;
LL a[105][N],f[N],cost[105];

void solve(){
    cin>>n>>m>>k>>d;
    for(int i=1;i<=n;i++)
        for(int j=1;j<=m;j++)
            cin>>a[i][j];

    for(int i=1;i<=n;i++){
        f[1] = a[i][1] + 1;
        deque<LL> q;
        q.push_back(1);

        for(int j=2;j<=m;j++){
            while(q.size() && q.front()<j-d-1)q.pop_front();

            LL mn = f[q.front()];
            f[j] = a[i][j] + 1 + mn;

            while(q.size() && f[q.back()]>=f[j])q.pop_back();
            q.push_back(j);
        }
        cost[i] = f[m];
    }
    
    LL sum = 0,ret = 0;
    for(int i=1;i<=k;i++){
        sum += cost[i];
    }
    ret = sum;
    for(int i=k+1;i<=n;i++){
        sum = sum - cost[i-k] + cost[i];
        ret = min(ret,sum);
    }
    cout<<ret<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    int t;cin>>t;
    while(t--)solve();
}