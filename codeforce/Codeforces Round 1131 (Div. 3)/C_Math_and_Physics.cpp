#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 2e5 + 5;

int n;
LL a[N];

void solve(){
    cin>>n;
    LL sum = 0,cnt = 0;
    bool flag = false;

    for(int i=1;i<=n;i++){
        int x;cin>>x;
        if(x==1)cnt++;
        if(i>1 && i<n && x>1)flag = true;
        sum += x;
    }

    if(cnt==n)cout<<-1<<qp;
    else if(flag)cout<<sum-1<<qp;
    else cout<<sum-(n-1)<<qp;
}

int main(){
    int t;cin>>t;
    while(t--)solve();
}