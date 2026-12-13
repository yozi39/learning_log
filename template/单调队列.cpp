// ============================================================
//  单调队列模板
//  main 直接是 洛谷 P1886 滑动窗口 /【模板】单调队列 的解，可以交上去验证
// ============================================================
//
// 【它在干嘛】
//   单调队列 = 单调栈 + 队头过期。
//   队尾：和单调栈一样，弹掉被新来的 i “又近又好”压过的
//   队头：弹掉已经滑出窗口的（过期）
//   队列里下标递增、值单调 → 队头就是当前窗口的最值。
//
// 【信号】
//   - 固定长度窗口的最值
//   - 左端点只往右走（双指针）的区间最值：过期条件改成 q.front()<l
//   - dp[i] 从一段“滑动的” dp[j] 里取最值 → 见 dp_opt()
//   - ⚠️ 任意区间最值（左端点乱跳）不能用单调队列 → ST 表（如 CF1696D）
// ============================================================
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
const int N=1e6+10;
int n,k,a[N],mn[N],mx[N];

// ---------- 1. 滑动窗口最值：窗口 [i-k+1, i]，i>=k 时有效 ----------
void window(){
    deque<int> q,p;   // q 维护最小值（值递增），p 维护最大值（值递减），都存下标
    for(int i=1;i<=n;i++){
        // 队尾：比 a[i] 大（或相等）的，以后永远轮不到当最小值 → 弹
        while(q.size() && a[q.back()]>=a[i]) q.pop_back();
        q.push_back(i);
        // 队头：下标 <= i-k 的已经不在窗口里了 → 弹
        while(q.front()<=i-k) q.pop_front();
        if(i>=k) mn[i]=a[q.front()];

        // 最大值：只把 >= 改成 <=
        while(p.size() && a[p.back()]<=a[i]) p.pop_back();
        p.push_back(i);
        while(p.front()<=i-k) p.pop_front();
        if(i>=k) mx[i]=a[p.front()];
    }
}

// ---------- 2. 单调队列优化 DP ----------
// 形如 dp[i] = min(dp[j]) + c[i]，j ∈ [i-k, i-1]，dp[0]=0
// 顺序：过期 → 取答案 → 压入自己
// （j 的范围不含 i 本身，所以必须先取答案、再把 i 放进去）
LL c[N],dp[N];
void dp_opt(){
    deque<int> q;
    dp[0]=0; q.push_back(0);
    for(int i=1;i<=n;i++){
        while(q.front()<i-k) q.pop_front();              // 1. 去掉 j < i-k 的
        dp[i]=dp[q.front()]+c[i];                        // 2. 队头 = 范围内最小的 dp[j]
        while(q.size() && dp[q.back()]>=dp[i]) q.pop_back();
        q.push_back(i);                                  // 3. i 成为后面的候选
    }
}

// ---------- P1886：第一行输出每个窗口最小值，第二行最大值 ----------
int main(){
    scanf("%d%d",&n,&k);
    for(int i=1;i<=n;i++) scanf("%d",&a[i]);
    window();
    for(int i=k;i<=n;i++) printf("%d ",mn[i]);
    puts("");
    for(int i=k;i<=n;i++) printf("%d ",mx[i]);
    puts("");
    return 0;
}
