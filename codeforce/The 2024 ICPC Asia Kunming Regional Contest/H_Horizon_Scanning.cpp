#include<bits/stdc++.h>
using namespace std;

typedef long long LL;
typedef pair<LL,LL> PLL;

const int N = 2e5+5;
const double PI = acos(-1.0);

int n,k;
PLL loc[N];
double a[N<<1];

void solve(){
    cin>>n>>k;
    for(int i=1;i<=n;i++){
        cin>>loc[i].first>>loc[i].second;
        a[i]=atan2(loc[i].second,loc[i].first);
        if(a[i] < 0)a[i] += 2*PI;
    }
    sort(a+1,a+1+n);
    for(int i=1;i<=n;i++)a[i+n]=a[i]+2*PI;
    double ret = 0;
    for(int i=1;i<=n;i++){
        ret = max(ret,a[i+k]-a[i]);
    }
    cout<<fixed<<setprecision(10)<<ret<<'\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;cin>>t;
    while(t--)solve();
}