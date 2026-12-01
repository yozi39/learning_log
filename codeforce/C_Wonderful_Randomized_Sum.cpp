#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 2e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

int n;
LL a[N],pre[N],rpre[N];

int main(){
    cin>>n;
    pre[0] = 0;
    for(int i=1;i<=n;i++){
        cin>>a[i];
        pre[i] = a[i] + pre[i-1];
    }
    rpre[n+1] = 0;
    for(int i=n;i>=1;i--){
        rpre[i] = rpre[i+1] + a[i];
    }

    LL ret = 0,cur = 0;
    for(int r=1;r<=n;r++){
        cur += a[r];
        ret = max(ret,cur);
        if(cur<=0)cur = 0;
    }
    cout<<2*ret-pre[n];
}