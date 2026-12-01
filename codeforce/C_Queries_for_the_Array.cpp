// https://codeforces.com/problemset/problem/1861/c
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

void solve(){
    cin>>s;
    s = " "+s;
    LL cnt = 0, sl = 0, ul = 0;

    for(int i=1;i<s.size();i++){
        char ch = s[i];
        if(ch == '+'){
            cnt++;
        } else if (ch == '-'){
            cnt--;
            if(sl > cnt) sl = cnt;
            if(ul > cnt) ul = 0;
        } else if (ch == '1'){
            if(ul != 0){ cout<<"NO\n";return; }
            sl = cnt;
        } else {
            if(cnt < 2 || sl == cnt){ cout<<"NO\n";return; }
            if(ul == 0) ul = cnt;
        }
    }

    cout<<"YES\n";
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;cin>>t;
    while(t--)solve();
}
