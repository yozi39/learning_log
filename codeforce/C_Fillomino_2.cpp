#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<int,int> PII;

#define qp '\n'

const int M = 505;

int n;
LL a[M],ret[M][M];

void dfs(int x,int y,int left,LL v){
    ret[x][y] = v;
    if(--left == 0)return;
    if(y-1>=1 && ret[x][y-1]==0) dfs(x,y-1,left,v);
    else dfs(x+1,y,left,v);
}

int main(){
    cin>>n;
    for(int i=1;i<=n;i++)cin>>a[i];

    for(int i=1;i<=n;i++)dfs(i,i,a[i],a[i]);

    for(int i=1;i<=n;i++){
        for(int j=1;j<=i;j++)cout<<ret[i][j]<<' ';
        cout<<qp;
    }
}