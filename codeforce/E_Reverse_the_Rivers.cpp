// https://codeforces.com/problemset/problem/2036/E
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 1e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

LL n,k,q;
vector<vector<LL>> a,b;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin>>n>>k>>q;
    a.assign(n+5,vector<LL>(k+5));
    b.assign(k+5,vector<LL>(n+5));

    for(int i=1;i<=n;i++){
        for(int j=1;j<=k;j++){
            cin>>a[i][j];
            b[j][i] = b[j][i-1] | a[i][j];
        }
    }

    while(q--){
        LL m;cin>>m;
        LL l=1,r=n;

        for(int i=1;i<=m;i++){
            LL reg,aim;char op;cin>>reg>>op>>aim;
            if(op == '<'){
                LL pos = lower_bound(b[reg].begin()+1,b[reg].begin()+1+n,aim)-b[reg].begin();
                r = min(r,pos-1);
            } else {
                LL pos = upper_bound(b[reg].begin()+1,b[reg].begin()+1+n,aim)-b[reg].begin();
                l = max(l,pos); 
            }
        }

        if(l<=r){
            cout<<l<<qp;
        } else {
            cout<<-1<<qp;
        }
    }
}