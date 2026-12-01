// https://codeforces.com/problemset/problem/1183/D
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 2e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

LL n,a[N],cnt[N];

void solve(){
    cin>>n;
    for(int i=1;i<=n;i++)cnt[i]=0;
    for(int i=1;i<=n;i++){
        cin>>a[i];
        cnt[a[i]]++;
    }

    vector<LL> v;
    for(int i=1;i<=n;i++) if(cnt[i]) v.push_back(cnt[i]);
    sort(v.begin(),v.end(),greater<LL>());

    LL ret=0,last=LINF;
    for(auto c:v){
        LL cur=min(c,last-1);
        if(cur<=0)break;
        ret+=cur;
        last=cur;
    }
    cout<<ret<<qp;
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    int q;cin>>q;
    while(q--)solve();
}