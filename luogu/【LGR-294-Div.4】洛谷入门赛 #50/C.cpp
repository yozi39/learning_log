#include<bits/stdc++.h>
using namespace std;
typedef long long LL;

const int N=1e3+5;

int n,m;
int a[N][N];
int ma[N];

int main(){
    cin>>n>>m;
    int p=1;
    for(int i=1;i<=n;i++){
        int maxx=0;
        for(int j=1;j<=m;j++){
            cin>>a[i][j];
            maxx=max(maxx,a[i][j]);
        }
        ma[p++]=maxx;
    }
    //

    int ret=1e9;
    for(int i=1;i<p;i++){
        ret=min(ret,ma[i]);
    }
    cout<<ret;
}