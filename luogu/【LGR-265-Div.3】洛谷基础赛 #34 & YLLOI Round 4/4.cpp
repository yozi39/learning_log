#include<bits/stdc++.h>
using namespace std;

const int N = 1e6 + 10;
//A
struct LuanQiBaZaoTreeNode{
    int l, r;
}jiBao[N];

char need;
int n, root, k;

vector<int> guaGuaFa;      // 可以交换的父节点
vector<int> nowAns;
vector<int> bestAns;
bool haveAns = false;

void gugu_pre(int u){
    if(u == 0) return;
    nowAns.push_back(u);
    gugu_pre(jiBao[u].l);
    gugu_pre(jiBao[u].r);
}

void gugu_mid(int u){
    if(u == 0) return;
    gugu_mid(jiBao[u].l);
    nowAns.push_back(u);
    gugu_mid(jiBao[u].r);
}

void gugu_back(int u){
    if(u == 0) return;
    gugu_back(jiBao[u].l);
    gugu_back(jiBao[u].r);
    nowAns.push_back(u);
}

void runOneTime(){
    nowAns.clear();

    if(need == 'A'){
        gugu_pre(root);
    }
    else if(need == 'B'){
        gugu_mid(root);
    }
    else{
        gugu_back(root);
    }

    if(!haveAns || nowAns < bestAns){
        bestAns = nowAns;
        haveAns = true;
    }
}

void luanGaoDFS(int pos, int used){
    if(pos == (int)guaGuaFa.size()){
        runOneTime();
        return;
    }
    luanGaoDFS(pos + 1, used);
    if(used < k){
        int u = guaGuaFa[pos];

        swap(jiBao[u].l, jiBao[u].r);

        luanGaoDFS(pos + 1, used + 1);

        swap(jiBao[u].l, jiBao[u].r);
    }
}

int main(){
    cin >> need;
    cin >> n >> root >> k;
    for(int i = 1; i <= n; i++){
        cin >> jiBao[i].l >> jiBao[i].r;
    }
    for(int i = 1; i <= n; i++){
        if(jiBao[i].l != 0 && jiBao[i].r != 0){
            guaGuaFa.push_back(i);
        }
    }
    luanGaoDFS(0, 0);
    for(int i = 0; i < (int)bestAns.size(); i++){
        cout << bestAns[i] << ' ';
    }
}