// https://codeforces.com/problemset/problem/1841/C
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 2e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

string s;
char mx[N];
LL val[5]={1,10,100,1000,10000};

void solve(){
    cin>>s;
    s=" "+s;
    LL n=s.size()-1;

    LL cand[10];
    for(int c=0;c<10;c++)cand[c]=0;
    for(int j=1;j<=n;j++){
        int c=s[j]-'A';
        if(!cand[c])cand[c]=j;
        cand[5+c]=j;
    }

    LL ret=-LINF;
    for(int i=0;i<50;i++){
        char ch='A'+i/10;
        LL pos=cand[i%10];
        if(!pos)continue;
        
        string t=s;
        t[pos]=ch;

        mx[n+1]=0;
        for(int j=n;j>=1;j--) mx[j]=max(t[j],mx[j+1]);

        LL sum=0;
        for(int j=1;j<=n;j++){
            if(t[j]>=mx[j])sum+=val[t[j]-'A'];
            else sum-=val[t[j]-'A'];
        }
        ret=max(ret,sum);
    }
    cout<<ret<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;cin>>t;
    while(t--)solve();
}