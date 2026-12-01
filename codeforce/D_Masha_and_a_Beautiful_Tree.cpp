#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 3e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

int n;
LL s[N],cnt;

void solve(){
    cin>>n;
    cnt = 0;
    for(int i=1;i<=n;i++){
        cin>>s[i];
        if(i>1 && s[i]<s[i-1])cnt++;
    }
    for(int len=2;len<=n;len*=2){
        for(int l=1;l<=n;l+=len){
            LL mx=0,mn=LINF;
            for(int i=l;i<l+len;i++){mx=max(mx,s[i]);mn=min(mn,s[i]);}
            if(mx-mn != len-1){cout<<-1<<qp;return;}   
        }
    }
    cout<<cnt<<qp;
}

int main(){
    int t;cin>>t;
    while(t--)solve();
}