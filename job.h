#pragma once

#include <string>

enum class Status
{
    READY,
    RUNNING,
    DONE
};

class Job
{
private:
    Status status;
    int id;
    int total_runtime;
    int elapsed_runtime;
    int program_counter;
    int turnaround_time;
    int response_time;

public:
    Job(int runtime);

    void set_status(Status status);
    std::string get_status();

    int get_total_runtime();

    void increment_elapsed_time();
    int get_elapsed_time();

    void increment_program_counter();
    int get_program_counter();

    void set_turnaround_time(int num);
    int get_turnaround_time();

    void set_response_time(int num);
    int get_response_time();

    void set_job_id(int num);
    int get_job_id();
};