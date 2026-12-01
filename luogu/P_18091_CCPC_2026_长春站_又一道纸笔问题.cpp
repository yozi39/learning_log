#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
#define qp '\n'
const int N=1e6+5;
LL n,m,a[N];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin>>n>>m;
    LL sum=0;
    for(int i=1;i<=n;i++)
        for(int j=1;j<=m;j++){
            cin>>a[(i-1)*m+j];
            sum+=a[(i-1)*m+j];
        }

    LL link=0;
    for(int j=2;j<=m;j++){
        LL avail=0;
        for(int i=1;i<=n;i++){
            avail+=a[(i-1)*m+j-1];
            LL t=min(avail,a[(i-1)*m+j]);
            link+=t;
            avail-=t;
        }
    }

    cout<<sum-link<<qp;
    return 0;
}