#include<bits/stdc++.h>
using namespace std;
typedef long long LL;

const int N = 1e5+5;

LL n;
LL a[N];

void solve(){
    cin>>n;
    for(int i=1;i<=n;i++)cin>>a[i];

    for(int i=2;i<=n/2;i++){
        LL j = n-i+1;
        LL bf = (a[i]==a[i-1]) + (a[j]==a[j+1]);
        LL af = (a[j]==a[i-1]) + (a[i]==a[j+1]);
        if(af<bf) swap(a[i],a[j]);
    }
    LL sum = 0;
    for(int i=2;i<=n;i++) sum += a[i]==a[i-1];
    cout<<sum<<'\n';

}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;cin>>t;
    while(t--)solve();
    return 0;
}