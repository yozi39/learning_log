# -*- coding: utf-8 -*-
"""Minimal interactor for Edge Cloud Collaborative Scheduling.
Validates solver legality under the confirmed timing model:
  task    : completes at assign_time + dur + S, TDN at completion
  transfer: queued at triggering-task completion; FIFO per direction;
            duration = lat + sz*8/(bw*1e6) ms; XDN at completion
Run: python interactor.py <solver.exe>
"""
import subprocess, sys, heapq

# ---------------- config ----------------
import sys as _sys
K = int(_sys.argv[2]) if len(_sys.argv) > 2 else 2
NREQ = int(_sys.argv[3]) if len(_sys.argv) > 3 else 3
TOKS = int(_sys.argv[4]) if len(_sys.argv) > 4 else 2
SPACE = float(_sys.argv[5]) if len(_sys.argv) > 5 else 2.0
S = 1.0
lat = 2.0
bw = 1.0          # Gbps
bytes_ = 125000
layers = 4
slo1, slo2 = 100.0, 50.0
tpUB, tpBase, distBase, wtp, wc = 0.1, 0.05, 1.0, 0.5, 0.5
TABLE = [  # groupsize, [PREP, PROC, POST, D_PRE, D_PROC, D_POST]
    (1, [3.0, 10.0, 2.0, 1.0, 4.0, 1.0]),
    (2, [4.0, 12.0, 3.0, 1.5, 6.0, 1.5]),
    (4, [6.0, 15.0, 4.0, 2.0, 9.0, 2.0]),
]
TABLE.sort()
# requests: (arrive_time, lin, output_tokens)
REQS = [(i * SPACE, 4, TOKS) for i in range(NREQ)]
ARR = {id_: (t, lin, tok) for id_, (t, lin, tok) in enumerate(REQS)}

def dur(step, m):
    if m <= TABLE[0][0]:
        return TABLE[0][1][step]
    if m >= TABLE[-1][0]:
        return TABLE[-1][1][step]
    for i in range(len(TABLE) - 1):
        x1, y1 = TABLE[i][0], TABLE[i][1][step]
        x2, y2 = TABLE[i + 1][0], TABLE[i + 1][1][step]
        if x1 <= m <= x2:
            return y1 + (y2 - y1) * (m - x1) / (x2 - x1)
    return TABLE[-1][1][step]

def transfer_time(sz):
    return lat + sz * 8.0 / (bw * 1e6)

# ---------------- per-request state ----------------
# st: 0=pre(P_PRE ready) 1=P_UP 2=P_PROC ready 3=P_DOWN 4=P_POST ready
#     5=D_PRE ready 6=D_UP 7=D_PROC ready 8=D_DOWN 9=D_POST ready 10=done
st = {id_: 0 for id_ in ARR}
cld = {id_: -1 for id_ in ARR}
tok = {id_: ARR[id_][2] for id_ in ARR}
arr_t = {id_: ARR[id_][0] for id_ in ARR}
token_times = []     # (completion_time, req_id) 每个 token 完成时刻

edge_busy = False
cloud_busy = [False] * K
link_free = {"UP": 0.0, "DOWN": 0.0}   # time when each direction becomes free

heap = []       # (time, seq, kind, payload)
seq = 0
finished = set()
p_post_done = {}   # id -> P_POST completion time (for TDR)

def push_task(t, kind, payload):
    global seq
    seq += 1
    heapq.heappush(heap, (t, seq, kind, payload))

def push_xdn(t, payload):
    global seq
    seq += 1
    heapq.heappush(heap, (t, seq, "XDN", payload))

def queue_transfer(t_trigger, direction, sz, kind_, c, ids):
    """Transfer starts when link free; queued at t_trigger."""
    start = max(t_trigger, link_free[direction])
    link_free[direction] = start + transfer_time(sz)
    push_xdn(link_free[direction], (direction, c, sz, kind_, ids))

