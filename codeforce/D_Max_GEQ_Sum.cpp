// https://codeforces.com/problemset/problem/1691/D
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
LL a[N],pre[N],mx[N][20],mn[N][20];
LL mxr[N],mxl[N];

LL RMQmax(int l,int r){
    int k=log2(r-l+1);
    return max(mx[l][k],mx[r-(1<<k)+1][k]);
}

LL RMQmin(int l,int r){
    int k=log2(r-l+1);
    return min(mn[l][k],mn[r-(1<<k)+1][k]);
}

void solve(){
    cin>>n;
    for(int i=1;i<=n;i++){
        cin>>a[i];
        pre[i]=pre[i-1]+a[i];
    }

    for(int i=0;i<=n;i++)
        mx[i][0]=mn[i][0]=pre[i];

    for(int j=1;(1<<j)<=n+1;j++){
        for(int i=0;i+(1<<j)-1<=n;i++){
            mx[i][j]=max(mx[i][j-1],mx[i+(1<<(j-1))][j-1]);
            mn[i][j]=min(mn[i][j-1],mn[i+(1<<(j-1))][j-1]);
        }
    }

    vector<LL> st;
    for(int i=n;i>=1;i--){
        while(st.size() && a[st.back()]<=a[i])st.pop_back();
        mxr[i]=st.empty()?n+1:st.back();
        st.push_back(i);
    }
    st.clear();
    for(int i=1;i<=n;i++){
        while(st.size() && a[st.back()]<=a[i])st.pop_back();
        mxl[i]=st.empty()?0:st.back();
        st.push_back(i);
    }

    for(int i=1;i<=n;i++){
        LL mx=RMQmax(i,mxr[i]-1);
        LL mn=RMQmin(mxl[i],i-1);
        if(mx-mn-a[i]>0){
            cout<<"NO\n";
            return;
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