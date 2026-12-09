// https://codeforces.com/problemset/problem/1846/E2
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
set<LL> st;
const LL MX = 1e18;

void init(){
    for(LL k=2;k<=1000000;k++){
        LL sum = 1 + k + k*k;
        LL pw = k*k;
        while(pw <= MX / k){
            pw *= k;
            if(sum > MX - pw) break;
            sum += pw;
            st.insert(sum);
        }
    }
}

void solve(){
    cin>>n;

    if(st.count(n)){
        cout<<"YES\n";
        return;
    }

    LL d = 4*n-3;
    LL s = sqrtl((long double)d);
    while(s>0 && s*s>d) s--;
    while((s+1)*(s+1)<=d) s++;
    if(s*s == d && (s-1)%2 == 0 && (s-1)/2 >= 2){
        cout<<"YES\n";
        return;
    }

    cout<<"NO\n";
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    init();
    int t;cin>>t;
    while(t--)solve();
}