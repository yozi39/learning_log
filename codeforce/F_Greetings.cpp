// https://codeforces.com/problemset/problem/1915/F
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'
#define lowbit(x) (x&-x)

const LL N = 3e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

LL n;
struct node{
    LL a,b;
    bool operator<(const node& other) const {
        return a<other.a;
    }
}a[N];
LL s[N];
map<LL,LL> rnk;

void modify(LL x){
    for(x;x<=n;x+=lowbit(x))s[x]++;
}

LL query(LL x){
    LL sum=0;
    for(x;x;x-=lowbit(x))sum+=s[x];
    return sum;
}

void solve(){
    cin>>n;
    rnk.clear();
    fill(s,s+1+n,0);
    for(int i=1;i<=n;i++)cin>>a[i].a>>a[i].b;

    vector<LL> t;
    for(int i=1;i<=n;i++){
        t.push_back(a[i].b);
    }
    sort(t.begin(),t.end());
    LL id = 0;
    for(auto num:t){
        if(!rnk.count(num))rnk[num] = ++id;
    }

    sort(a+1,a+1+n);

    LL ret = 0;
    for(int i=n;i>=1;i--){
        ret += query(rnk[a[i].b]);
        modify(rnk[a[i].b]);
    }
    
    cout<<ret<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;cin>>t;
    while(t--)solve();
}