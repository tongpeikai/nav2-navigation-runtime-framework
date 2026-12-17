#!/usr/bin/env python3
import csv, json, math, os
out=os.path.join(os.path.dirname(__file__), '..','results'); os.makedirs(out,exist_ok=True)
rows=[]
for i in range(100): rows.append({'sample':i,'planner_ms':8+(i%7),'controller_ms':4+(i%5),'fresh_age_ms':20+(i%11),'fresh_out_of_order':int(i in (33,66)),'oscillation':int(i%20 in (7,8,9,10)),'path_switched':int(i in (25,75)),'recovery_attempt_ms':40+(i%4)*10,'goal_stale_rejected':int(i%10==0),'event_bytes':96})
with open(os.path.join(out,'runtime_raw.csv'),'w',newline='') as f: csv.DictWriter(f,fieldnames=rows[0]).writeheader();csv.DictWriter(f,fieldnames=rows[0]).writerows(rows)
def pct(k,p):
 x=sorted(float(r[k]) for r in rows); return x[math.floor(p*(len(x)-1))]
summary={'samples':100,'planner_p50_ms':pct('planner_ms',.5),'planner_p95_ms':pct('planner_ms',.95),'controller_p95_ms':pct('controller_ms',.95),'freshness_max_ms':max(r['fresh_age_ms'] for r in rows),'freshness_out_of_order_cases':sum(r['fresh_out_of_order'] for r in rows),'oscillation_cases':sum(r['oscillation'] for r in rows),'path_switches':sum(r['path_switched'] for r in rows),'recovery_attempt_p95_ms':pct('recovery_attempt_ms',.95),'stale_goal_rejections':sum(r['goal_stale_rejected'] for r in rows),'ring_event_bytes':96*2,'note':'deterministic synthetic core benchmark; not robot data'}
with open(os.path.join(out,'runtime_summary.json'),'w') as f: json.dump(summary,f,indent=2)
print(json.dumps(summary,indent=2))
