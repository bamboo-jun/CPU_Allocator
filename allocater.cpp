#include "allocater.h"

double max_time=0.0;
Allocater::Allocater():available_high_cores(8),available_shared_cores(24),cur_time(0){}

void Allocater::allocater()
{
    while(!events.empty())
    {
       Event cur_event=events.top();
       events.pop();
       cur_time=cur_event.arr_time;
       if(cur_time<=max_time)
       {
       if(cur_event.type==TASK_ARRIVAL)
       {
          dealwith_arrivalEvent(cur_event.task);
          process_waiting_queues();
       }
       else{
          dealwith_completeEvent(cur_event.task);
       }
      }
      else
      {
         dealwith_completeEvent(cur_event.task);
         process_waiting_queues();
      }
       
    }
    
}


void Allocater::add_task(const Task&task)
{
  auto task_ptr=std::make_shared<Task>(task);
  tasks.push_back(task_ptr);
  Event arrival_task{task.arrival_time,TASK_ARRIVAL,task.id,task_ptr};
  events.push(arrival_task);
  if(task.arrival_time>max_time)
  max_time=task.arrival_time;

}

void Allocater::dealwith_arrivalEvent(std::shared_ptr<Task> task)
{
   //仅添加新到达任务，不处理任务
   new_arrivals.push_back(task);
    
}

void Allocater::dealwith_completeEvent(std::shared_ptr<Task> task)
{
   //仅释放资源，不处理任务
   if(task->priority==0)
   {
    available_shared_cores+=task->allocate_shared_cores;
   }
   else if(task->priority==1)
   {
    available_high_cores+=task->allocate_high_cores;
    available_shared_cores+=task->allocate_shared_cores;
   }
}


void Allocater::process_waiting_queues()
{
//处理高级任务队列
   while(!high_priority.empty())
   {
      auto task=high_priority.front();
        if(task->threads<=available_high_cores)
        {
           task->start_time=cur_time;
           task->finish_time=cur_time+task->cal_duration;
           task->allocate_high_cores=task->threads;//分配到的高核
           available_high_cores=available_high_cores-task->threads;
           Event processed_event{task->finish_time,TASK_COMPELETE,task->id,task};
           events.push(processed_event);
           high_priority.pop();
        }
        else if(task->threads>available_high_cores&&task->threads<=available_shared_cores+available_high_cores)
        {
           task->start_time=cur_time;
           task->finish_time=cur_time+task->cal_duration;
           task->allocate_high_cores=available_high_cores;//分配到的高核
           task->allocate_shared_cores=task->threads-task->allocate_high_cores;//分配到的共享核
           available_shared_cores=available_shared_cores-task->allocate_shared_cores;
           available_high_cores=0;
           Event processd_event{task->finish_time,TASK_COMPELETE,task->id,task};
           events.push(processd_event);
           high_priority.pop();
        }
        else{
         break;
        }
   }
//处理新到达的高级任务
   for(auto itr=new_arrivals.begin();itr!=new_arrivals.end();)
   {
      if((*itr)->priority==1)
      {
         if((*itr)->threads<=available_high_cores)
        {
           (*itr)->start_time=cur_time;
           (*itr)->finish_time=cur_time+(*itr)->cal_duration;
           (*itr)->allocate_high_cores=(*itr)->threads;//分配到的高核
           available_high_cores=available_high_cores-(*itr)->threads;
           Event processed_event{(*itr)->finish_time,TASK_COMPELETE,(*itr)->id,(*itr)};
           events.push(processed_event);
           itr = new_arrivals.erase(itr);
        }
        else if((*itr)->threads>available_high_cores&&(*itr)->threads<=available_shared_cores+available_high_cores)
        {
           (*itr)->start_time=cur_time;
           (*itr)->finish_time=cur_time+(*itr)->cal_duration;
           (*itr)->allocate_high_cores=available_high_cores;//分配到的高核
           (*itr)->allocate_shared_cores=(*itr)->threads-(*itr)->allocate_high_cores;//分配到的共享核
           available_shared_cores=available_shared_cores-(*itr)->allocate_shared_cores;
           available_high_cores=0;
           Event processd_event{(*itr)->finish_time,TASK_COMPELETE,(*itr)->id,(*itr)};
           events.push(processd_event);
           itr = new_arrivals.erase(itr);
        }
        else{
         high_priority.push((*itr));
         itr = new_arrivals.erase(itr);
        }
      }
      else{
         itr++;
      }
   }
//处理低级任务队列
while(!low_priority.empty())
   {
      auto task=low_priority.front();
        if(task->threads<=available_shared_cores)
        {
           task->start_time=cur_time;
           task->finish_time=cur_time+task->cal_duration;
           task->allocate_shared_cores=task->threads;//分配到的共享核
           available_shared_cores=available_shared_cores-task->threads;
           Event processed_event{task->finish_time,TASK_COMPELETE,task->id,task};
           events.push(processed_event);
           low_priority.pop();
        }
        else{
         break;
        }
   }
//处理新到达的低级任务
   for(auto itr=new_arrivals.begin();itr!=new_arrivals.end();)
   {
      if((*itr)->priority==0)
      {
         if((*itr)->threads<=available_shared_cores)
        {
           (*itr)->start_time=cur_time;
           (*itr)->finish_time=cur_time+(*itr)->cal_duration;
           (*itr)->allocate_shared_cores=(*itr)->threads;//分配到的共享核
           available_shared_cores=available_shared_cores-(*itr)->threads;
           Event processed_event{(*itr)->finish_time,TASK_COMPELETE,(*itr)->id,(*itr)};
           events.push(processed_event);
           itr = new_arrivals.erase(itr);
        }
        
        else{
         low_priority.push((*itr));
         itr = new_arrivals.erase(itr);
        }
      }
      else{
         itr++;
      }
   }

}

std::vector<Task>Allocater::getresult()
{
   std::vector<Task>answer;
   for(auto &ans:tasks)
   {
      answer.push_back(*ans);
   }
   return answer;
}