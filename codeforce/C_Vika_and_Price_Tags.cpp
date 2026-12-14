// https://codeforces.com/problemset/problem/1848/C
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 2e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

LL n;
LL a[N],b[N],cnt[N];

void solve(){
    cin>>n;
    for(int i=1;i<=n;i++)cin>>a[i];
    for(int i=1;i<=n;i++)cin>>b[i];
    fill(cnt,cnt+3,0);

    for(int i=1;i<=n;i++){
        if(a[i]==0&&b[i]==0)continue;
        LL cur = a[i],mod = b[i];
        LL site = 1;

        while(cur){
            if(mod>0&&cur>=2*mod){
                cur = cur%(2*mod);
            } else {
                site++;
                LL t = mod;
                mod = abs(cur-mod);
                cur = t;
            }
        }

        cnt[site%3]++;
    }

    int kinds = 0;
    for(int i=0;i<3;i++)if(cnt[i])kinds++;
    cout<<(kinds<=1?"YES":"NO")<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;cin>>t;
    while(t--)solve();
}