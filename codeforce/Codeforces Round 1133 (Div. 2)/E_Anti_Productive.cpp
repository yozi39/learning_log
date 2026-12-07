#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 5e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

int n,m;
LL a[N],t[N],cnt[N],pre[N];
void solve(){
    cin>>n>>m;
    for(int i=1;i<=n;i++)cin>>a[i];
    sort(a+1,a+1+n);
    pre[0] = 0;
    for(int i=1;i<=n;i++)pre[i]=pre[i-1]+a[i];
    LL mn = pre[n-1];   
    for(LL i=1;i*i<m && i<=a[n-1];i++){             
        LL x = (m-1)/i;                            
        int pos = upper_bound(a+1,a+n,i)-a;         
        LL sum = pre[n-1]-pre[pos-1]-(n-pos)*i;     
        sum += max(0LL,a[n]-x);                    
        mn = min(mn,sum);                          
    }                                              
    cout<<mn<<qp;                                  
}

int main(){
    int t;cin>>t;
    while(t--)solve();
}