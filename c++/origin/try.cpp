#include"exgcd.cpp"

LL n;
LL m[10],r[10];
vector<LL> edge[10];

LL exgcd(){

}

LL excrt(){
    LL M=1,ret=0;
    for(int i=2;i<=n;i++){
        LL b=m[i],a=(M%b+b)%b,c=((r[i]-ret)%b+b)%b;

        LL x,y;
        LL d=exgcd();
        if(c%d != 0){
            return -1;
        }

        LL k1=b/d;
        ret=ret+M*x;
        M=M*k1;
        ret=(ret%M+M)%M;
    }
    return ret;
}

int main(){
}