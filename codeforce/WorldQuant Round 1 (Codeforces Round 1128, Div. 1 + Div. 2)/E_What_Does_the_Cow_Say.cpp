#include<bits/stdc++.h>
using namespace std;
#define qp '\n'

void solve(){
    int n,k;
    string s;
    cin>>n>>k>>s;

    vector<int> st;
    int cnt=0,ans=0;

    for(auto c:s){
        if(c=='('){
            st.push_back(cnt);
            int dep=st.size();

            int p=lower_bound(st.begin(),st.end(),cnt-k)-st.begin();
            ans=max(ans,dep-p);

            if(cnt<=k)
                ans=max(ans,min(n/2,k+dep));
        }
        else{
            cnt++;
            st.pop_back();
        }
    }

    cout<<ans<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;cin>>T;
    while(T--)solve();
}