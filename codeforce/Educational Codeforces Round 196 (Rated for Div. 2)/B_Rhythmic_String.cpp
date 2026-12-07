#include<bits/stdc++.h>
using namespace std;
typedef long long LL;

const int N = 5005;

int n;
LL a[N];

void solve(){
    cin>>n;
    for(int i=1;i<=n;i++)cin>>a[i];

    int cnt = 0,ret = 1e9;
    for(int i=1;i<=n;i++){
        cnt = 0;
        for(int j=1;j<=n;j++){
            if(a[j]%a[i])cnt++;
        }
        ret = min(cnt,ret);
    }
    cout<<ret<<'\n';
}

int main(){
    int t;cin>>t;
    while(t--)solve();
}