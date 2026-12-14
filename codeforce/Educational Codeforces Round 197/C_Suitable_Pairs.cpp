// https://codeforces.com/contest/2293/problem/C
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
map<LL,LL> mp,pos;

void solve(){
    mp.clear();
    pos.clear();
    cin>>n;
    for(int i=1;i<=n;i++)cin>>a[i];

    LL ret=0,l=1;
    for(int r=1;r<=n;r++){
        ret+=mp[a[r]];

        while(l<pos[a[r]]){
            mp[a[l]]--;
            l++;
        }

        mp[a[r]]++;
        pos[a[r]]=r;
    }
    cout<<ret<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;cin>>t;
    while(t--)solve();
}