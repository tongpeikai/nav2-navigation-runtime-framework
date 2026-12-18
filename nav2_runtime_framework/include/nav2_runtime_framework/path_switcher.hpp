#pragma once
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <mutex>
#include <utility>
#include <vector>
namespace nav2_runtime_framework { struct Path{std::vector<std::pair<double,double>> p;bool valid{true};}; class PathSwitcher{public:PathSwitcher(double d=.5,double h=.1,double c=1000):diff_(std::max(0.,d)),hyst_(std::max(0.,h)),cool_(std::max(0.,c)){}void configure(double d,double h,double c){std::lock_guard<std::mutex>l(m_);diff_=std::max(0.,d);hyst_=std::max(0.,h);cool_=std::max(0.,c);last_=-1;}static double geometry_difference(const Path&a,const Path&b){if(a.p.empty()||b.p.empty())return a.p.empty()&&b.p.empty()?0:1e9;auto n=std::max(a.p.size(),b.p.size());double z=0;for(size_t i=0;i<n;i++){auto x=a.p[std::min(i,a.p.size()-1)],y=b.p[std::min(i,b.p.size()-1)];z+=std::hypot(x.first-y.first,x.second-y.second);}return z/n;}bool should_switch(const Path&o,const Path&c,double oq,double cq,double now,bool old_invalid=false,bool goal_changed=false,bool replan=false){std::lock_guard<std::mutex>l(m_);if(old_invalid||!o.valid||goal_changed||replan){last_=now;return true;}if(last_>=0&&now-last_<cool_)return false;if(c.p.empty()||geometry_difference(o,c)<diff_||cq<=oq+hyst_)return false;last_=now;return true;}private:double diff_,hyst_,cool_,last_{-1};mutable std::mutex m_;};}
