// https://codeforces.com/problemset/problem/706/D
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 2e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

LL q;
int tree[N*30][2];
int p[N*30],id;

void insert(LL x){
    int cur = 0;
    p[cur]++;
    for(int k=30;k>=0;k--){
        int path = x>>k&1;
        if(!tree[cur][path])tree[cur][path] = ++id;
        cur = tree[cur][path];
        p[cur]++;
    }
}

LL query(LL x){
    int cur = 0;
    LL ret = 0;
    for(int k = 30;k>=0;k--){
        int path = x>>k&1^1;
        if(tree[cur][path]&&p[tree[cur][path]]){
            cur = tree[cur][path];
            ret |= 1LL<<k;
        } else {
            cur = tree[cur][path^1];
        }
    }
    return ret;
}

void erase(LL x){
    LL cur = 0;
    p[cur]--;
    for(int k = 30;k>=0;k--){
        int path = x>>k&1;
        cur = tree[cur][path];
        p[cur]--;
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin>>q;
    insert(0);
    while(q--){
        char op;
        LL x;cin>>op>>x;
        switch (op)
        {
        case '+':
            insert(x);
            break;
        case '-':
            erase(x);
            break;
        case '?':
            cout<<query(x)<<qp;
            break;
        }
    }
}