#include<bits/stdc++.h>
using namespace std;

const int N=1e6;

struct B2125
{
    int score;
    string name;
}a[N];

bool cmp(B2125 a,B2125 b){
    return a.score>b.score;
}
int main(){
    int n;cin>>n;
    for(int i=1;i<=n;i++)cin>>a[i].score>>a[i].name;
    sort(a+1,a+1+n,cmp);
    cout<<a[1].name;
}