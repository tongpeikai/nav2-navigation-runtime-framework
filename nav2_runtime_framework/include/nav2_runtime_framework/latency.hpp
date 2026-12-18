#pragma once
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <map>
#include <mutex>
#include <string>
#include <vector>
namespace nav2_runtime_framework {
struct LatencyStats { uint64_t samples{}; uint64_t timeouts{}; std::map<std::string,uint64_t> causes; };
class LatencyMonitor { public:
 explicit LatencyMonitor(std::size_t c=256,double p=100):cap_(c),period_(std::isfinite(p)&&p>0?p:100){}
 void observe(double ms,bool timeout=false,const std::string&cause={}){if(!std::isfinite(ms)||ms<0)ms=0;std::lock_guard<std::mutex>l(m_);s_.samples++;if(timeout){s_.timeouts++;s_.causes[cause.empty()?"unspecified":cause]++;}if(cap_){if(v_.size()==cap_)v_.erase(v_.begin());v_.push_back(ms);}}
 bool cycle_timeout(double ms)const{return std::isfinite(ms)&&ms>period_;}
 void configure(std::size_t c,double p=100){std::lock_guard<std::mutex>l(m_);cap_=c;period_=std::isfinite(p)&&p>0?p:100;v_.clear();s_={};}
 double percentile(double p)const{if(!std::isfinite(p))p=.5;p=std::clamp(p,0.,1.);std::lock_guard<std::mutex>l(m_);if(v_.empty())return 0;auto x=v_;std::sort(x.begin(),x.end());return x[static_cast<std::size_t>(p*(x.size()-1))];}
 double timeout_rate()const{std::lock_guard<std::mutex>l(m_);return s_.samples?double(s_.timeouts)/s_.samples:0;}LatencyStats stats()const{std::lock_guard<std::mutex>l(m_);return s_;}std::size_t capacity()const{return cap_;}
 private:std::size_t cap_;double period_;mutable std::mutex m_;std::vector<double>v_;LatencyStats s_;};}
