#include<bits/stdc++.h>
using namespace std;
typedef pair<int,int> PII;
typedef long long LL;
const int N=1e6+10;

int n,m,fa[N],high[N];
vector<PII> e[N];

int find(int x){
    return fa[x]==x ? x:fa[x]=find(fa[x]);
}

struct P2573
{
    int x,y,z;
}a[2*N];

int st[N],cnt;
int pos=0;
void dfs(int x){
    cnt++;
    st[x]=1;

    for(auto v:e[x]){
        a[++pos].x=x,a[pos].y=v.first,a[pos].z=v.second;
        if(st[v.first]==0){
            dfs(v.first);
        }
    }
}

bool cmp(P2573& a,P2573& b){
    if(high[a.y] != high[b.y]){
        return high[a.y]>high[b.y];
    }
    else{
        return a.z<b.z;
    }
}

LL ans=0;
void kk(){
    sort(a+1,a+1+pos,cmp);
    for(int i=1;i<=n;i++){
        fa[i]=i;
    }

    for(int i=1;i<=pos;i++){
        int x=a[i].x,y=a[i].y,z=a[i].z;
        int fx=find(x),fy=find(y);
        if(fx!=fy){
            ans+=z;
            fa[fx]=fy;
        }
    }
}

int main(){
    cin>>n>>m;
    for(int i=1;i<=n;i++){
        cin>>high[i];
    }
    for(int i=1;i<=m;i++){
        int a,b,c;cin>>a>>b>>c;
        if(high[a]>=high[b])e[a].push_back({b,c});
        if(high[a]<=high[b])e[b].push_back({a,c});
    }

    dfs(1);
    cout<<cnt<<' ';
    kk();
    cout<<ans;
}