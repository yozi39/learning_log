#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
#define qp '\n'
const int N = 2e5+5;

int n;
string w[N];
LL v[N];

void solve(){
    cin>>n;
    for(int i=1;i<=n;i++) cin>>w[i];
    int ret=0;
    for(char ch='a';ch<='e';ch++){
        for(int i=1;i<=n;i++){
            int c=count(w[i].begin(),w[i].end(),ch);
            v[i]=c-((int)w[i].size()-c);
        }
        sort(v+1,v+n+1,greater<LL>());
        LL sum=0; int k=0;
        for(int i=1;i<=n;i++){
            sum+=v[i];
            if(sum<=0) break;
            k=i;
        }
        ret=max(ret,k);
    }
    cout<<ret<<qp;
}
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;cin>>t;
    while(t--)solve();
    return 0;
}
