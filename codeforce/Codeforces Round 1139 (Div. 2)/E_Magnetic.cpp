// https://codeforces.com/contest/2294/problem/E
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 2e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

LL n,a,b;
vector<LL> edge[N];

LL da[N];bool st[N];
void bfs1(){
    fill(st,st+1+n,0);
    da[a] = 0;
    queue<LL> q;
    q.push(a);
    st[a] = 1;

    while(q.size()){
        auto x = q.front();q.pop();

        for(auto y:edge[x]){
            if(!st[y]){
                st[y] = 1;
                q.push(y);
                da[y] = da[x]+1;
            }            
        }
    }
}

LL db[N];
void bfs2(){
    fill(st,st+1+n,0);
    db[b] = 0;
    queue<LL> q;
    q.push(b);
    st[b] = 1;

    while(q.size()){
        auto x = q.front();q.pop();

        for(auto y:edge[x]){
            if(!st[y]){
                st[y] = 1;
                q.push(y);
                db[y] = db[x]+1;
            }            
        }
    }
}

LL ga[N],gb[N];
void dijkstra(LL d[],LL g[]){
    fill(st,st+1+n,0);
    fill(g,g+1+n,LINF);
    priority_queue<PLL,vector<PLL>,greater<PLL>> heap;
    for(int i=1;i<=n;i++){
        if(edge[i].size()==1){
            g[i] = d[i];
            heap.push({g[i],i});
        }
    }
    while(heap.size()){
        auto head = heap.top();heap.pop();
        if(st[head.second])continue;
        st[head.second] = 1;
        for(auto y:edge[head.second]){
            if(g[y] > g[head.second]+1){
                g[y] = g[head.second]+1;
                heap.push({g[y],y});
            }
        }
    }
}

// 改：token 能不能在第 T 步站在 x 上（d = 直接走的距离，g = 绕叶子的值）
bool can(LL T,LL d,LL g){
    return (T>=d && (T-d)%2==0) || T>=g;
}

void solve(){
    cin>>n>>a>>b;
    for(int i=1;i<=n;i++)edge[i].clear();
    for(int i=1;i<n;i++){
        LL a,b;cin>>a>>b;
        edge[a].push_back(b);
        edge[b].push_back(a);        
    }

    bfs1();
    bfs2();

    dijkstra(da,ga);
    dijkstra(db,gb);

    LL ret = LINF;
    for(int i=1;i<=n;i++){
        if(edge[i].size() != 2){
            LL M = max(da[i],db[i]);
            LL c[6] = {M, M+1, max(M,ga[i]), max(M,ga[i])+1, max(M,gb[i]), max(M,gb[i])+1};
            for(int k=0;k<6;k++)
                if(can(c[k],da[i],ga[i]) && can(c[k],db[i],gb[i])) ret = min(ret,c[k]);
        }
    }
    cout<<ret<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;cin>>t;
    while(t--)solve();
}