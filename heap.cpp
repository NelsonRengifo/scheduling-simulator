#include "heap.h"

Heap::Heap() {}

int Heap::get_parent(int child_index)
{
    return (child_index - 1) / 2;
}

int Heap::get_child(int parent_index)
{
    int left = (2 * parent_index) + 1;
    int right = (2 * parent_index) + 2;

    int child = -1;

    if (left < heap.size()) // we have a left child
    {
        if (right < heap.size()) // we also have a right child
        {
            return compare(left, right);
        }

        child = left;
    }

    return child;
}

void Heap::try_bubble_up()
{
    int child_index = heap.size() - 1;          // Most recently added element
    int parent_index = get_parent(child_index); // parent of child at a given index

    while (parent_index < child_index && heap[parent_index]->get_total_runtime() > heap[child_index]->get_total_runtime())
    {
        Job *temp = heap[parent_index];
        heap[parent_index] = heap[child_index]; // move up the child
        heap[child_index] = temp;               // move down the parent

        child_index = parent_index;             // update child's index to keep track
        parent_index = get_parent(child_index); // get new parent
    }
}

int Heap::compare(int left_child, int right_child)
{
    if (heap[left_child]->get_total_runtime() < heap[right_child]->get_total_runtime())
    {
        return left_child;
    }

    return right_child;
}

void Heap::try_bubble_down()
{
    int parent_index = 0;
    int smallest_child_index = get_child(parent_index);

    while (smallest_child_index != -1 && heap[parent_index]->get_total_runtime() > heap[smallest_child_index]->get_total_runtime())
    {
        Job *temp = heap[smallest_child_index];
        heap[smallest_child_index] = heap[parent_index];
        heap[parent_index] = temp;

        parent_index = smallest_child_index;
        smallest_child_index = get_child(parent_index);
    }
}

void Heap::pop()
{
    if (!heap.empty())
    {
        heap[0] = heap.back();
        heap.pop_back();
        try_bubble_down();
    }
}

void Heap::push(Job *job)
{
    heap.push_back(job);
    try_bubble_up();
}

Job *Heap::peek()
{
    return heap[0];
}

bool Heap::empty()
{
    return heap.empty();
}