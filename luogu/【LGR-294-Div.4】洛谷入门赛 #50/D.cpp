#include<bits/stdc++.h>
using namespace std;
using LL= long long;

const int N=1e3+5;

int n,m;
LL a[2][N][N];

int main(){
    cin>>n>>m;for(int i=1;i<=n;i++){
        for(int j=1;j<=m;j++){
            cin>>a[0][i][j];
        }
    }

    char now;
    cin>>now;
    int cur=0;
    int cnt=now-'A';
    while(cnt--){
        int ne=cur^1;
        for(int i=1;i<n;i++){
            for(int j=1;j<m;j++){
                a[ne][i][j]
                    =a[cur][i][j]*a[cur][i+1][j+1]
                    -a[cur][i+1][j]*a[cur][i][j+1];
            }
        }
        n--;m--;cur=ne;
    }
    cout<<n<<' '<<m<<'\n';
    for(int i=1;i<=n;i++){
        for(int j=1;j<=m;j++){
            cout<<a[cur][i][j]<<' ';
        }
        cout<<'\n';
    }
}