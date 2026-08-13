#pragma once

#include "job.h"
#include "heap.h"
#include <queue>
#include <unordered_map>
#include <memory>
#include <iostream>
#include <unistd.h>

/*
    class scheduler:

    Responsibility: pick which jobs get CPU time.
    Role: Enforce a policy for every job that arrives.
    Owns: active jobs, data about the jobs.
    Does not do:
        - create jobs
        - execute jobs
        - save state (we will for testing purposes)
    Works with: job.cpp

    Design Notes:
        - The class will implement multiple policies.
        - One function will determine which one to run.
*/

enum class Policy
{
    FIFO,
    SJF,
    RR
};

struct PCB
{
    int job_id;
    int remaining_quantum;
    int allotment;
};

class Scheduler
{
private:
    std::queue<Job *> queue;
    std::queue<Job *> Q3;
    std::queue<Job *> Q2;
    std::queue<Job *> Q1;
    Heap heap = Heap();
    std::unordered_map<int, std::unique_ptr<Job>> id_to_job;
    std::unordered_map<int, PCB> id_to_pcb;
    int id;
    int time;
    int time_quantum;
    int allotment;

public:
    Scheduler();
    void add_job(std::unique_ptr<Job> job);
    void run_rr();
    void run_sjf();
    void run_fifo();
    void run_mlfq();
    void run_level(std::queue<Job *> *current_queue, std::queue<Job *> *next_queue);
    int get_total_runtime();
    int get_allotment_time(int id);
    void reset_allotment_time(int id);
    void reset_remaining_quantum(int id);
    int get_remaining_quantum(int id);
    std::queue<Job *> *get_highest_priority_queue();
    void decrement_remaining_quantum(int id);
    void decrement_allotment_time(int id);
    double avg_turnaround_time();
    double avg_response_time();
};