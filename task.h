#pragma once
#include <memory>
struct Task{
    int    id;
    int    priority;
    double arrival_time;
    int    threads;
    double cal_duration;
    double start_time;
    double finish_time;
    int allocate_high_cores=0;
    int allocate_shared_cores=0;
    
    
};