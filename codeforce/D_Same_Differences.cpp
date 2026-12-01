#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 2e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

int n;
LL a[N];

void solve(){
    cin>>n;
    for(int i=1;i<=n;i++)cin>>a[i];

    LL ret = 0;
    unordered_map<int,int> mp;
    for(int i=1;i<=n;i++){
        if(mp.count(a[i]-i))ret+=mp[a[i]-i];
        mp[a[i]-i]++;
    }
    cout<<ret<<qp;
}

int main(){
    int t;cin>>t;
    while(t--)solve();
}