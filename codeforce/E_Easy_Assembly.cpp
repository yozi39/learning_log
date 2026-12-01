// https://codeforces.com/problemset/problem/1773/E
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
LL k[N];
vector<LL> b[N];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin>>n;
    vector<LL> all;
    for(int i=1;i<=n;i++){
        cin>>k[i];
        for(int j=1;j<=k[i];j++){
            LL a;cin>>a;
            b[i].push_back(a);
            all.push_back(a);
        }
    }

    sort(all.begin(),all.end());
    map<LL,int> rk;
    for(int i=0;i<all.size();i++) rk[all[i]] = i;

    LL s = 0;
    for(int i=1;i<=n;i++){
        for(int j=1;j<k[i];j++){
            if(rk[b[i][j]] != rk[b[i][j-1]] + 1) s++;
        }
    }

    cout<<s<<' '<<n+s-1<<'\n';
}