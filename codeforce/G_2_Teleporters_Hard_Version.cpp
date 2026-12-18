// https://codeforces.com/problemset/problem/1791/G2
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 2e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

LL n,c;
LL a[N],pre[N];
struct node{
    LL c,id;

    bool operator<(const node& o) const {
        if(c == o.c)return id<o.id;
        return c<o.c;
    }
}b[N];

void solve(){
    cin>>n>>c;
    for(int i=1;i<=n;i++)cin>>a[i];
    for(int i=1;i<=n;i++){
        b[i].c = min(a[i]+i,a[i]+n-i+1);
        b[i].id = i;
    }

    sort(b+1,b+1+n);
    for(int i=1;i<=n;i++)pre[i] = pre[i-1]+b[i].c;

    LL ret = 0;
    for(int i=1;i<=n;i++){
        LL id = b[i].id,curc = c;
        LL sc = id+a[id];curc-=sc;
        if(curc<0)continue;

        LL pos = upper_bound(pre+1,pre+1+n,curc)-pre-1;

        if(pos>=i) {
            if(pos==n||curc-pre[pos]+b[i].c<b[pos+1].c)pos--;
        }

        ret = max(ret,pos+1);
    }
    cout<<ret<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;cin>>t;
    while(t--)solve();
}