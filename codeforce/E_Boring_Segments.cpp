#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
#define qp '\n'
#define lc p<<1
#define rc p<<1|1

const int N = 3e5+5,M = 1e6+5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
//用一个mn来维护区间内最少被覆盖的次数可以快速的判断有没有断
int n,m;
struct node{
    int l,r;
    LL w;
}a[N];
struct tnode{
    int l,r,mn,add;
}tr[M<<2];

void pushup(int p){
    tr[p].mn = min(tr[lc].mn,tr[rc].mn);
}

void build(int p,int l,int r){
    tr[p] = {l,r,0,0};
    if(l == r)return;
    int mid = (l+r)>>1;
    build(lc,l,mid);
    build(rc,mid+1,r);
}

void lazy(int p,int k){
    tr[p].mn += k;
    tr[p].add += k;
}

void pushdown(int p){
    if(tr[p].add){
        lazy(lc,tr[p].add);
        lazy(rc,tr[p].add);
        tr[p].add = 0;
    }
}

void modify(int p,int x,int y,int k){
    int l = tr[p].l,r = tr[p].r;
    if(x<=l && r<=y){
        lazy(p,k);
        return;
    }

    pushdown(p);
    int mid = (l+r)>>1;
    if(x<=mid)modify(lc,x,y,k);
    if(y>mid)modify(rc,x,y,k);
    pushup(p);
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin>>n>>m;
    for(int i=1;i<=n;i++){
        cin>>a[i].l>>a[i].r>>a[i].w;
    }
    sort(a+1,a+n+1,[](const node& x,const node& y){
        return x.w<y.w;
    });

    // 位置i表示整数点i与i+1之间的间隔
    build(1,1,m-1);

    int L = 1;
    LL ans = LINF;
    for(int R=1;R<=n;R++){
        // 加入第R条线段
        modify(1,a[R].l,a[R].r-1,1);

        // 每个间隔都被覆盖，当前可以走通
        while(tr[1].mn>0){
            ans = min(ans,a[R].w-a[L].w);

            // 尝试删除权值最小的线段
            modify(1,a[L].l,a[L].r-1,-1);
            L++;
        }
    }

    cout<<ans<<qp;
}