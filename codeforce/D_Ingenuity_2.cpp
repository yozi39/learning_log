// https://codeforces.com/problemset/problem/1974/D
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

void solve(){
    cin>>n;
    string s;cin>>s;
    s=" "+s;

    LL c1=0,c2=0;
    int cnt[128]={},k[128]={};
    for(int i=1;i<=n;i++){
        char ch=s[i];
        cnt[ch]++;
        switch(ch){
        case 'N':c1++;break;
        case 'S':c1--;break;
        case 'E':c2++;break;
        case 'W':c2--;break;
        }
    }

    if(c1%2 || c2%2 || (n==2 && c1==0 && c2==0)){
        cout<<"NO"<<qp;
        return;
    }

    for(char ch:string("NSEW"))k[ch]=cnt[ch]/2;

    if(k['N']+k['S']+k['E']+k['W']==0)k['N']=k['S']=1;

    for(int i=1;i<=n;i++){
        char ch=s[i];
        if(k[ch]>0){
            cout<<'R';
            k[ch]--;
        }else cout<<'H';
    }
    cout<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;cin>>t;
    while(t--)solve();
}