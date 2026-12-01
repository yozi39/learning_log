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
LL a[N];

LL need(LL x){
    LL p = 1;
    while(p<x)p*=2;
    return p-x;
}

void solve(){
    cin>>n;
    for(int i=1;i<=n;i++){
        cin>>a[i];
    }

    sort(a+1,a+1+n);

    vector<int> pos;
    pos.push_back(0); // 第一组可以没人
    for(int i=1;i<=n;i++){
        if(i==n || a[i]!=a[i+1]){
            pos.push_back(i);
        }
    }

    LL ret = LINF;
    for(auto l:pos){ // 枚举第一组原有人数
        for(int P=1;P<2*n;P*=2){ // 枚举中间组补完后的目标人数
            int id = upper_bound(pos.begin(),pos.end(),l+P)-pos.begin()-1;
            int r = pos[id];

            int cnt1 = l;
            int cnt2 = r-l;
            int cnt3 = n-r;

            // 计算这次三组总共需要邀请多少人
            LL sum = need(cnt1); // 第一组补到最近的2的幂
            sum += P-cnt2;      // 第二组：这一轮规定补到P人
            sum += need(cnt3);  // 第三组补到最近的2的幂
            ret = min(ret,sum); // 保存目前最少的总邀请人数
        }
    }
    cout<<ret<<qp;
}

int main(){
    int t;cin>>t;
    while(t--)solve();
}