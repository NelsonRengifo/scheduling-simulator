#include "scheduler.h"

Scheduler::Scheduler() : id(1), time(0), time_quantum(25), allotment(50) {}

void Scheduler::add_job(std::unique_ptr<Job> job)
{
    PCB pcb = PCB();
    pcb.job_id = id;
    pcb.remaining_quantum = time_quantum;
    pcb.allotment = allotment;

    job->set_job_id(id);

    id_to_job.emplace(id, std::move(job));
    id_to_pcb.emplace(id, pcb);
    queue.push(id_to_job.at(id).get());
    Q3.push(id_to_job.at(id).get());
    heap.push(id_to_job.at(id).get());
    ++id;
}

int Scheduler::get_total_runtime()
{
    return time;
}

void Scheduler::run_rr()
{
    while (!queue.empty())
    {
        int remaining_quantum = time_quantum;

        Job *job = queue.front();

        if (job->get_response_time() == -1)
        {
            job->set_response_time(time);
        }

        while (job->get_status() != "DONE" && remaining_quantum > 0)
        {
            ++time;
            --remaining_quantum;

            job->set_status(Status::RUNNING);
            job->increment_program_counter();
            job->increment_elapsed_time();

            if (job->get_elapsed_time() == job->get_total_runtime())
            {
                job->set_status(Status::DONE);
                job->set_turnaround_time(time);
                queue.pop();
            }
        }

        if (job->get_status() != "DONE")
        {
            queue.pop();
            queue.push(job);
            job->set_status(Status::READY);
        }
    }
}

void Scheduler::run_sjf()
{
    while (!heap.empty())
    {
        Job *job = heap.peek();

        if (job->get_response_time() == -1)
        {
            job->set_response_time(time);
        }

        while (job->get_status() != "DONE")
        {
            ++time;

            job->set_status(Status::RUNNING);
            job->increment_program_counter();
            job->increment_elapsed_time();

            if (job->get_elapsed_time() == job->get_total_runtime())
            {
                job->set_status(Status::DONE);
                job->set_turnaround_time(time);
                heap.pop();
            }
        }
    }
}

void Scheduler::run_fifo()
{
    while (!queue.empty())
    {
        Job *job = queue.front();

        if (job->get_response_time() == -1)
        {
            job->set_response_time(time);
        }

        while (job->get_status() != "DONE")
        {
            ++time;

            job->set_status(Status::RUNNING);
            job->increment_program_counter();
            job->increment_elapsed_time();

            if (job->get_elapsed_time() == job->get_total_runtime())
            {
                job->set_status(Status::DONE);
                job->set_turnaround_time(time);
                queue.pop();
            }
        }
    }
}

int Scheduler::get_allotment_time(int id)
{
    PCB &pcb = id_to_pcb[id];

    return pcb.allotment;
}

int Scheduler::get_remaining_quantum(int id)
{
    PCB &pcb = id_to_pcb[id];

    return pcb.remaining_quantum;
}

void Scheduler::decrement_remaining_quantum(int id)
{
    PCB &pcb = id_to_pcb[id];
    --pcb.remaining_quantum;
}

void Scheduler::decrement_allotment_time(int id)
{
    PCB &pcb = id_to_pcb[id];
    --pcb.allotment;
}

std::queue<Job *> *Scheduler::get_highest_priority_queue()
{
    if (!Q3.empty())
    {
        return &Q3;
    }

    else if (!Q2.empty())
    {
        return &Q2;
    }

    else if (!Q1.empty())
    {
        return &Q1;
    }

    return nullptr;
}

void Scheduler::reset_remaining_quantum(int id)
{
    PCB &pcb = id_to_pcb[id];
    pcb.remaining_quantum = time_quantum;
}

void Scheduler::reset_allotment_time(int id)
{
    PCB &pcb = id_to_pcb[id];
    pcb.allotment = allotment;
}

void Scheduler::run_level(std::queue<Job *> *current_queue, std::queue<Job *> *next_queue)
{
    while (!current_queue->empty())
    {
        Job *job = current_queue->front();

        if (job->get_response_time() == -1)
        {
            job->set_response_time(time);
        }

        job->set_status(Status::RUNNING);

        while (job->get_status() != "DONE" && (get_remaining_quantum(job->get_job_id()) > 0 && get_allotment_time(job->get_job_id()) > 0))
        {
            ++time;

            decrement_allotment_time(job->get_job_id());
            decrement_remaining_quantum(job->get_job_id());

            job->increment_program_counter();
            job->increment_elapsed_time();

            if (job->get_elapsed_time() == job->get_total_runtime())
            {
                job->set_status(Status::DONE);
                job->set_turnaround_time(time);
                current_queue->pop();
            }
        }

        if (job->get_status() != "DONE")
        {
            current_queue->pop();

            if (get_allotment_time(job->get_job_id()) != 0)
            {
                current_queue->push(job);
            }

            else
            {
                if (next_queue != nullptr)
                {
                    next_queue->push(job);
                }

                else
                {
                    current_queue->push(job);
                }

                reset_allotment_time(job->get_job_id());
            }

            reset_remaining_quantum(job->get_job_id());

            job->set_status(Status::READY);
        }
    }
}

void Scheduler::run_mlfq()
{
    std::queue<Job *> *current_queue = get_highest_priority_queue();

    while (current_queue != nullptr)
    {
        if (current_queue == &Q3)
        {
            run_level(current_queue, &Q2);
        }

        else if (current_queue == &Q2)
        {
            run_level(current_queue, &Q1);
        }

        else if (current_queue == &Q1)
        {
            run_level(current_queue, nullptr);
        }

        current_queue = get_highest_priority_queue();
    }
}

double Scheduler::avg_turnaround_time()
{
    int sum = 0;
    for (auto &[id, job] : id_to_job)
    {
        sum += job->get_turnaround_time();
    }

    return sum / id_to_job.size();
}

double Scheduler::avg_response_time()
{
    int sum = 0;
    for (auto &[id, job] : id_to_job)
    {
        sum += job->get_response_time();
    }

    return sum / id_to_job.size();
}
