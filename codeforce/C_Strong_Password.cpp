// https://codeforces.com/problemset/problem/1845/C
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 3e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

LL n,m;
string s;
string l,r;
int pos = 1;
set<int> mp;

void solve(){
    cin>>s>>m>>l>>r;
    pos = 1;mp.clear();
    for(auto v:s){
        if(pos > m){cout<<"NO\n";return;}
        if(v>=l[pos-1] && v<=r[pos-1])mp.insert(v);
        if(mp.size() == r[pos-1]-l[pos-1]+1){
            pos++;
            mp.clear();
        }
    }
    if(pos>m)cout<<"NO\n";
    else cout<<"YES\n";
}

int main(){
    ios::sync_with_stdio(false);
    int t;cin>>t;
    while(t--)solve();
}