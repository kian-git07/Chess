#include "queue.h"

#include <utility>
using namespace std;

void Queue::clear() {
    while (head != nullptr) {
        Node *front = head;
        head = front->next;
        delete front;
    }
}

Queue::Queue() :
    head{nullptr} {}

Queue::~Queue() {
    clear();
}

Queue::Queue(const Queue &other) {
    Queue copy;
    Node **copy_head = &copy.head;
    const Node *n;

    for (n = other.head; n != nullptr; n = n->next) {
        *copy_head = new Node{n->data, nullptr};
        copy_head = &(*copy_head)->next;
    }
    
    swap(head, copy.head);
}

Queue::Queue(Queue &&other) : head{other.head} {
    other.head = nullptr;
}

Queue &Queue::operator=(const Queue &other) {
    if (this != &other) {
        Queue copy{other};
        swap(head, copy.head);
    }
    return *this;
}

Queue &Queue::operator=(Queue &&other) {
    if (this != &other) {
        clear();
        head = other.head;
        other.head = nullptr;
    }
    return *this;
}

void Queue::add(const Data &move) {
    Node **copy_head = &head;
    while (*copy_head != nullptr) {
        copy_head = &(*copy_head)->next;
    }
    *copy_head = new Node{move, nullptr};
}

Data Queue::deque() {
    if (head == nullptr) cerr << "Cannot dequeue from an empty queue";

    Node *front = head;
    Data move = front->data;
    head = front->next;
    delete front;
    return move;
}

bool Queue::empty() const {
    return head == nullptr;
}

Queue::QueueIterator::QueueIterator(const Node *current) :
    current{current} {}

const Data &Queue::QueueIterator::operator*() const {
    return current->data;
}

Queue::QueueIterator &Queue::QueueIterator::operator++() {
    current = current->next;
    return *this;
}

Queue::QueueIterator Queue::QueueIterator::operator++(int) {
    QueueIterator previous = *this;
    ++(*this);
    return previous;
}

bool Queue::QueueIterator::operator==(const QueueIterator &other) const {
    return current == other.current;
}

bool Queue::QueueIterator::operator!=(const QueueIterator &other) const {
    return !(*this == other);
}

Queue::QueueIterator Queue::begin() const {
    return QueueIterator{head};
}

Queue::QueueIterator Queue::end() const {
    return QueueIterator{nullptr};
}
