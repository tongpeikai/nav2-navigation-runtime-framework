#pragma once
#include <atomic>
#include <cstdint>
namespace nav2_runtime_framework {class GoalGuard{public:uint64_t start(){return generation_.fetch_add(1)+1;}void cancel(){generation_.fetch_add(1);}bool accepts(uint64_t g)const{return g&&g==generation_.load();}uint64_t current()const{return generation_.load();}private:std::atomic<uint64_t>generation_{0};};}
