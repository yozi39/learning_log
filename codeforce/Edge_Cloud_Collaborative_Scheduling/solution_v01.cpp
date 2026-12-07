#include<bits/stdc++.h>
using namespace std;
typedef long long LL;

// ============ 状态与类型 ============
enum State{ NONE,READY_P_PRE,RUN_P_PRE,WAIT_P_UP,READY_P_PROC,RUN_P_PROC,WAIT_P_DOWN,
            READY_P_POST,RUN_P_POST,READY_D_PRE,RUN_D_PRE,WAIT_D_UP,
            READY_D_PROC,RUN_D_PROC,WAIT_D_DOWN,READY_D_POST,RUN_D_POST,DONE };
enum Kind{ P_PRE,P_PROC,P_POST,D_PRE,D_PROC,D_POST };

struct Request{ int lin=0,c=-1,st=NONE; };

struct Answer{
    int tp,c=-1,ls=0,le=0;
    vector<int> ids;
};

// ============ 全局 ============
int K,layers;
bool edgeBusy;
vector<char> cloudBusy;
vector<int> cloudCnt;                            // 每台云在途(已分配未完成)请求数
vector<Request> a;
deque<int> qPPRE,qPPOST,qDPRE,qDPOST;          // edge 队列(请求 id)
vector<deque<int>> qPPROC,qDPROC;              // 每台云:输入阶段 PROC / 输出阶段 PROC
vector<pair<int,array<double,6>>> tab;          // 时长表: groupsize, t[6]

void ensure(int id){
    if(id>=(int)a.size())a.resize(id+1);
}

// 时长查询:按 groupsize 线性插值,超出范围取端点
double durOf(int step,int m){
    if(tab.empty())return 0;
    int n=(int)tab.size();
    if(m<=tab[0].first)return tab[0].second[step];
    if(m>=tab[n-1].first)return tab[n-1].second[step];
    for(int i=0;i+1<n;i++){
        if(m>=tab[i].first&&m<=tab[i+1].first){
            double x1=tab[i].first,x2=tab[i+1].first;
            double y1=tab[i].second[step],y2=tab[i+1].second[step];
            return y1+(y2-y1)*(m-x1)/(x2-x1);
        }
    }
    return tab[n-1].second[step];
}

// 选择负载最小的云(在途请求数 + 是否忙碌)
int pickCloud(){
    int best=0,bestCnt=INT_MAX;
    for(int c=0;c<K;c++){
        int cnt=cloudCnt[c]+(cloudBusy[c]?1:0);
        if(cnt<bestCnt){bestCnt=cnt;best=c;}
    }
    return best;
}

// ============ 每帧调度 ============
vector<Answer> schedule(){
    vector<Answer> ans;

    // ---- 边缘(每帧最多一个任务)----
    if(!edgeBusy){
        // 优先级: D_PRE > P_POST > D_POST > P_PRE
        // 1) D_PRE 组(跨云合法,合并所有就绪)
        vector<int> g1;
        while(!qDPRE.empty()){
            int id=qDPRE.front();
            if(a[id].st!=READY_D_PRE){qDPRE.pop_front();continue;}
            g1.push_back(id);qDPRE.pop_front();
        }
        if(!g1.empty()){
            for(int id:g1)a[id].st=RUN_D_PRE;
            ans.push_back({D_PRE,-1,0,0,g1});
            edgeBusy=true;
        }else{
            // 2) P_POST(单请求,完成输入阶段 → 开始产出)
            while(!qPPOST.empty()){
                int id=qPPOST.front();
                if(a[id].st!=READY_P_POST){qPPOST.pop_front();continue;}
                qPPOST.pop_front();
                a[id].st=RUN_P_POST;
                ans.push_back({P_POST,a[id].c,0,0,{id}});
                edgeBusy=true;
                break;
            }
            if(!edgeBusy){
                // 3) D_POST 组
                vector<int> g3;
                while(!qDPOST.empty()){
                    int id=qDPOST.front();
                    if(a[id].st!=READY_D_POST){qDPOST.pop_front();continue;}
                    g3.push_back(id);qDPOST.pop_front();
                }
                if(!g3.empty()){
                    for(int id:g3)a[id].st=RUN_D_POST;
                    ans.push_back({D_POST,-1,0,0,g3});
                    edgeBusy=true;
                }else{
                    // 4) P_PRE(单请求,此处分配远程机)
                    while(!qPPRE.empty()){
                        int id=qPPRE.front();
                        if(a[id].st!=READY_P_PRE){qPPRE.pop_front();continue;}
                        qPPRE.pop_front();
                        int c=pickCloud();
                        a[id].c=c;
                        cloudCnt[c]++;
                        a[id].st=RUN_P_PRE;
                        ans.push_back({P_PRE,c,0,0,{id}});
                        edgeBusy=true;
                        break;
                    }
                }
            }
        }
    }

    // ---- 每台云(每帧每台最多一个任务)----
    for(int c=0;c<K;c++){
        if(cloudBusy[c])continue;
        // 1) D_PROC 组(必须同一台云)
        vector<int> g2;
        while(!qDPROC[c].empty()){
            int id=qDPROC[c].front();
            if(a[id].st!=READY_D_PROC||a[id].c!=c){qDPROC[c].pop_front();continue;}
            g2.push_back(id);qDPROC[c].pop_front();
        }
        if(!g2.empty()){
            for(int id:g2)a[id].st=RUN_D_PROC;
            ans.push_back({D_PROC,c,0,0,g2});
            cloudBusy[c]=true;
            continue;
        }
        // 2) P_PROC(单请求,整段 0..layers)
        while(!qPPROC[c].empty()){
            int id=qPPROC[c].front();
            if(a[id].st!=READY_P_PROC||a[id].c!=c){qPPROC[c].pop_front();continue;}
            qPPROC[c].pop_front();
            a[id].st=RUN_P_PROC;
            ans.push_back({P_PROC,c,0,layers,{id}});
            cloudBusy[c]=true;
            break;
        }
    }
    return ans;
}

