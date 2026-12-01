// https://codeforces.com/problemset/problem/1857/f
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 2e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

LL n,q,id;
LL a[N],t[N],cnt[N];
map<LL,LL> mp;

void solve(){
    cin>>n;
    id = 0;mp.clear();
    for(int i=1;i<=n;i++){
        cin>>a[i];
    }

    for(int i=0;i<=n;i++)cnt[i] = 0;
    for(int i=1;i<=n;i++){
        if(!mp.count(a[i])){
            mp[a[i]] = ++id;
        }
        cnt[mp[a[i]]]++;
    }

    cin>>q;
    for(int i=1;i<=q;i++){
        LL x,y;cin>>x>>y;
        LL t1,t2,delta;
        delta = x*x-4*y;
        if(delta<0){
            cout<<0<<' ';
            continue;
        }
        LL s = sqrtl(delta);
        while(s*s > delta) s--;
        while((s+1)*(s+1) <= delta) s++;
        if(s*s != delta){
            cout<<0<<' ';
            continue;
        }
        t1 = (x+s)/2;
        t2 = (x-s)/2;

        if(t1 == t2){
            LL c = cnt[mp[t1]];
            cout<<c*(c-1)/2<<' ';
        } else {
            cout<<cnt[mp[t1]]*cnt[mp[t2]]<<' ';
        }
    }
    cout<<'\n';
}


int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;cin>>t;
    while(t--)solve();
}