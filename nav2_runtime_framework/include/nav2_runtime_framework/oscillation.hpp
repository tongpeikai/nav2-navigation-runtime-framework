#pragma once
#include <cmath>
#include <cstddef>
#include <deque>
#include <mutex>
namespace nav2_runtime_framework {enum class MotionClass{NORMAL,ROTATION,LOW_SPEED,STALLED,OSCILLATING};class OscillationDetector{public:explicit OscillationDetector(size_t c=20,double w=1000):cap_(c?c:1),window_(w>0?w:1000){}void reset(){std::lock_guard<std::mutex>l(m_);q_.clear();}MotionClass observe(double d,double y,double t=0){std::lock_guard<std::mutex>l(m_);if(!std::isfinite(d)||!std::isfinite(y))return MotionClass::STALLED;q_.push_back({d,y,t});while(q_.size()>cap_||(!q_.empty()&&t-q_.front().t>window_))q_.pop_front();if(q_.size()<3)return std::abs(d)<1e-4?MotionClass::LOW_SPEED:MotionClass::NORMAL;double net=0,total=0,prev=0;int flips=0;for(auto x:q_){net+=x.d;total+=std::abs(x.d);if(prev*x.d<0)flips++;if(std::abs(x.d)>1e-9)prev=x.d;}if(total<1e-5)return MotionClass::STALLED;if(flips>=2&&std::abs(net)<.35*total)return MotionClass::OSCILLATING;if(std::abs(y)>1&&total<.05*q_.size())return MotionClass::ROTATION;return std::abs(net)<.001?MotionClass::LOW_SPEED:MotionClass::NORMAL;}private:struct S{double d,y,t;};size_t cap_;double window_;std::deque<S>q_;mutable std::mutex m_;};}
