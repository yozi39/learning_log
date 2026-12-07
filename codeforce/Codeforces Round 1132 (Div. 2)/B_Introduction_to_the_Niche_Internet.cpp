#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 1e6 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

int n,k;
LL a[N];
bool flag = false;

void solve(){
    cin>>n>>k;
    for(int i=1;i<=n;i++)cin>>a[i];
    sort(a+1,a+1+n);
    int cnt = 0;
    for(int i=1;i<=n;i++)if(a[i]==a[n])cnt++;
    if(cnt<=k){
        cout<<"YES\n";
        for(int i=n-k+1;i<=n;i++)cout<<a[i]<<' ';
        for(int i=n-k;i>=1;i--)cout<<a[i]<<' ';
        cout<<qp;
    } else {
        cout<<"NO\n";
    }
}

int main(){
    int t;cin>>t;
    while(t--)solve();
}