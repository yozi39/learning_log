#include<bits/stdc++.h>
using namespace std;
typedef long long LL;

const int N = 2.5e5+5;

LL n;
LL f[N][20],g[N][20],ns[N],ng[N],rnk[N];

LL RMQ(int l,int r){
    int k = log2(r-l+1);
    return max(f[l][k],f[r-(1<<k)+1][k]);
}
LL RMQmin(int l,int r){
    int k = log2(r-l+1);
    return min(g[l][k],g[r-(1<<k)+1][k]);
}

void solve(){
    cin>>n;
    for (int i = 1; i <= n; i++) {
        cin>>f[i][0];
        g[i][0] = f[i][0];
        rnk[f[i][0]] = i;
    }

    for(int j = 1;(1<<j)<=n;j++){
        for(int i=1;i+(1<<j)-1<=n;i++){
            f[i][j] = max(f[i][j-1],f[i+(1<<(j-1))][j-1]);
            g[i][j] = min(g[i][j-1],g[i+(1<<(j-1))][j-1]);
        }
    }

    vector<LL> st;
    for(int i = n;i>=1;i--){
        while(st.size() && f[st.back()][0]>f[i][0])st.pop_back();
        ns[i] = st.empty()? n+1:st.back();
        st.push_back(i);
    }
    st.clear();
    for(int i = n;i>=1;i--){
        while(st.size() && f[st.back()][0]<f[i][0])st.pop_back();
        ng[i] = st.empty()? n+1:st.back();
        st.push_back(i);
    }

    int pos = 1;LL ret = 0;
    while(pos<n){
        if(f[pos+1][0]>f[pos][0]){
            pos = rnk[RMQ(pos+1,ns[pos]-1)];
        } else {
            pos = rnk[RMQmin(pos+1,ng[pos]-1)];
        }
        ret++;
    }

    cout<<ret<<'\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;cin>>t;
    while (t--) {
        solve();
    }
    return 0;
}