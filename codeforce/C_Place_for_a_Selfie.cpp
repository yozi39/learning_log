// https://codeforces.com/problemset/problem/1805/C
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 2e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

LL n,m;
struct node{
    LL a,b,c;
}a[N];
LL k[N];

void solve(){
    cin>>n>>m;
    for(int i=1;i<=n;i++)cin>>k[i];
    for(int i=1;i<=m;i++)cin>>a[i].a>>a[i].b>>a[i].c;

    sort(k+1,k+1+n);
    for(int i=1;i<=m;i++){
        LL a=::a[i].a,b=::a[i].b,c=::a[i].c;
        if(a*c<=0){cout<<"NO\n";continue;}

        LL p = lower_bound(k+1,k+1+n,b)-k;
        bool ok=false; LL best=0;
        if(p<=n && (b-k[p])*(b-k[p]) < 4*a*c){ok=true;best=k[p];}
        else if(p>1 && (b-k[p-1])*(b-k[p-1]) < 4*a*c){ok=true;best=k[p-1];}

        if(ok) cout<<"YES\n"<<best<<qp;
        else cout<<"NO\n";
    }
    cout<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;cin>>t;
    while(t--)solve();
}