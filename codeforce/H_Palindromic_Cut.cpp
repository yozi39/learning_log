// https://codeforces.com/problemset/problem/883/H
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 4e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

LL n,cnt[128];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin>>n;
    string s;cin>>s;

    for(char ch:s)cnt[ch]++;

    vector<char> v,mid;
    for(int i=0;i<128;i++){
        if(cnt[i]%2)mid.push_back(i);
        for(int j=0;j<cnt[i]/2;j++)v.push_back(i);
    }

    LL p=v.size(),k;
    for(k=1;k<=n;k++){
        if(n%k==0 && p>=k*(n/k/2))break;
    }

    cout<<k<<qp;
    LL len=n/k;

    if(len%2){
        while(mid.size()<k){
            mid.push_back(v.back());
            mid.push_back(v.back());
            v.pop_back();
        }
    }

    for(int i=1;i<=k;i++){
        string ans(len,' ');
        for(int j=0;j<len/2;j++){
            ans[j]=ans[len-j-1]=v.back();
            v.pop_back();
        }
        if(len%2){
            ans[len/2]=mid.back();
            mid.pop_back();
        }
        cout<<ans<<" ";
    }
    cout<<qp;
}