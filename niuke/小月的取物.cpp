#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
const int N = 5005;
const LL LINF = 0x3f3f3f3f3f3f3f3f;

int n;
LL a[N];
LL f[N][N];
LL ans = LINF;

void go(int m,int j,int p){
    LL v = f[j][p];
    if(v >= LINF) return;
    if(m == n){
        ans = min(ans, v + abs(a[j]-a[p]));
        return;
    }
    int i = m+1;
    f[i][j] = min(f[i][j], v + abs(a[j]-a[p]));
    f[j][i] = min(f[j][i], v + abs(a[i]-a[p]));
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin>>n;
    for(int i=1;i<=n;i++)cin>>a[i];
    if(n==1){ cout<<0<<'\n'; return 0; }

    memset(f,0x3f,sizeof f);
    f[2][1] = 0;
    f[1][2] = 0;

    for(int m=2;m<=n;m++){
        for(int k=1;k<m;k++){
            go(m,m,k);
            go(m,k,m);
        }
    }
    cout<<ans<<'\n';
}