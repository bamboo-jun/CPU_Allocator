#include <iostream>
#include <fstream>
#include <filesystem> 
#include <vector>
#include "task.h"
#include "allocater.h"
#include "json.hpp"

using ordered_json=nlohmann::ordered_json;

int main()
{
	std::string filename = "tasks.json";
    if (!std::filesystem::exists(filename)) {
        std::cerr << "错误：文件 " << filename << " 不存在！" << std::endl;
        std::cerr << "当前工作目录: " << std::filesystem::current_path() << std::endl;
        return 1;
    }
    std::ifstream input_file("tasks.json");
	
	if (!input_file.is_open())
	{
		printf("文件打开失败");
		return false;
	}

    ordered_json input_data;
    input_file>>input_data;
    input_file.close();

	Allocater allocater;
	

	for(auto &task_data:input_data)
	{
		Task task{task_data["id"],
		task_data["priority"],
	    task_data["arrival_time"],
	    task_data["threads"],
	    task_data["cal_duration"]};

		allocater.add_task(task);
	}

	allocater.allocater();

    std::vector<Task>result=allocater.getresult();
	ordered_json output_data=ordered_json::array();
	for(auto &res:result)
	{
		output_data.push_back(
			{{"id",res.id},
			{"priority",res.priority},
			{"arrival_time",res.arrival_time},
			{"start_time",res.start_time},
			{"finish_time",res.finish_time},
			{"threads",res.threads},
			{"cal_duration",res.cal_duration},
			{"allocate_high_cores",res.allocate_high_cores},
			{"allocate_shared_cores",res.allocate_shared_cores}
		}
		);
	}
	std::ofstream output_file("output.json");

	if(!output_file.is_open())
	{
		printf("文件输出失败");
		return false;
	}
	output_file<<output_data.dump(4);
	output_file.close();

	std::cout << "调度完成! 结果已保存到 output.json" << std::endl;
	return 0;
}