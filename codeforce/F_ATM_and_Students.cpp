#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 2e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

LL n,s;
LL a[N],pre[N];
vector<LL> dot;

void solve(){
    cin>>n>>s;
    for(int i=1;i<=n;i++)cin>>a[i];

    LL now=s,len=0;
    int l=1,ret1=0,ret2=0;

    for(int r=1;r<=n;r++){
        now+=a[r];

        while(now<0 && l<=r){
            now-=a[l];
            l++;
        }

        if(r-l+1>len){
            len=r-l+1;
            ret1=l;
            ret2=r;
        }
    }

    if(len)cout<<ret1<<' '<<ret2<<qp;
    else cout<<-1<<qp;
}

int main(){
    int t;cin>>t;
    while(t--)solve();
}