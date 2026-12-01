// https://codeforces.com/problemset/problem/1154/D
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 2e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

LL n,b,a;
LL s[N],pre[N];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin>>n>>b>>a;
    LL ua = a,ub = b;
    for(int i=1;i<=n;i++){
        cin>>s[i];
    }

    for(int i=1;i<=n;i++){
        if(s[i] == 0){
            if(a){
                a--;
            } else {
                b--;
            }
        } else {
            if(a == ua){
                a--;
            } else if(b){
                b--;
                a = min(a+1,ua);
            } else {
                a--;
            }
        }
        if(!(a||b)){cout<<i<<endl;return 0;}
    }
    cout<<n<<qp;
}