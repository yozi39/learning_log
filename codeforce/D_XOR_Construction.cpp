// https://codeforces.com/problemset/problem/1895/D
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
LL a[N],p[N];
int tree[N*20][2];
LL id;

void insert(LL x){
    int cur = 0;
    for(int k=17;k>=0;k--){
        int path = x>>k&1;
        if(!tree[cur][path])tree[cur][path] = ++id;
        cur = tree[cur][path];
    }
}

LL find(LL x){
    int cur = 0;
    LL res = 0;
    for(int k=17;k>=0;k--){
        int path = (x>>k&1)^1;
        if(tree[cur][path]){
            cur = tree[cur][path];
            res |= 1LL<<k;
        }else{
            cur = tree[cur][path^1];
        }
    }
    return res;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin>>n;
    for(int i=1;i<n;i++)cin>>a[i];

    p[1] = 0;
    insert(p[1]);
    for(int i=2;i<=n;i++){
        p[i] = p[i-1]^a[i-1];
        insert(p[i]);
    }

    LL b = 0;
    for(LL x=0;x<n;x++){
        if(find(x) <= n-1){
            b = x;
            break;
        }
    }
    for(int i=1;i<=n;i++)cout<<(b^p[i])<<" ";
    cout<<qp;
}