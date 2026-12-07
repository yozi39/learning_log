// https://codeforces.com/contest/2288/problem/B1
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 2e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

LL x,y,m;
string s;
LL f[105],g[105];


void solve(){
    cin>>x>>y>>m>>s;
    LL f[55][105];
    memset(f,-1,sizeof f);
    f[0][y]=x;

    LL ans=x+y;
    for(int i=0;i<m;i++){
        for(int j=0;j<=100;j++){
            if(f[i][j]<0)continue;
            LL a=f[i][j];

            if(s[i]=='+'){
                if(a>0)f[i+1][j+1]=max(f[i+1][j+1],a-1);
                if(j>0)f[i+1][j+1]=max(f[i+1][j+1],a);
            }else{
                if(a>0)f[i+1][j]=max(f[i+1][j],a-1);
                if(j>0)f[i+1][j-1]=max(f[i+1][j-1],a+1);
            }
        }

        for(int j=0;j<=100;j++){
            if(f[i+1][j]>=0)ans=max(ans,f[i+1][j]+j);
        }
    }
    cout<<ans<<qp;
}



int main(){
    ios::sync_with_stdio(false);
    int t;cin>>t;
    while(t--)solve();
}