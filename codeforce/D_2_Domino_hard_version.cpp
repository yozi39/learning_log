// https://codeforces.com/problemset/problem/1551/D2
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

int n,m,k;
char a[105][105];

void solve(){
    cin>>n>>m>>k;
    int x=n/2*2,y=m/2*2;

    if(n&1)k-=m/2;
    if(k<0 || k%2 || k>x*y/2){
        cout<<"NO\n";
        return;
    }

    cout<<"YES\n";

    if(n&1){
        for(int j=1;j<=m;j+=2)
            a[n][j]=a[n][j+1]='e'+j/2%2;
    }
    if(m&1){
        for(int i=1;i<=n;i+=2)
            a[i][m]=a[i+1][m]='e'+i/2%2;
    }

    for(int i=1;i<=x;i+=2){
        for(int j=1;j<=y;j+=2){
            char c='a'+2*((i/2+j/2)%2);
            if(k){
                a[i][j]=a[i][j+1]=c;
                a[i+1][j]=a[i+1][j+1]=c+1;
                k-=2;
            }else{
                a[i][j]=a[i+1][j]=c;
                a[i][j+1]=a[i+1][j+1]=c+1;
            }
        }
    }

    for(int i=1;i<=n;i++){
        for(int j=1;j<=m;j++)cout<<a[i][j];
        cout<<qp;
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;cin>>t;
    while(t--)solve();
}