// https://codeforces.com/problemset/problem/1847/D
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'
#define lowbit(x) (x&-x)

const LL N = 2e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f;

LL n,m,q;
LL rnk[N],tr[N];
LL tot;

void modify(LL x,LL k){
    for(;x<=tot;x+=lowbit(x))tr[x]+=k;
}

LL query(LL x){
    LL sum=0;
    for(;x;x-=lowbit(x))sum+=tr[x];
    return sum;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin>>n>>m>>q;
    string s;cin>>s;s=" "+s;

    LL one=0;
    set<LL> st;
    for(int i=1;i<=n;i++){
        one+=s[i]=='1';
        st.insert(i);
    }

    for(int i=1;i<=m;i++){
        LL l,r;cin>>l>>r;
        auto it=st.lower_bound(l);
        while(it!=st.end() && *it<=r){
            rnk[*it]=++tot;
            it=st.erase(it);
        }
    }

    for(int i=1;i<=n;i++){
        if(rnk[i] && s[i]=='1')
            modify(rnk[i],1);
    }

    while(q--){
        LL x;cin>>x;
        s[x]=(s[x]=='1'?'0':'1');

        LL k=(s[x]=='1'?1:-1);
        one+=k;
        if(rnk[x])modify(rnk[x],k);

        LL len=min(one,tot);
        cout<<len-query(len)<<qp;
    }
}