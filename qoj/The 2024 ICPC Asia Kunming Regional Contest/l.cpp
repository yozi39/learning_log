#include<bits/stdc++.h>
using namespace std;

const int N = 2e5+5;

int n,m,maxe;
int me[N],e[N];
int bombpower;

void solve(){
    cin>>n>>m;
    int q = 0;bool one = false;
    for(int i=1;i<=n;i++){
        cin>>me[i];
        if(me[i]>1)q++;
        else one = true;
        me[i]--;
    }
    q += one;

    for(int i=1;i<=m;i++)cin>>e[i];

    sort(me+1,me+1+n);
    sort(e+1,e+1+m);

    int p = 1,bombpower = 0;
    for(int j=1;j<=n;j++){
        while(p<=n && me[p]<=bombpower){
            p++;
            bombpower++;
        }

        int need=max(0,e[j]-bombpower);

        if(q<need){
            cout<<"NO\n";
            return;
        }

        q -= need;

        bombpower++;
    }
    cout<<"yes\n";
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;cin>>t;
    while(t--)solve();
}