# ---------------- validation ----------------
errors = []
def fail(msg, resp):
    errors.append(msg)
    print("ILLEGAL:", msg)
    print("RESPONSE:", resp)

def handle_command(line, t, resp):
    global edge_busy
    p = line.split()
    kind = p[0] + " " + p[1] + " " + p[2]
    if kind == "E P PRE":
        # E P PRE c id
        c, id_ = int(p[3]), int(p[4])
        if c < 0 or c >= K: return fail(f"P_PRE cloud {c} out of range", resp)
        if edge_busy: return fail("P_PRE while edge busy", resp)
        if id_ not in ARR or st[id_] != 0: return fail(f"P_PRE req {id_} state {st.get(id_)}", resp)
        edge_busy = True
        cld[id_] = c
        st[id_] = 1
        d = dur(0, 1)
        push_task(t + d + S, "TDN", (f"E P PRE {c} {id_}", d))
        queue_transfer(t + d + S, "UP", bytes_ * layers, "PRE", c, [id_])
    elif p[1] == "P" and p[2] == "PROC" and p[0].startswith("C"):
        # C<c> P PROC ls le c id
        cc = int(p[0][1:])
        ls, le, c, id_ = int(p[3]), int(p[4]), int(p[5]), int(p[6])
        if c != cc or c < 0 or c >= K: return fail("P_PROC cloud range", resp)
        if cloud_busy[c]: return fail("P_PROC while cloud busy", resp)
        if id_ not in ARR or st[id_] != 2: return fail(f"P_PROC req {id_} state {st.get(id_)}", resp)
        if cld[id_] != c: return fail("P_PROC wrong cloud", resp)
        if not (0 <= ls < le <= layers): return fail("P_PROC bad range", resp)
        cloud_busy[c] = True
        st[id_] = 3
        d = dur(1, 1) * (le - ls) / layers
        push_task(t + d + S, "TDN", (f"C{c} P PROC {ls} {le} {c} {id_}", d))
        queue_transfer(t + d + S, "DOWN", bytes_ * layers, "PRE", c, [id_])
    elif kind == "E P POST":
        c, id_ = int(p[3]), int(p[4])
        if edge_busy: return fail("P_POST while edge busy", resp)
        if id_ not in ARR or st[id_] != 4: return fail(f"P_POST req {id_} state {st.get(id_)}", resp)
        if cld[id_] != c: return fail("P_POST wrong cloud", resp)
        edge_busy = True
        st[id_] = 5
        d = dur(2, 1)
        p_post_done[id_] = t + d + S
        push_task(t + d + S, "TDN", (f"E P POST {c} {id_}", d))
    elif kind == "E D PRE":
        m = int(p[4])
        ids = [int(x) for x in p[5:5 + m]]
        if len(ids) != m: return fail("D_PRE bad m", resp)
        if edge_busy: return fail("D_PRE while edge busy", resp)
        if len(set(ids)) != m: return fail("D_PRE duplicate ids", resp)
        for id_ in ids:
            if id_ not in ARR or st[id_] != 5: return fail(f"D_PRE req {id_} state {st.get(id_)}", resp)
        edge_busy = True
        for id_ in ids: st[id_] = 6
        d = dur(3, m)
        push_task(t + d + S, "TDN", (f"E D PRE -1 {m} " + " ".join(map(str, ids)), d))
        # LTR per distinct remote, size = bytes * (members on that remote)
        from collections import defaultdict
        byc = defaultdict(list)
        for id_ in ids: byc[cld[id_]].append(id_)
        for c in sorted(byc):
            queue_transfer(t + d + S, "UP", bytes_ * len(byc[c]), "DEC", c, byc[c])
    elif p[1] == "D" and p[2] == "PROC" and p[0].startswith("C"):
        c = int(p[0][1:])
        m = int(p[4])
        ids = [int(x) for x in p[5:5 + m]]
        if c < 0 or c >= K: return fail("D_PROC cloud range", resp)
        if cloud_busy[c]: return fail("D_PROC while cloud busy", resp)
        if len(ids) != m or len(set(ids)) != m: return fail("D_PROC bad ids", resp)
        for id_ in ids:
            if id_ not in ARR or st[id_] != 7: return fail(f"D_PROC req {id_} state {st.get(id_)}", resp)
            if cld[id_] != c: return fail("D_PROC wrong cloud", resp)
        cloud_busy[c] = True
        for id_ in ids: st[id_] = 8
        d = dur(4, m)
        push_task(t + d + S, "TDN", (f"C{c} D PROC {c} {m} " + " ".join(map(str, ids)), d))
        queue_transfer(t + d + S, "DOWN", bytes_ * m, "DEC", c, ids)
    elif kind == "E D POST":
        m = int(p[4])
        ids = [int(x) for x in p[5:5 + m]]
        if edge_busy: return fail("D_POST while edge busy", resp)
        if len(ids) != m or len(set(ids)) != m: return fail("D_POST bad ids", resp)
        for id_ in ids:
            if id_ not in ARR or st[id_] != 9: return fail(f"D_POST req {id_} state {st.get(id_)}", resp)
        edge_busy = True
        d = dur(5, m)
        for id_ in ids:
            token_times.append((t + d + S, id_))
            st[id_] = 10 if tok[id_] == 1 else 5
            tok[id_] -= 1
            if st[id_] == 10:
                finished.add(id_)
                push_task(t + d + S, "FIN", (id_,))
        push_task(t + d + S, "TDN", (f"E D POST -1 {m} " + " ".join(map(str, ids)), d))
    else:
        return fail("unknown command " + line, resp)

