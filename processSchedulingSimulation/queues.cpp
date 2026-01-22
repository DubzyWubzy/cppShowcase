
#include "queues.h"

#include <iostream>
#include <string>


bool Queue::isEmpty() {
    return (size == 0);
}

int Queue::getSize() {
    return size;
}

void Queue::printQueue() {
    Node* currentNode = front;
    while (currentNode != nullptr) {
        std::cout << "arrival time: " << currentNode->data.arrivalTime << ", cpu burst: " << currentNode->data.cpuBurst << std::endl;
        currentNode = currentNode->next;
    }
}


void Queue::enqueue(const PCB& val) {
    Node* pushedNode = new Node(val);

    if (front == nullptr) {
        front = pushedNode;
        back = pushedNode;
    } else {
        back->next = pushedNode;
        back = pushedNode;
    }
    
    size++;
}

PCB Queue::dequeue() {
    if (size < 1) {
        std::cout << "ERROR (Cannot Dequeue): EMPTY QUEUE" << std::endl;
        // TODO: print some error here and exit out
    }

    PCB poppedPCB = front->data;
    front = front->next;

    size--;
    return poppedPCB;
}


void PriorityQueue::enqueue(const PCB& val) {
    int priorityTime = val.cpuBurst;
    Node* pushedNode = new Node(val);

    if (front == nullptr) {
        front = pushedNode;
        size++;
        return;
    }

    // this time, we iterate from the front of the queue until the NEXT one's cpu burst is higher
    // then we squeeze the node in

    if (front->data.cpuBurst > priorityTime) {
        pushedNode->next = front;
        front = pushedNode;
        size++;
        return;
    }

    Node* currentNode = front;
    Node* nextNode = currentNode->next;

    while (nextNode != nullptr && nextNode->data.cpuBurst <= priorityTime) {
        currentNode = nextNode;
        nextNode = currentNode->next;
    }
    pushedNode->next = nextNode;
    currentNode->next = pushedNode;

    size++;
}


// TODO: make subclass called circularQueue for RR, this one should be fairly easy
void CircularQueue::enqueue(const PCB& val) {
    Node* pushedNode = new Node(val);

    if (front == nullptr) {
        front = pushedNode;
        back = pushedNode;

        front->prev = back;
        back->next = front;

        currentNode = front;
    } else {
        pushedNode->next = front;
        pushedNode->prev = back;
        back->next = pushedNode;
        front->prev = pushedNode;
        back = pushedNode;
    }
    
    size++;
}


PCB CircularQueue::dequeue() {
    if (currentNode == nullptr) {
        std::cerr << "Dequeue on null currentNode!\n";
        return PCB();
    }
        
    Node* toBeRemoved = currentNode;
    
    // i'm making a whole new copy to avoid any weird segfault issues
    PCB dataCopy;
    dataCopy.pID = toBeRemoved->data.pID;
    dataCopy.arrivalTime = toBeRemoved->data.arrivalTime;
    dataCopy.cpuBurst = toBeRemoved->data.cpuBurst;
    dataCopy.startTime = toBeRemoved->data.startTime;
    dataCopy.completionTime = toBeRemoved->data.completionTime;
    dataCopy.contextCount = toBeRemoved->data.contextCount;
    dataCopy.originalBurst = toBeRemoved->data.originalBurst;
    
    if (size == 1) {
        currentNode = nullptr;
        front = nullptr;
        back = nullptr;
    } else {
        Node* prevNode = toBeRemoved->prev;
        Node* nextNode = toBeRemoved->next;
        
        prevNode->next = nextNode;
        nextNode->prev = prevNode;
        
        if (toBeRemoved == front) front = nextNode;
        if (toBeRemoved == back) back = prevNode;
        
        currentNode = nextNode;
    }
    
    size--;
    delete toBeRemoved;
    return dataCopy;
}

void CircularQueue::advance() {
    currentNode = currentNode->next;
}

// this function is for testing purposes
void CircularQueue::debugPrint() {
    if (isEmpty()) {
        std::cerr << "Queue is empty\n";
        return;
    }
    
    std::cerr << "Queue contents (starting from currentNode):\n";
    Node* node = currentNode;
    int count = 0;
    do {
        std::cerr << "  Process ID: " << node->data.pID << "\n";
        node = node->next;
        count++;
        if (count > size + 5) { // Safety check
            std::cerr << "  ERROR: Circular reference detected!\n";
            break;
        }
    } while (node != currentNode);
    std::cerr << "Total nodes traversed: " << count << ", Expected size: " << size << "\n";
}