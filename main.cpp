#include "job.h"
#include "heap.h"
#include "scheduler.h"
#include <iostream>
#include <memory>

int main()
{
    auto A = std::make_unique<Job>(100);
    auto B = std::make_unique<Job>(100);
    auto C = std::make_unique<Job>(100);

    Scheduler MLFQ = Scheduler();

    MLFQ.add_job(std::move(A));
    MLFQ.add_job(std::move(B));
    MLFQ.add_job(std::move(C));

    // For benchmark:
    // - assume all jobs arrive at t = 0

    MLFQ.run_mlfq();

    std::cout
        << "ATT: " << MLFQ.avg_turnaround_time() << "\n"
        << "ART: " << MLFQ.avg_response_time() << "\n";

    return 0;
}