# ---------------- main loop ----------------
def fmt(x):
    return f"{x:.9f}"

def run():
    global edge_busy
    proc = subprocess.Popen([sys.argv[1]], stdin=subprocess.PIPE, stdout=subprocess.PIPE,
                            text=True, bufsize=1)
    out = proc.stdout
    open("interactor_log.txt", "w").close()
    # config
    cfg = [
        f"{K} {S:.9f} {lat:.9f} {bw:.9f} {bytes_} {layers}",
        f"{slo1:.9f} {slo2:.9f} {tpUB:.9f} {tpBase:.9f} {distBase:.9f} {wtp:.9f} {wc:.9f}",
        str(len(TABLE)),
    ]
    for gs, t in TABLE:
        cfg.append(f"{gs} " + " ".join(f"{x:.9f}" for x in t))
    proc.stdin.write("\n".join(cfg) + "\n")
    proc.stdin.flush()

    next_arr = sorted(ARR.items(), key=lambda kv: kv[1][0])
    ai = 0
    log = []
    while True:
        # collect events at the earliest time
        events = []          # (time, seq, line)
        t_arr = next_arr[ai][1][0] if ai < len(next_arr) else None
        if heap:
            t0 = heap[0][0]
        else:
            t0 = None
        cand = [x for x in (t_arr, t0) if x is not None]
        if not cand:
            # nothing pending
            if len(finished) == len(ARR):
                proc.stdin.write("END\n")
                proc.stdin.flush()
                break
            print("STUCK: unfinished requests, no events")
            proc.stdin.write("END\n")
            proc.stdin.flush()
            break
        T = min(cand)
        # arrivals at T
        while ai < len(next_arr) and next_arr[ai][1][0] <= T + 1e-12:
            id_, (t, lin, toks) = next_arr[ai]
            events.append((t, 0, f"ARR {id_} {lin}"))
            ai += 1
        # completions at T
        while heap and heap[0][0] <= T + 1e-12:
            t, s, kind, payload = heapq.heappop(heap)
            if kind == "TDN":
                line, d = payload
                events.append((t, s, f"TDN {line} {d:.9f}"))
                if line.startswith("E "):
                    edge_busy = False
                else:
                    cc = int(line[1:line.index(" ")])
                    cloud_busy[cc] = False
            elif kind == "XDN":
                direction, c, sz, k_, ids = payload
                events.append((t, s, f"XDN {direction} {c} {int(sz)} {k_} {len(ids)} " + " ".join(map(str, ids))))
                for id_ in ids:
                    if direction == "UP" and k_ == "PRE":
                        st[id_] = 2
                    elif direction == "DOWN" and k_ == "PRE":
                        st[id_] = 4
                    elif direction == "UP":
                        st[id_] = 7
                    else:
                        st[id_] = 9
            elif kind == "FIN":
                id_ = payload[0]
                events.append((t, s, f"FIN {id_}"))
        events.sort(key=lambda e: (e[0], e[1]))
        # emit frame
        frame_lines = [f"{T:.9f}", str(len(events))]
        for _, _, line in events:
            frame_lines.append(line)
        proc.stdin.write("\n".join(frame_lines) + "\n")
        proc.stdin.flush()
        # read response
        try:
            cnt = int(out.readline())
        except Exception:
            print("SOLVER EXITED EARLY; unfinished:", len(ARR) - len(finished))
            return False
        resp = [out.readline().strip() for _ in range(cnt)]
        log.append((T, events, resp))
        # debug dump every frame to interactor_log.txt
        with open("interactor_log.txt", "a", encoding="utf-8") as lf:
            lf.write(f"== t={T:.3f} frame={len(events)} events\n")
            for _, _, line in events:
                lf.write("   " + line + "\n")
            lf.write(f"   -> response: {resp}\n")
        edge_used = False
        cloud_used = [False] * K
        for line in resp:
            with open("interactor_log.txt", "a", encoding="utf-8") as lf:
                lf.write(f"   [state] edge_busy={edge_busy} cloud_busy={cloud_busy} st={st}\n")
            p = line.split()
            if p[0] == "E":
                if edge_used:
                    fail("two edge tasks in one response", resp)
                edge_used = True
            else:
                cc = int(p[0][1:])
                if cc < 0 or cc >= K or cloud_used[cc]:
                    fail("two tasks on one cloud in a response", resp)
                cloud_used[cc] = True
            handle_command(line, T, resp)
    proc.stdin.close()
    proc.wait()
    if errors:
        print(f"{len(errors)} ERRORS")
        return False
    # ---- score metrics ----
    tdr = [p_post_done[id_] - arr_t[id_] for id_ in ARR if id_ in p_post_done]
    mean_tdr = sum(tdr) / len(tdr) if tdr else 0.0
    comps = sorted(t for t, _ in token_times)
    gaps = [comps[i + 1] - comps[i] for i in range(len(comps) - 1)]
    tpot = sum(gaps) / len(gaps) if gaps else 0.0
    total_tok = len(comps)
    makespan = max(comps) - min(arr_t.values()) if comps else 0.0
    rate = total_tok / makespan if makespan > 0 else 0.0
    # components per figure: throughput clamp((rate-tpBase)/(tpUB-tpBase),0,1)
    tp_comp = max(0.0, min(1.0, (rate - tpBase) / (tpUB - tpBase))) if tpUB > tpBase else 0.0
    dist = max(0.0, (mean_tdr - slo1) / slo1) + max(0.0, (tpot - slo2) / slo2)
    slo_comp = max(0.0, min(1.0, 1.0 - dist / distBase)) if distBase > 0 else (1.0 if dist <= 0 else 0.0)
    score = 1000.0 * (wtp * tp_comp + wc * slo_comp)
    print("OK  all requests finished:", len(finished), "/", len(ARR))
    print(f"TDR mean={mean_tdr:.2f}  TPOT={tpot:.2f}  rate={rate:.4f} tok/ms  tokens={total_tok}  makespan={makespan:.2f}")
    print(f"comp: throughput={tp_comp:.3f}  slo={slo_comp:.3f}  -> score={score:.1f}/1000")
    return True

if __name__ == "__main__":
    ok = run()
    sys.exit(0 if ok else 1)
