#pragma once
#include <vector>
#include <string>
#include <queue>
#include "task.h"

enum EventType{TASK_ARRIVAL,TASK_COMPELETE};

struct Event{
double arr_time;//事件到达时间
EventType type; //事件类型
int task_idx;    //关联事件
std::shared_ptr<Task> task;

bool operator<(const Event&other)const{
    return (arr_time>other.arr_time)||(arr_time==other.arr_time&&type==TASK_ARRIVAL&&other.type==TASK_COMPELETE);
}       //事件优先队列：时间越早优先级越高，若时间相同，则完成事件优先级高于到达事件
};
class Allocater{
public:
    Allocater();
    
    void add_task(const Task &task);
    void allocater();
    std::vector<Task>getresult();

private:
    
    int available_high_cores;
    int available_shared_cores;
    std::vector<std::shared_ptr<Task>>tasks;        //任务集合
    std::priority_queue<Event>events;               //事件优先队列
    std::queue<std::shared_ptr<Task>>high_priority; //高优先级任务id队列
    std::queue<std::shared_ptr<Task>>low_priority;  //低优先级任务id队列

    void dealwith_arrivalEvent(std::shared_ptr<Task> task);
    void dealwith_completeEvent(std::shared_ptr<Task> task);
    void process_waiting_queues();
    double cur_time;
    std::vector<std::shared_ptr<Task>>new_arrivals;
    bool processing_event=false;
};