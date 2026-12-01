#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 1e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

int n;
LL a[N],diff[N],pre[N];

int main(){
    cin>>n;
    for(int i=1;i<=n;i++)cin>>a[i];

    for(int i=2;i<=n;i++){
        diff[i]=abs(a[i]-a[i-1]);
        if(i&1)diff[i]=-diff[i];
        pre[i]=pre[i-1]+diff[i];
    }

    LL sum=0,minn=0,maxn=0;
    for(int i=2;i<=n;i++){
        sum=max({sum,pre[i]-minn,maxn-pre[i]});
        minn=min(minn,pre[i]);
        maxn=max(maxn,pre[i]);
    }
    cout<<sum;
}