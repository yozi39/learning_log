#include<bits/stdc++.h>
using namespace std;
typedef long long LL;

const int N = 55,M=1e5+5;

LL m,x;
struct node{
    LL c,h;
}a[N];
LL f[N][M];

void solve(){
    cin>>m>>x;
    LL S = 0;
    for(int i=1;i<=m;i++){cin>>a[i].c>>a[i].h; S += a[i].h;}
    
    f[0][0] = 0;
    for(int j=1;j<=S;j++) f[0][j] = -1;   // -1 = 到不了
    
    for(int i=1;i<=m;i++){
        for(int j=0;j<=S;j++){
            f[i][j] = f[i-1][j]==-1 ? -1 : f[i-1][j]+x;          // 不买，领工资
            if(j>=a[i].h && f[i-1][j-a[i].h] >= a[i].c)           // 买得起
                f[i][j] = max(f[i][j], f[i-1][j-a[i].h]-a[i].c+x);
        }
    }
    
    for(LL j=S;j>=0;j--){
        if(f[m][j]>=0){ cout<<j<<'\n'; return; }
    }

}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;cin>>t;
    while(t--)solve();
    return 0;
}
