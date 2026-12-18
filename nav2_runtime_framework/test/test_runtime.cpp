#include "nav2_runtime_framework/runtime.hpp"
#include <fstream>
#include <iostream>
#include <string>
using namespace nav2_runtime_framework;
#define CHECK(x) do { if (!(x)) { std::cerr << "FAIL: " << #x << "\n"; return 1; } } while (0)
int main(){
  LatencyMonitor l(3,10); l.observe(1); l.observe(3,true,"planner"); l.observe(2); l.observe(9);
  CHECK(l.stats().samples==4); CHECK(l.percentile(.5)==3); CHECK(l.percentile(-1)==2); CHECK(l.percentile(9)==9); CHECK(l.cycle_timeout(11));
  LatencyMonitor zero(0); zero.observe(5); CHECK(zero.stats().samples==1&&zero.percentile(.5)==0);
  FreshnessMonitor f(10,5); f.observe(10,10, false,false,100); auto x=f.observe(9,20,true,true,110); CHECK(x.expired&&x.out_of_order&&x.interrupted&&x.tf_error&&x.map_stale); auto r=f.observe(21,22,false,false,112); CHECK(r.recovered);
  Path a{{{0,0},{1,0}}},b{{{0,0},{1,1},{2,1}}}; PathSwitcher s(.1,.01,100); CHECK(s.should_switch(a,b,1,2,0)); CHECK(!s.should_switch(a,b,1,2,50)); CHECK(s.should_switch(a,b,1,2,101)); a.valid=false; CHECK(s.should_switch(a,b,2,2,102));
  OscillationDetector o(5,100); o.observe(1,0,0);o.observe(-1,0,10);o.observe(1,0,20);CHECK(o.observe(-1,0,30)==MotionClass::OSCILLATING);o.reset();CHECK(o.observe(0,0,0)==MotionClass::LOW_SPEED);
  RecoveryBudget rb(10); rb.record(6,false,10); CHECK(!rb.allow(10)); CHECK(rb.next_allowed_ms()>10); CHECK(!rb.exhausted()); rb.record(5,true,20); CHECK(rb.exhausted()); rb.reset(); CHECK(rb.used()==0); rb.record(9,true,0); CHECK(!rb.allow(1,2));
  GoalGuard g; auto old=g.start(); auto current=g.start(); g.cancel(); CHECK(!g.accepts(old)&&!g.accepts(current)); auto fresh=g.start(); CHECK(g.accepts(fresh));
  EventLog e(2,256); e.add({fresh,fresh,"plan\"","line\nreason",1}); e.add({fresh,fresh,"control","x",2}); e.add({fresh,fresh,"recovery","timeout",3}); CHECK(e.size()==2&&e.dropped()==1&&e.bytes_used()<=256); CHECK(e.write_jsonl("runtime_events_test.jsonl")); return 0;
}
