// https://codeforces.com/problemset/problem/1793/D
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;

const int N = 2e5 + 5;

LL n;
LL p[N],q[N],pp[N],pq[N];

LL f(LL len){ return len*(len+1)/2; }

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin>>n;
    for(int i=1;i<=n;i++){cin>>p[i]; pp[p[i]]=i;}
    for(int i=1;i<=n;i++){cin>>q[i]; pq[q[i]]=i;}

    LL ans = 0;
    LL s = min(pp[1],pq[1]), t = max(pp[1],pq[1]);
    ans += f(s-1) + f(max(0LL,t-s-1)) + f(n-t);

    LL L = s, R = t;
    for(int x=2;x<=n;x++){
        LL a = pp[x], b = pq[x];
        if(!((a>=L&&a<=R) || (b>=L&&b<=R))){
            LL lo = 0, hi = n+1;
            if(a<L) lo=max(lo,a); else hi=min(hi,a);
            if(b<L) lo=max(lo,b); else hi=min(hi,b);
            ans += (L-lo) * (hi-R);
        }
        L = min({L,a,b}); R = max({R,a,b});
    }

    ans += 1;
    cout<<ans<<'\n';
}