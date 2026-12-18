#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <mutex>
#include <chrono>
namespace nav2_runtime_framework { struct Freshness{double age_ms{},interval_ms{};bool expired{},out_of_order{},interrupted{},recovered{},tf_error{},map_stale{};};struct FreshnessStats{uint64_t received{},expired{},out_of_order{},interrupted{},recovered{};};
struct MapUpdateState{uint64_t updates{};int64_t last_update_monotonic_ms{-1};bool stale{true};};
class MapUpdateMonitor{public:void mark_update(){std::lock_guard<std::mutex>l(m_);updates_++;last_=now();}MapUpdateState state(double gap)const{std::lock_guard<std::mutex>l(m_);auto n=now();return{updates_,last_,last_<0||n-last_>static_cast<int64_t>(std::max(0.0,gap))};}private:static int64_t now(){return std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();}uint64_t updates_{};int64_t last_{-1};mutable std::mutex m_;};
class FreshnessMonitor{public:explicit FreshnessMonitor(double age=500,double gap=1000):age_(valid(age,500)),gap_(valid(gap,1000)){}
 Freshness observe(int64_t stamp,int64_t rx,bool tf=false,bool map=false,int64_t mono=-1){std::lock_guard<std::mutex>l(m_);Freshness f;f.age_ms=std::max<int64_t>(0,rx-stamp);f.expired=f.age_ms>age_;f.out_of_order=have_stamp_&&stamp<last_stamp_;f.interval_ms=have_rx_?double(mono>=0&&have_mono_?mono-last_mono_:rx-last_rx_):0;f.interrupted=have_rx_&&f.interval_ms>gap_;f.recovered=had_fault_&&!f.expired&&!f.interrupted&&!f.out_of_order;f.tf_error=tf;f.map_stale=map;s_.received++;if(f.expired)s_.expired++;if(f.out_of_order)s_.out_of_order++;if(f.interrupted)s_.interrupted++;if(f.recovered)s_.recovered++;had_fault_=f.expired||f.interrupted||f.out_of_order||tf||map;last_stamp_=std::max(last_stamp_,stamp);last_rx_=rx;have_stamp_=have_rx_=true;if(mono>=0){last_mono_=mono;have_mono_=true;}return f;}
 FreshnessStats stats()const{std::lock_guard<std::mutex>l(m_);return s_;}double max_age_ms()const{return age_;}double max_gap_ms()const{return gap_;}
 private:static double valid(double x,double d){return std::isfinite(x)&&x>=0?x:d;}double age_,gap_;mutable std::mutex m_;bool have_stamp_{},have_rx_{},have_mono_{},had_fault_{};int64_t last_stamp_{},last_rx_{},last_mono_{};FreshnessStats s_;};}
