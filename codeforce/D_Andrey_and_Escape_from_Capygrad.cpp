// https://codeforces.com/contest/1859/problem/D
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
struct node{ LL l,r; bool operator<(const node&o)const{ return l<o.l; } };
node a[N];
vector<LL> L,R;

void solve(){
    cin>>n;
    for(int i=1;i<=n;i++)cin>>a[i].l>>a[i].r>>a[i].r>>a[i].r;

    sort(a+1,a+1+n);
    L.clear();R.clear();
    LL cl = a[1].l, cr = a[1].r;
    for(int i=2;i<=n;i++){
        if(a[i].l <= cr){
            cr = max(cr, a[i].r);
        } else {
            L.push_back(cl); R.push_back(cr);
            cl = a[i].l; cr = a[i].r;
        }
    }
    L.push_back(cl); R.push_back(cr);

    LL q;cin>>q;
    while(q--){
        LL x;cin>>x;
        int k = upper_bound(L.begin(),L.end(),x) - L.begin() - 1;
        if(k>=0 && x<=R[k]) cout<<R[k]<<' ';
        else cout<<x<<' ';
    }
    cout<<'\n';
}

int main(){
    ios::sync_with_stdio(false);
    int t;cin>>t;
    while(t--)solve();
}