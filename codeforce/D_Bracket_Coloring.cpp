// https://codeforces.com/problemset/problem/1837/D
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

    if(n%2 || count(s.begin(),s.end(),'(')!=n/2){
        cout<<-1<<qp;
        return;
    }

    vector<LL> st;
    LL bal=0;
    bool rev=1;
    for(int i=1;i<=n;i++){
        bal+=(s[i]=='('?1:-1);
        if(bal>0)rev=0;

        if(s[i]=='(')st.push_back(i);
        else{
            if(!st.empty() && s[st.back()]=='(')st.pop_back();
            else st.push_back(i);
        }
    }

    vector<LL> col(n+1,1);
    if(st.empty() || rev){
        cout<<1<<qp;
    }else{
        cout<<2<<qp;
        for(auto v:st)col[v]=2;
    }

    for(int i=1;i<=n;i++)cout<<col[i]<<' ';
    cout<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;cin>>t;
    while(t--)solve();
}