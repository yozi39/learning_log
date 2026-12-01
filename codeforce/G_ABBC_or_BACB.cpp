#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
const LL LINF = 0x3f3f3f3f3f3f3f3f;

vector<LL> cnt;

void solve(){
    string s;cin>>s;
    LL c = 0,b=0;
    s = " "+s;
    cnt.clear();
    for(int i=1;i<s.size();i++){
        if(s[i] == 'B'){
            if(c)cnt.push_back(c);
            b++;
            c=0;
            continue;
        }
        c++;
    }
    if(c)cnt.push_back(c);

    sort(cnt.begin(),cnt.end(),greater<LL>());
    LL ret = 0;
    for(int i=0;i<cnt.size();i++){
        if(b--)ret+=cnt[i];
        else break;
    }

    cout<<ret<<'\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;cin>>t;
    while(t--)solve();
    return 0;
}