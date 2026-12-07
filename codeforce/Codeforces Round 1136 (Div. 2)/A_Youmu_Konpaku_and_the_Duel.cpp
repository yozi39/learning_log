// https://codeforces.com/contest/2288/problem/A
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 2e5 + 5;

LL n;

void solve(){
    cin>>n;
    int ans=n;

    for(int i=0;i<ans;i++){
        int hp=n;
        int a=i+1;
        int cnt=i;

        while(hp>0){
            hp-=a;
            cnt++;
            if(a>1)a--;
        }

        ans=min(ans,cnt);
    }

    cout<<ans<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    int t;cin>>t;
    while(t--)solve();
}