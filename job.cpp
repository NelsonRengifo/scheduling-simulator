#include "job.h"

Job::Job(int runtime) : status(Status::READY),
                        total_runtime(runtime),
                        elapsed_runtime(0),
                        program_counter(0),
                        turnaround_time(0),
                        id(-1),           // Scheduler assigns the id
                        response_time(-1) // -1 indicates the job has never executed
{
}

void Job::set_status(Status status)
{
    this->status = status;
}

std::string Job::get_status()
{
    std::string status;

    switch (this->status)
    {
    case Status::READY:
        return "READY";
    case Status::RUNNING:
        return "RUNNING";
    case Status::DONE:
        return "DONE";
    default:
        return "ERROR";
    }
}

int Job::get_total_runtime()
{
    return total_runtime;
}

void Job::increment_elapsed_time()
{
    ++elapsed_runtime;
}

int Job::get_elapsed_time()
{
    return elapsed_runtime;
}

int Job::get_program_counter()
{
    return program_counter;
}

void Job::increment_program_counter()
{
    ++program_counter;
}

void Job::set_turnaround_time(int num)
{
    turnaround_time = num;
}

int Job::get_turnaround_time()
{
    return turnaround_time;
}

void Job::set_response_time(int num)
{
    response_time = num;
}

int Job::get_response_time()
{
    return response_time;
}

void Job::set_job_id(int num)
{
    id = num;
}

int Job::get_job_id()
{
    return id;
}