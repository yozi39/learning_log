#include<bits/stdc++.h>
using namespace std;

const int N=105;
int f[N][N];
int n,m;
vector<int> pos;

int main(){
    cin>>n>>m;
    for(int i=1;i<=m;i++){
        int a;cin>>a;
        pos.push_back(a);
    }
    for(int i=1;i<=n;i++){
        for(int j=1;j<=n;j++){
            cin>>f[i][j];   
        }
    }

    //floyd
    for(int k=1;k<=n;k++){
        for(int i=1;i<=n;i++){
            for(int j=1;j<=n;j++){
                f[i][j]=min(f[i][j],f[i][k]+f[k][j]);
            }
        }
    }
    int ans=0;
    for(int i=1;i<pos.size();i++){
        ans+=f[pos[i-1]][pos[i]];
    }
    cout<<ans;
}