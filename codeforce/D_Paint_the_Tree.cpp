#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 2e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

int n;
int x,y;
vector<int> edge[N];
LL dep[N],f[N][25];

void dfs(int x,int fa){
    f[x][0] = fa;
    dep[x] = dep[fa] + 1;
    for(auto y:edge[x]){
        if(y == fa)continue;
        dfs(y,x);
    }
}

LL lca(int x,int y){
    if(dep[x] < dep[y])swap(x,y);
    while(dep[x] != dep[y]){
        for(int i=20;i>=0;i--){
            if(dep[f[x][i]] < dep[y])continue;
            x = f[x][i];
        }
    }

    if(x == y)return x;

    for(int i=20;i>=0;i--){
        if(f[x][i] != f[y][i]){
            x=f[x][i];
            y=f[y][i];
        }
    }

    return f[x][0];
}

LL d[N],mxd=-LINF;
void dfss(int x,int fa,LL& step){
    d[x] = d[fa]+1;
    mxd = max(mxd,d[x]);
    for(auto y:edge[x]){
        if(y == fa)continue;
        dfss(y,x,(step+=2));
    }
}

void solve(){
    cin>>n;
    cin>>x>>y;
    for(int i=1;i<n;i++){
        int a,b;cin>>a>>b;
        edge[a].push_back(b);
        edge[b].push_back(a);
    }

    dfs(1,0);
    for(int i=1;i<=20;i++)for(int j=1;j<=n;j++)f[j][i] = f[f[j][i-1]][i-1];

    LL len = dep[x]+dep[y]-2*dep[lca(x,y)];//要减去两倍
    LL tp = (len+1)/2,spos = -1;
        int tmpx = x,tmpy = y;
    LL step = len/2;// 默认从 a（x）往上跳 ⌊d/2⌋ 步
    if(dep[tmpx] < dep[tmpy]){
        swap(tmpx,tmpy);
        step = (len+1)/2;// 从 b（y）往上跳的话，要跳 ⌈d/2⌉ 步
    }
    for(int i=20;i>=0;i--){
        if(step-(1<<i)<0)continue;
        step -= (1<<i);
        tmpx = f[tmpx][i];
    }
    spos = tmpx;

    LL time = 0;mxd = -LINF;
    d[0] = 0; //dfss会重新赋值,所以不需要memset
    dfss(spos,0,time);
        cout<<time+tp-(mxd-1)<<qp;
    for(int i=1;i<=n;i++)edge[i].clear();
}

int main(){
    int t;cin>>t;
    while(t--)solve();
}