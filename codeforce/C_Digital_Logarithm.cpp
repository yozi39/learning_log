#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
#define qp '\n'
const int N = 2e5+5;

LL n,ret;
LL a[N],b[N],cnta[10],cntb[10];

int len(LL x){ return to_string(x).size(); }

void solve(){
    cin>>n;
    ret=0;
    memset(cnta,0,sizeof cnta);
    memset(cntb,0,sizeof cntb);
    map<LL,LL> ma,mb;
    for (int i = 1; i <= n; i++) {
        cin>>a[i];
        if(a[i]>9) ma[a[i]]++;
        else cnta[a[i]]++;
    }
    for (int i = 1; i <= n; i++) {
        cin>>b[i];
        if(b[i]>9) mb[b[i]]++;
        else cntb[b[i]]++;
    }

    for(auto [x,c]:ma){
        LL m=min(c,mb[x]);
        c-=m; mb[x]-=m;
        ret+=c; cnta[len(x)]+=c;
    }
    for(auto [x,c]:mb){
        ret+=c; cntb[len(x)]+=c;
    }

    for(int i=2;i<=9;i++){
        ret+=abs(cnta[i]-cntb[i]);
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