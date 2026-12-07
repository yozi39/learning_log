#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 2e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

int n;
LL t;
int ret[N];

void solve(){
    cin>>n;
    int b = __lg(n);
    t = 0;
    for(int i=1;i<=n;i++){
        t ^= 2*i;
        ret[i] = 1;// ← 1. 先全部翻倍 = 全是1（顺便清空了上一组）
    }

    for(int i=b+1;i>=1;i--){// ← 2. 到1为止
        if(!(t&(1<<i))){
            ret[1<<(i-1)] = 0;// ← 1. 还原成不翻倍 = 0
            t ^= (1<<i) ^ (1<<(i-1));
        }
    }

    for(int i=1;i<=n;i++)cout<<ret[i]<<' ';
    cout<<qp;
}

int main(){
    int t;cin>>t;
    while(t--)solve();
}