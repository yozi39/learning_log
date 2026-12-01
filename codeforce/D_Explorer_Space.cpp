#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;

const int N = 1e6+5,M = 500+5,LINF = 0x3f3f3f3f3f3f3f3f;

LL n,m,k;
// vector<PLL> edge[N];
LL row[M][M],line[M][M];
LL ret[M][M];
LL dp[M][M][20];

int main(){
    cin>>n>>m>>k;
    for(int i=1;i<=n;i++){
        for(int j=1;j<m;j++){
            int a;cin>>a;
            row[i][j] = a;
        }
    }
    for(int i=1;i<n;i++){
        for(int j=1;j<=m;j++){
            int a;cin>>a;
            line[i][j] = a;
        }
    }

    memset(dp,0x3f,sizeof dp); // 全部无穷大，网格外一圈永远不会被选中
    for(int i=1;i<=n;i++){
        for(int j=1;j<=m;j++){
            dp[i][j][0] = 0; // 只有网格内：走 0 步路费为 0
        }
    }

    for(int h=1;h<=k/2;h++){ // 步数在最外层：第 h 层只依赖第 h-1 层
        for(int i=1;i<=n;i++){
            for(int j=1;j<=m;j++){
                dp[i][j][h] = min({dp[i-1][j][h-1]+line[i-1][j], // 往上
                dp[i+1][j][h-1]+line[i][j], // 往下
                dp[i][j-1][h-1]+row[i][j-1], // 往左
                dp[i][j+1][h-1]+row[i][j]}); // 往右
            }
        }
    }

    if(k&1){
        for(int i=1;i<=n;i++){
            for(int j=1;j<=m;j++){
                cout<<-1<<' ';
            }
            cout<<'\n';
        }
    } else {
        for(int i=1;i<=n;i++){
            for(int j=1;j<=m;j++){
                cout<<2*dp[i][j][k/2]<<' ';
            }
            cout<<'\n';
        }
    }
}