#include<bits/stdc++.h>
using namespace std;

typedef long long LL;

LL n,m,d;

int main(){
    cin>>n>>m>>d;

    bool ok=false;
    LL ans=0;
    LL c=m-n*(d+1);
    if(c>=0){
        ok=true;
    }
    if(!ok){
        cout<<-1;
        return 0;
    }
    LL yse=min(n,c);
    ans+=yse;
    c-=yse;
    ans+=c/(d+1);

    cout<<ans;
}