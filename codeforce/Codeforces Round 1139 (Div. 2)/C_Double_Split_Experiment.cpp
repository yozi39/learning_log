// https://codeforces.com/contest/2294/problem/C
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
LL a[N],pre[N];

void solve(){
    cin>>n;
    for(int i=1;i<=n;i++){
        cin>>a[i];
        pre[i] = pre[i-1] + a[i];
    }

    map<LL,LL> mp;
    //pre[l-1],pre[r]-pre[l-1],pre[n]-pre[r]
    //pre[r]-pre[l-1] == pre[l-1]*(pre[n]-pre[r])
    //0 == pre[l-1](pre[n]+1) - pre[r]*(pre[l-1]-1)
    //pre[l-1](pre[n]-pre[r]+1) + pre[r] == 0;

    LL ret=0;
    for(int r=2;r<n;r++){
        mp[pre[r-1]]++;

        LL x=pre[r],y=pre[n]-pre[r]+1;
        if(y==0){
            if(x==0)ret+=r-1;
        }else if(x%y==0){
            ret+=mp[x/y];
        }
    }
    cout<<ret<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;cin>>t;
    while(t--)solve();
}