#include<bits/stdc++.h>
using namespace std;

typedef long long LL;

LL n,m;

void solve(){
    cin>>n>>m;
    cout<<"Yes\n";
    for(int i=1;i<=n;i++){
        for(int j=1;j<=m;j++){
            LL x;
            if(m%2==0)x=(i-1)*m+j;
            else if(n%2==0)x=(j-1)*n+i;
            else{
                int k=j;
                if(i%2==0)k=(j==m?1:j+1);
                x=(i-1)*m+k;
            }
            cout<<x<<(j==m?'\n':' ');
        }
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;cin>>t;
    while(t--)solve();
}