
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;

#define qp '\n'

const int N = 2e5 + 5;
const int INF = 0x3f3f3f3f;

bool st[N];
vector<int> p;

void init(){
    for(int i=2;i<N;i++){
        if(st[i])continue;
        p.push_back(i);
        for(LL j=1LL*i*i;j<N;j+=i)st[j]=1;
    }
}

LL a,b;
int d[N],pre[N];   // d[j]：从 a 走到 a+j 最少几步；pre[j]：最短路上 a+j 的前一个点（偏移量）

//自己的
void solve(){
    cin>>a>>b;
    if(a == b){cout<<0<<qp;return;}
    if(__gcd(a,b) == 1){cout<<1<<qp<<b-a<<qp;return;}
    for(LL c = a+1;c<b;c++){
        if(__gcd(c,a*b) == 1){
            cout<<2<<qp<<c-a<<' '<<b-c<<qp;
            return;
        }
    }

    int L = b-a;
    for(int i=1;i<=L;i++)d[i] = INF;
    d[0] = 0;
    for(int j = 0;j<=L;j++){
        for(int i=0;i<j;i++){
            if(d[i]+1<d[j] && __gcd(a+i,1ll*j-i) == 1){
                d[j] = d[i] + 1;
                pre[j] = i;
            }
        }
    }

    vector<LL> ret;
    for(int i = L;i;i = pre[i])ret.push_back(i-pre[i]);
    reverse(ret.begin(),ret.end());
    cout<<d[L]<<qp;
    for(auto x:ret)cout<<x<<' ';
    cout<<qp;
}

void solve(){
    cin>>a>>b;
    // 情况1：不用动
    if(a==b){cout<<0<<qp;return;}
    // 情况2：互质，一步到
    if(__gcd(a,b)==1){cout<<1<<qp<<b-a<<qp;return;}
    // 情况3：找中间数 c，和 a、b 都互质
    for(LL c=a+1;c<b;c++){
        if(__gcd(c,a)==1 && __gcd(c,b)==1){
            cout<<2<<qp<<c-a<<' '<<b-c<<qp;
            return;
        }
    }
    // 情况4：区间很短，在 [a,b] 上求最短路（偏移量 0..L 代表 a..b）
    int L = b-a;
    for(int j=0;j<=L;j++)d[j]=INF;
    d[0]=0;
    for(int j=1;j<=L;j++){
        for(int i=0;i<j;i++){
            // gcd(a+i, a+j) = gcd(a+i, j-i)：从 a+i 走到 a+j 要求它们互质
            if(d[i]+1<d[j] && __gcd(a+i,(LL)(j-i))==1){
                d[j]=d[i]+1;
                pre[j]=i;
            }
        }
    }
    // 从终点倒着找回路径，每一段的长度就是一个 x
    vector<LL> xs;
    for(int j=L;j;j=pre[j])xs.push_back(j-pre[j]);
    reverse(xs.begin(),xs.end());
    cout<<d[L]<<qp;
    for(auto x:xs)cout<<x<<' ';
    cout<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    init();
    int t;cin>>t;
    while(t--)solve();
}
