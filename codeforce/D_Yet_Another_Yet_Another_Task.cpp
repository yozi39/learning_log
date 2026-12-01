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
int a[N];
LL pre[N];

int main(){
    cin>>n;
    for(int i=1;i<=n;i++)cin>>a[i];

    LL sum=0;
    for(int i=0;i<=30;i++){
        pre[0]=0;
        for(int r=1;r<=n;r++){
            if(a[r]>i){
                pre[r]=0;
                continue;
            }
            pre[r]=pre[r-1]+a[r];
            if(pre[r]<0)pre[r]=0;

            sum=max(sum,pre[r]-i);
        }
    }
    cout<<sum<<qp;
}