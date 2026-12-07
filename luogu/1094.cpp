#include<bits/stdc++.h>
using namespace std;

const int N=1e6+10;

int q[N];

int main(){
    int w,n;
    cin>>w>>n;
    for(int i=1;i<=n;i++){
        cin>>q[i];
    }
    sort(q+1,q+1+n);
    int left=1,right=n;
    int ans=0;
    while(right>=left){//原本ans=1  这里是>不是>=  测试点过了但是我知道right可以等于left所以修改
        int temp;       //通了一次改变代表多一类而正常一次减2所以重合代表肯定没有分类所以这样更稳
        temp=q[left]+q[right];
        if(temp>w){
            right--;
            ans++;
        }
        else{
            right--;
            left++;
            ans++;
        }
    }
    cout<<ans;
}