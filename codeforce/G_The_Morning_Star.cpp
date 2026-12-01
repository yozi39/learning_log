// https://codeforces.com/problemset/problem/1850/G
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
struct node{LL x,y;}a[N];

void solve(){
    cin>>n;
    map<LL,LL> cntx, cnty, cntf, cntb;
    for(int i=1;i<=n;i++){
        cin>>a[i].x>>a[i].y;
        cntx[a[i].x]++;
        cnty[a[i].y]++;
        cntf[a[i].y-a[i].x]++;
        cntb[a[i].y+a[i].x]++;
    }
    
    LL ret = 0;
    for(auto [k,c] : cntx) ret += c*(c-1);
    for(auto [k,c] : cnty) ret += c*(c-1);
    for(auto [k,c] : cntf) ret += c*(c-1);
    for(auto [k,c] : cntb) ret += c*(c-1);
    cout<<ret<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    int t;cin>>t;
    while(t--)solve();
}