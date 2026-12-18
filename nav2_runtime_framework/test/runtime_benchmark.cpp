#include "nav2_runtime_framework/runtime.hpp"
#include <chrono>
#include <fstream>
#include <iostream>
#include <string>
using namespace nav2_runtime_framework;
int main(int argc,char**argv){std::string csv="runtime_benchmark.csv",json="runtime_benchmark.json";for(int i=1;i+1<argc;i++){if(std::string(argv[i])=="--csv")csv=argv[++i];else if(std::string(argv[i])=="--json")json=argv[++i];}
  LatencyMonitor on(256,20),off(256,20); FreshnessMonitor fresh(25,10); PathSwitcher sw(.1,.01,0); RecoveryBudget budget(50); EventLog events(64,4096); Path a{{{0,0},{1,0}}},b{{{0,0},{1,1}}}; uint64_t expired=0,switches=0;
  auto t0=std::chrono::steady_clock::now(); for(int i=0;i<1000;i++){auto s=std::chrono::steady_clock::now();on.observe(std::chrono::duration<double,std::micro>(std::chrono::steady_clock::now()-s).count()/1000.0);} double on_ms=std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-t0).count();
  t0=std::chrono::steady_clock::now(); for(int i=0;i<1000;i++){auto s=std::chrono::steady_clock::now();off.observe(std::chrono::duration<double,std::micro>(std::chrono::steady_clock::now()-s).count()/1000.0);} double off_ms=std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-t0).count();
  for(int i=0;i<20;i++){auto f=fresh.observe(i*10,i*10+(i%4?5:40),false,false,i*10);expired+=f.expired;switches+=sw.should_switch(a,b,1,2,i*10,false,i==10);events.add({1,1,"sample","runtime",i});budget.record(i<3?5:20,i==2,i*10);}
  std::ofstream out(csv);out<<"metric,value\nlatency_enabled_loop_ms,"<<on_ms<<"\nlatency_disabled_loop_ms,"<<off_ms<<"\nfreshness_expired,"<<expired<<"\npath_switches,"<<switches<<"\nrecovery_used_ms,"<<budget.used()<<"\nrecovery_exhausted,"<<budget.exhausted()<<"\nevent_bytes,"<<events.bytes_used()<<"\nevent_dropped,"<<events.dropped()<<"\n";out.close();std::ofstream jout(json);jout<<"{\"latency_enabled_loop_ms\":"<<on_ms<<",\"latency_disabled_loop_ms\":"<<off_ms<<",\"freshness_expired\":"<<expired<<",\"path_switches\":"<<switches<<",\"recovery_used_ms\":"<<budget.used()<<",\"recovery_exhausted\":"<<(budget.exhausted()?"true":"false")<<",\"event_bytes\":"<<events.bytes_used()<<",\"event_dropped\":"<<events.dropped()<<"}\n";std::cout<<"benchmark_samples=1000\n";return 0;}