void printAns(const vector<Answer>& ans){
    cout<<ans.size()<<'\n';
    for(auto &x:ans){
        if(x.tp==P_PRE){
            cout<<"E P PRE "<<x.c<<' '<<x.ids[0]<<'\n';
        }else if(x.tp==P_PROC){
            cout<<'C'<<x.c<<" P PROC "<<x.ls<<' '<<x.le<<' '<<x.c<<' '<<x.ids[0]<<'\n';
        }else if(x.tp==P_POST){
            cout<<"E P POST "<<x.c<<' '<<x.ids[0]<<'\n';
        }else if(x.tp==D_PRE){
            cout<<"E D PRE -1 "<<x.ids.size();
            for(int id:x.ids)cout<<' '<<id;
            cout<<'\n';
        }else if(x.tp==D_PROC){
            cout<<'C'<<x.c<<" D PROC "<<x.c<<' '<<x.ids.size();
            for(int id:x.ids)cout<<' '<<id;
            cout<<'\n';
        }else{
            cout<<"E D POST -1 "<<x.ids.size();
            for(int id:x.ids)cout<<' '<<id;
            cout<<'\n';
        }
    }
    cout.flush();
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    double S,lat,bw,slo1,slo2,tpUB,tpBase,distBase,wtp,wc;
    int bytes;
    if(!(cin>>K>>S>>lat>>bw>>bytes>>layers))return 0;
    cin>>slo1>>slo2>>tpUB>>tpBase>>distBase>>wtp>>wc;
    int N;cin>>N;
    tab.resize(N);
    for(int i=0;i<N;i++){
        cin>>tab[i].first;
        for(int j=0;j<6;j++)cin>>tab[i].second[j];
    }
    sort(tab.begin(),tab.end());

    cloudBusy.assign(K,false);
    cloudCnt.assign(K,0);
    qPPROC.resize(K);
    qDPROC.resize(K);

    string head;
    while(cin>>head){
        if(head=="END")break;
        int e;cin>>e;
        for(int z=0;z<e;z++){
            string ev;cin>>ev;
            if(ev=="ARR"){
                int id,lin;cin>>id>>lin;
                ensure(id);
                a[id].lin=lin;
                a[id].st=READY_P_PRE;
                qPPRE.push_back(id);
            }else if(ev=="FIN"){
                int id;cin>>id;
                ensure(id);
                if(a[id].c>=0&&a[id].c<K)cloudCnt[a[id].c]--;
                a[id].st=DONE;
            }else if(ev=="XDN"){
                string dir,kind;int c,m;LL sz;
                cin>>dir>>c>>sz>>kind>>m;
                vector<int> ids(m);
                for(int &id:ids)cin>>id;
                for(int id:ids){
                    ensure(id);
                    if(a[id].st==DONE)continue;
                    if(a[id].c<0)continue;              // 防御:未分配云
                    if(kind=="PRE"&&dir=="UP"){
                        a[id].st=READY_P_PROC;
                        qPPROC[a[id].c].push_back(id);
                    }else if(kind=="PRE"){
                        a[id].st=READY_P_POST;
                        qPPOST.push_back(id);
                    }else if(dir=="UP"){
                        a[id].st=READY_D_PROC;
                        qDPROC[a[id].c].push_back(id);
                    }else{
                        a[id].st=READY_D_POST;
                        qDPOST.push_back(id);
                    }
                }
            }else if(ev=="TDN"){
                string server,phase,step;double dur;
                cin>>server>>phase>>step;
                if(phase=="P"){
                    if(step=="PROC"){
                        int ls,le,c,id;
                        cin>>ls>>le>>c>>id>>dur;
                        ensure(id);
                        if(a[id].st!=DONE){
                            if(le>=layers)a[id].st=WAIT_P_DOWN;
                            else{
                                a[id].st=READY_P_PROC;
                                qPPROC[c].push_back(id);
                            }
                        }
                    }else{
                        int c,id;cin>>c>>id>>dur;
                        ensure(id);
                        if(a[id].st!=DONE){
                            if(step=="PRE")a[id].st=WAIT_P_UP;
                            else{
                                a[id].st=READY_D_PRE;
                                qDPRE.push_back(id);
                            }
                        }
                    }
                }else{
                    int c,m;
                    cin>>c>>m;
                    vector<int> ids(m);
                    for(int &id:ids)cin>>id;
                    cin>>dur;
                    for(int id:ids){
                        ensure(id);
                        if(a[id].st==DONE)continue;
                        if(step=="PRE")a[id].st=WAIT_D_UP;
                        else if(step=="PROC")a[id].st=WAIT_D_DOWN;
                        else{
                            a[id].st=READY_D_PRE;
                            qDPRE.push_back(id);
                        }
                    }
                }
                if(server=="E")edgeBusy=false;
                else{
                    int cc=stoi(server.substr(1));
                    if(0<=cc&&cc<K)cloudBusy[cc]=false;
                }
            }
        }
        vector<Answer> ans=schedule();
        printAns(ans);
    }
    return 0;
}
