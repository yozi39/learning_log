#include<bits/stdc++.h>
using namespace std;
typedef long long LL;

const int N = 1e6+5;

LL n,q;
LL a[N];
set<int> st;

void solve(){
    cin>>n>>q;
    st.clear();
    LL sum = 0;
    for(int i=1;i<=n;i++){
        cin>>a[i];
        sum += a[i];
        if(a[i]==1) st.insert(i);
    }

    while(q--){
        int op;cin>>op;
        if(op==1){
            LL s;cin>>s;

            if(s>sum){cout<<"NO\n";continue;}
            if((sum-s)%2==0){cout<<"YES\n";continue;}
            if(st.empty()){cout<<"NO\n";continue;}

            LL p = *st.begin(), r = *st.rbegin();
            LL mx = max(sum-(2*(p-1)+1), sum-(2*(n-r)+1));
            if(s<=mx) cout<<"YES\n";
            else cout<<"NO\n";
        } else {
            LL i,v;cin>>i>>v;
            sum += v-a[i];
            if(a[i]==1) st.erase(i);
            a[i] = v;
            if(a[i]==1) st.insert(i);
        }
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;cin>>t;
    while(t--)solve();
    return 0;
}