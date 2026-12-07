#include<bits/stdc++.h>
using namespace std;
typedef long long LL;

int main(){
    int n;cin>>n;
    vector<LL> p(n+1);
    vector<int> t(n+1);

    for(int i=2;i<=n;i++){
        LL d;cin>>d;
        p[i]=p[i-1]+d;
    }
    for(int i=1;i<=n;i++)cin>>t[i];

    int ret=0,l=1;
    for(int r=2;r<=n;r++){
        if(t[r]==0){
            for(int i=l+1;i<r;i++){
                LL a=1ll*(p[i]-p[l])*(r-l);
                LL b=1ll*(p[r]-p[l])*(i-l);
                if(a!=b)ret++;
            }
            l=r;
        }
    }

    cout<<ret;
}