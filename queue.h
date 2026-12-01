#ifndef QUEUE_H
#define QUEUE_H

#include "data.h"

class Queue {

    struct Node {
        const Data data;
        Node *next = nullptr;
    };

    Node *head = nullptr;

    // Removes all moves from the queue
    void clear();

public:
    class QueueIterator {
        friend class Queue;

        const Node *current;

        // Starts at the given node
        explicit QueueIterator(const Node *current);

    public:
        // Returns the current move by const reference
        const Data &operator*() const;

        // Advances to the next node and returns this iterator
        QueueIterator &operator++();

        // Advances to the next node and returns the prior iterator
        QueueIterator operator++(int);

        // Returns whether both iterators point to the same node
        bool operator==(const QueueIterator &other) const;

        // Returns whether the iterators point to different nodes
        bool operator!=(const QueueIterator &other) const;
    };

    Queue();
    ~Queue();
    Queue(const Queue &other);
    Queue(Queue &&other);

    Queue &operator=(const Queue &other);
    Queue &operator=(Queue &&other);

    // Adds the move to the back of the queue
    void add(const Data &move);

    // Removes and returns the oldest move
    Data deque();

    // Returns whether the queue has no moves
    bool empty() const;

    // Returns a read-only iterator starting at the oldest move
    QueueIterator begin() const;

    // Returns the iterator just past the newest move
    QueueIterator end() const;
};

#endif
