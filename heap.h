#pragma once

#include "job.h"
#include <vector>
#include <utility>

class Heap // Min heap
{
private:
    std::vector<Job *> heap;
    int get_parent(int child_index);
    int get_child(int parent_index);
    void try_bubble_up();
    void try_bubble_down();
    int compare(int left_child, int right_child);

public:
    Heap();
    void push(Job *job);
    void pop();
    Job *peek();
    bool empty();
};