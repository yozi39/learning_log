#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 2e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

int m;
int t,v;
LL cnt[30];
vector<int> mp;

LL qpow(int b){
    LL ret = 1;LL a = 2;
    while(b){
        if(b&1)ret+=a;
        b >>= 1;
        a = a*a;
    }
    return ret;
}

string query(int x){
    LL rem = x;
    for(int i=29;i>=0;i--){
        LL k = min(cnt[i], rem >> i);
        rem -= k << i;
    }

    return rem==0? "YES\n":"NO\n";
}

int main(){
    cin>>m;
    while(m--){
        cin>>t>>v;
        if(t == 1){
            mp.push_back(v);
            cnt[v]++;           
        } else {
            cout<<query(v);
        }
    }
}