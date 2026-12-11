// https://codeforces.com/problemset/problem/1744/F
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
LL p[N],pos[N];

void solve(){
    cin>>n;
    for(int i=1;i<=n;i++){
        cin>>p[i];
        pos[p[i]] = i;
    }

    LL L = pos[0],R = pos[0],cnt = 1,ret = 1;
    for(int len = 2;len<=n;len++){
        LL m = (len+1)/2;
        while(cnt < m){
            L = min(L,pos[cnt]);
            R = max(R,pos[cnt]);
            cnt++;
        }
        LL lo = max(1LL,R-len+1);
        LL hi = min(L,n-len+1);
        if(hi >= lo) ret += hi-lo+1;
    }
    cout<<ret<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;cin>>t;
    while(t--)solve();
}