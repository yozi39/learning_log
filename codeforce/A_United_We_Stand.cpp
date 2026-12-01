#include<iostream>
#include<algorithm>
using namespace std;
typedef long long LL;
const int N = 105;

int n;
LL a[N];

void solve(){
    cin>>n;
    for(int i=1;i<=n;i++)cin>>a[i];

    sort(a+1,a+1+n);
    
    for(int i=1;i<n;i++){
        bool flag = false;

        for(int x = 1;x<=i;x++){
            for(int y = i+1;y<=n;y++){
                if(!(a[x]%a[y])){ flag = true;continue; }
            }
        }
        
        if(!flag){
            cout<<i<<' '<<n-i<<'\n';
            for(int x = 1;x<=i;x++)cout<<a[x]<<' ';
            cout<<'\n';
            for(int x = i+1;x<=n;x++)cout<<a[x]<<' ';
            cout<<'\n';
            return;
        }
    }
    cout<<-1<<'\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;cin>>t;
    while(t--)solve();
}