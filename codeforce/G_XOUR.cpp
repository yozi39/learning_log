// https://codeforces.com/problemset/problem/1971/G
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
LL a[N];
string s[N];
LL to[N];

void solve(){
    cin>>n;
    for(int i=1;i<=n;i++){
        cin>>a[i];
    }

    map<LL,vector<LL>> ran;

    for(int i=1;i<=n;i++){
        ran[a[i]>>2].push_back(i);
    }
    
    for(auto &[x,v]:ran){
        vector<LL> tmp;

        for(auto t:v)tmp.push_back(a[t]);

        sort(tmp.begin(),tmp.end());

        for(int i=0;i<v.size();i++){
            a[v[i]]=tmp[i];
        }
    }

    for(int i=1;i<=n;i++)cout<<a[i]<<' ';
    cout<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;cin>>t;
    while(t--)solve();
}