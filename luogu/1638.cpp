#include<bits/stdc++.h>
using namespace std;

const int N=1e6;
int a[N];

int main(){
    int n,m,cnt=0;
    cin>>n>>m;
    unordered_map<int,int> hex;
    int left=1,right=1;
    int ansl=0,ansr=1e6;
    for(int i=1;i<=n;i++)
        cin>>a[i];
    while(right <= n){
        hex[a[right]]++;
        if(hex[a[right]] == 1) cnt++;
        right++;

        while(cnt == m){
            if(ansl == 0 || ansr - ansl > (right - 1) - left){
                ansl = left;
                ansr = right - 1;
            }

            hex[a[left]]--;
            if(hex[a[left]] == 0) cnt--;
            left++;
        }
    }
    cout<<ansl<<' '<<ansr;
}