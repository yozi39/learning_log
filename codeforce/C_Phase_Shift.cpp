// https://codeforces.com/problemset/problem/1735/C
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
char pre[205],nxt[205];

bool ring(char x,char c){
    char y=c;LL len = 1;
    while(nxt[y]){
        y = nxt[y];len++;
        if(y==x)return len<26;
    }
    return false;
}

void solve(){
    string t; cin>>n>>t;
    memset(pre,0,sizeof pre);memset(nxt,0,sizeof nxt);
    string s;

    for(int i=0;i<n;i++){
        char ch = t[i];
        if(!pre[ch]){
            for(char x='a';x<='z';x++){
                if(x==ch || nxt[x])continue;
                if(ring(x,ch))continue;
                pre[ch] = x;
                nxt[x] = ch;
                break;
            }
        }
        s+=pre[ch];
    }
    cout<<s<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;cin>>t;
    while(t--)solve();
}