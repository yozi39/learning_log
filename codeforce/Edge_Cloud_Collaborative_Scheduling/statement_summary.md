# Edge Cloud Collaborative Scheduling — 题目理解总结

> 来源:Problem - A - Codeforces.pdf(文字层被字体级混淆,+16 位移 + 数字替换,已破译)+
> `.cph` 缓存中的完整手写样例 + 图片 OCR。

## 1. 系统模型

- **1 台 edge(本地)计算机 + K 台 cloud(远程)计算机**,编号 0..K-1;共享一条双向链路。
- **请求**:N 个(数量不提前公布),ID 按到达顺序 0,1,2,...。
- 每个请求:1 次 input stage(免费)+ 若干次 output step(每次产 1 个 token,次数=输出长度,隐藏,直到 FIN 才知道)。
- **请求生命周期**(命令/事件):
  ```
  ARR(id, lin)
  ──[E] P PRE c id            ← 分配远程机 c(此后固定)
  ──[链路] XDN UP  c  sz=bytes×layers  PRE 1 id     ← 上行 prefill 激活
  ──[C] P PROC ls le c id     ← 算 numbered parts(可切 chunk)
  ──[链路] XDN DOWN c sz=bytes×layers PRE 1 id      ← 下行结果
  ──[E] P POST c id
  → TDR = 此时刻 − ARR 时刻(请求可产出输出)
  每轮输出迭代:
  ──[E] D PRE -1 1 id
  ──[链路] XDN UP c sz=bytes DEC 1 id               ← 上行当前迭代数据
  ──[C] D PROC c m id...       ← 每成员产 1 token
  ──[链路] XDN DOWN c sz=bytes×m DEC 1 id...
  ──[E] D POST -1 1 id
  ... 重复直到 FIN(id)
  ```

## 2. 输入格式(启动配置)

```
K S lat bw bytes layers
slo1 slo2 tpUB tpBase distBase wtp wc
<表格行数>
<每行: groupSize  t1 t2 t3 t4 t5 t6>
```
- `S` = 调度开销(schedule cost,每任务固定,样例 = 1.0 ms)
- `lat` = 传输延迟(ms),`bw` = 带宽(Gbps)
- `bytes` = 单层激活字节数(样例 125000);上行 PRE 传输量 = bytes×layers,上行 DEC = bytes
- `layers` = 模型层数(编号 0..layers-1,样例 4)
- 表格 6 列 = P PRE / P PROC / P POST / D PRE / D PROC / D POST 的时长
  - input stage 3 列按 1 个请求计;output 3 列按组成员数计
  - 行不保证有序,需按 groupSize 排序;未列出的 size 用相邻两行线性插值,超出最小/最大用端点值
  - **时长不含调度开销 S**;任务占用计算机 = dur + S

## 3. 帧协议(交互)

每帧:
```
<时间戳(ms,实数,小数点后9位)>
<e>
<e 行事件>
```
事件:
- `ARR id lin` — 请求到达,lin = 表格所在行号
- `TDN <server> <P|D> <PRE|PROC|POST> <params> <dur>` — 任务完成,server = E 或 C<c>
- `XDN <UP|DOWN> <c> <size> <PRE|DEC> <m> <id...>` — 传输完成
- `FIN id` — 请求完成
- `END` — 全部结束

响应(每帧一次):
```
<分配数>
<每行一条分配>
```
分配格式:`E P PRE c id` / `C<c> P PROC ls le c id` / `E P POST c id` /
`E D PRE -1 1 id` / `C<c> D PROC c m id...` / `E D POST -1 1 id`

规则要点:
- 同一响应内所有分配同时开始(时间戳 = 帧时刻);每资源每响应最多 1 个任务
- 同一响应内对同一计算机的任务 = 非法(忙);对未到达/已完成请求 = 非法;远程机必须 = 该请求分配的那台
- 传输自动排队(上行/下行各一条 FIFO,可同时激活),不付调度开销
- 时间模型(样例验证):任务完成 = 分配时刻 + dur + S,TDN 在完成时刻上报;
  传输耗时 = lat + sz×8/(bw×10⁶) ms
- **卡死状态**(有未完成请求但无未来事件)= 该测试 0 分

## 4. 评分模型(图片 OCR 确认)

```
score/1000 = wtp × throughput_component + wc × SLO_component
```
- **throughput_component** ∈ [0,1]:输出速率(总 token / makespan 类指标),越高越好;
  分段线性:≤ tp_base → 0,≥ tp_UB → 1,中间线性(样例 tp_base=0.0222, tp_UB=0.0625)
- **SLO_component** ∈ [0,1]:TDR/TPOT 相对目标的"归一化违规距离"越低越好;
  - TDR = 平均(请求 input stage 最后一步完成时刻 − ARR 时刻)
  - TPOT = 所有请求所有相邻输出 token 间隔的均值(无 token 则不贡献间隔)
  - 两个目标都达标(slo1/slo2)→ 组件 = 1;否则按 dist(dist_base)线性衰减到 0
- 样例参数:wtp=0.5, wc=0.5;测试内错误(非法输出/卡死/超时超内存)→ 0 分;
  最终分 = 冻结终测各测试分均值,显示保留 3 位小数

## 5. baseline_v00.cpp 现状(你的个人进度,只读)

- 状态机:每请求 1 状态 + edge/cloud 各自 FIFO 队列,事件驱动,合法调度 ✓
- 策略:**贪心**——edge 有空就做队首任务,每 cloud 有空就做队首;P_PRE 时轮询分配远程机;
  **不分组(组大小 1)、不切 chunk(整段 0..layers)、不用时长表**
- 输出格式与样例完全吻合 ✓

## 6. 改进方向(按收益排序)

1. **输出步分组(batching)**:D_PRE/D_PROC/D_POST 可把多个就绪请求合成一组,
   - 边缘任务(PREP/POST/D_PRE/D_POST 全在 edge 顺序做)是最大瓶颈 → 分组直接省 S 和边缘占用
   - 同一远程机的组:上行 LTR 传输 1 次(每远程机 1 条),组内共享
   - 下行 RTL 按组 1 条,长度 = 组大小 → 链路占用大减
2. **远程机分配策略**:链路按方向 FIFO 且所有远程共享 → 批量 + 同机聚合能显著减排队;
   避开排队深的 cloud(用时长表可估计)。
3. **P PROC 分块**:让其它远程工作插在块之间;最后一块才触发下行。
4. **优先级**:就绪的 D_PRE(续 token)优先于新请求的 P_PRE,压 TPOT。
5. **利用时长表做前瞻**:知道 dur+S,可预测资源空闲时刻,决定"等一拍凑更大组"还是"立刻做"。
