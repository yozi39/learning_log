// https://codeforces.com/contest/2289/problem/D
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
LL a[N],tr[N];
struct node{
    LL p,id;
}b[N];

void add(int x){
    for(;x<=n;x+=x&-x)tr[x]++;
}

LL query(int x){
    LL ret=0;
    for(;x;x-=x&-x)ret+=tr[x];
    return ret;
}

void solve(){
    cin>>n;
    bool ok=1;
    for(int i=1;i<=n;i++){
        cin>>a[i];
        b[i].p=b[i-1].p+a[i];
        b[i].id=i;
        if(b[i].p<0)ok=0;
    }

    if(!ok){
        cout<<-1<<qp;
        return;
    }

    sort(b+1,b+1+n,[](node& a,node& b){
        if(a.p!=b.p)return a.p<b.p;
        return a.id<b.id;
    });

    fill(tr+1,tr+n+1,0);
    LL ret=0;
    for(int i=1;i<=n;i++){
        ret+=i-1-query(b[i].id);
        add(b[i].id);
    }
    cout<<ret<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    int t;cin>>t;
    while(t--)solve();
}