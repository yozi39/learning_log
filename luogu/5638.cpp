#include<bits/stdc++.h>
using namespace std;
int main(){
    int n,k;
    cin>>n>>k;
    long long ans=0;
    long long time[n+1]={0};
    long long max=-1,tmp_time=0;
    for(long long i=1;i<n;i++){
        cin>>time[i];
        ans+=time[i];
    }
    for(long long i=1;i<=k;i++){
        tmp_time += time[i];
    }
    max=tmp_time;
    for(long long i=k+1;i<n;i++){
        tmp_time =tmp_time+time[i]-time[i-k];
        if(max<tmp_time)max=tmp_time;
    }
    ans -= max;
    cout<<ans;
}