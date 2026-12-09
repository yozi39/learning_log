// https://codeforces.com/problemset/problem/1715/D
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 2e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

LL n,q;
vector<PLL> edge[N];
LL can[N],ret[N];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin>>n>>q;
    for(int k=1;k<=q;k++){
        LL i,j,x;cin>>i>>j>>x;
        edge[i].push_back({j,x});
        edge[j].push_back({i,x});
    }

    for(int i=1;i<=n;i++){
        can[i] = (1LL<<30)-1;
        for(auto v:edge[i]){
            can[i] &= v.second;
        }
    }

    for(int i=1;i<=n;i++){
        ret[i] = 0;

        for(auto [j,k]:edge[i]){
            if(j>i){
                ret[i] |= k&~can[j];
            } else if(j<i) {
                ret[i] |= k&~ret[j];
            } else {
                ret[i] |= k;
            }
        }
    }

    for(int i=1;i<=n;i++){
        cout<<ret[i]<<' ';
    }
    cout<<qp;
}