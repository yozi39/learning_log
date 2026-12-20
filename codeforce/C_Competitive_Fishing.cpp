// https://codeforces.com/problemset/problem/2042/C
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 2e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

LL n,k;
LL len,mxlim;
LL cnt[N];


void solve(){
    cin>>n>>k;
    string s;
    vector<LL>contribute;
    cin>>s;len = s.size();s = " "+s;

    cnt[len+1] = 0;
    for(int i=len;i>=1;i--)cnt[i] = cnt[i+1] + (s[i]=='1');

    for(int i=len;i>=2;i--){
        LL c = 2*cnt[i]-(n-i+1);
        if(c>0) contribute.push_back(c);
    }

    sort(contribute.begin(),contribute.end(),greater<LL>());

    LL sum = 0;
    int i;
    for(i=0;i<(int)contribute.size();i++){
        sum += contribute[i];
        if(sum>=k)break;
    }

    if(sum < k){
        cout<<"-1\n";
    } else {
        cout<<i+2<<qp;
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;cin>>t;
    while(t--)solve();
}