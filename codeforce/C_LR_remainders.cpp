// https://codeforces.com/problemset/problem/1932/C
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 2e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

LL n,mod;
int a[N];
string s;
vector<int> ret;
LL sum;

void solve(){
    cin>>n>>mod;
    ret.clear();sum = 1;
    for(int i=1;i<=n;i++)cin>>a[i];
    cin>>s;
    s = " "+s;
    int l = 1,r = n;
    for(int i=1;i<=n;i++){
        char op = s[i];
        if(op == 'L')l++;
        else r--;
    }
    int flag = 0;
    for(int i=n;i>=1;i--){
        char op = s[i];
        if(op == 'L'){
            sum = (sum*a[--l])%mod;
            ret.push_back(sum);
        } else {
            sum = (sum*a[++r])%mod;
            ret.push_back(sum);
        }
    }
    
    for(int i=ret.size()-1;i>=0;i--)cout<<ret[i]<<' ';
    cout<<'\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;cin>>t;
    while(t--)solve();
}