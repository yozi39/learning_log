#include<bits/stdc++.h>
using namespace std;
typedef long long LL;

const int N = 1e5+5;

LL n,m,q;
struct  node
{
    LL score,id;
    bool operator<(const node& other) const {
        if(other.score != score)return score>other.score;
        return id<other.id;
    }
}a[N];
LL st[N];

void solve(){
    cin>>n>>m>>q;
    for(int i=1;i<=m;i++){
        a[i].id=i;
        a[i].score=0;
        st[i]=0;
    }

    LL active=0,havescore=m;
    for(int i=1;i<=q;i++){
        int op,id,x;cin>>op;
        if(op==1){
            cin>>x;
            active=x;
            havescore=m;
            continue;
        }

        cin>>id>>x;
        if(x!=active)continue;
        if(st[id]==active)continue;

        st[id]=active;
        if(op==2)a[id].score+=havescore--;
    }

    sort(a+1,a+1+m);
    for(int i=1;i<=m;i++){
        cout<<a[i].id<<' '<<a[i].score<<'\n';
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);

    int t;cin>>t;
    while(t--)solve();
}
