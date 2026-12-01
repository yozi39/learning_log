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
vector<int> edge1[N],edge2[N];
char s[N];
int r[N],l[N];

void solve(){
    cin>>n;
    for(int i=1;i<=n;i++){
        cin>>s[i];
    }

    for(int i=n;i>=0;i--){
        if(i+1<=n && s[i+1]=='R'){
            if(i+2<=n && s[i+2]=='L') r[i] = 2+r[i+2];   // 连走两步，方向复原，接上 i+2 的结果
            else r[i] = 1;                              // 只能走一步
        } else r[i] = 0;                                // 一步都走不了
    }

    for(int i=0;i<=n;i++){
        if(i-1>=0 && s[i] == 'L'){
            if(i-2>=0 && s[i-1]=='R')l[i] = 2+l[i-2];
            else l[i] = 1;
        } else l[i] = 0;
    }

    for(int i=0;i<=n;i++)cout<<l[i]+r[i]+1<<' ';
    cout<<qp;
}

int main(){
    int t;cin>>t;
    while(t--)solve();
}