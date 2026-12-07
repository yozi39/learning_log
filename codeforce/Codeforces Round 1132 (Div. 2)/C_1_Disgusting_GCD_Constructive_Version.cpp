#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 2e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

bool st[N];
vector<int> p;

void init(){
    for(int i=2;i<N;i++){
        if(st[i])continue;
        p.push_back(i);
        for(LL j=1LL*i*i;j<N;j+=i)st[j] = 1;
    }
}

void solve(){
    int n;cin>>n;
    for(int i=1;i<=n;i++){
        int x;cin>>x;
        auto it = upper_bound(p.begin(),p.end(),x);
        cout<<*it<<' ';
    }
    cout<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    init();
    int t;cin>>t;
    while(t--)solve();
}