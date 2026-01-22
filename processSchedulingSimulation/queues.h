#ifndef QUEUES_H
#define QUEUES_H

struct PCB {
    int pID;
    int arrivalTime; // this is always given as an int
    int cpuBurst; // also always given as int
    int originalBurst;

    float outOfQueueTime; // probably won't be used in FCFS

    float startTime = -1;
    float completionTime;

    // maybe have a way to produce the calculated values here?

    int contextCount = 0;
    // priority is not a factor
    // will we need anything else for the PCB?
};

struct Node {
    PCB data;
    Node* next;
    Node* prev; // will only be using this one for the Round Robin 

    // a constructor would be helpful
    Node(const PCB& val) : data(val), next(nullptr) {} // as newly pushed items never have anything afterwards, next will always be null
};

class Queue { //using a singularly linked list implementation WITH the back pointer saved
protected:
    Node* front;
    Node* back;
    int size;

public:
    //constructors
    Queue() : front(nullptr), back(nullptr), size(0) {}


    bool isEmpty();
    int getSize();
    void printQueue();

    // we need functions for enqueuing and dequeueing
    virtual void enqueue(const PCB& val);
    virtual PCB dequeue();
};

class PriorityQueue: public Queue {

public:
    PriorityQueue() : Queue() {}
    void enqueue(const PCB& val) override;
};

class CircularQueue: public Queue{
    
public:
    Node* currentNode; // i realize it's not the best practice to put attributes as public
    // but i want to make sure this is easily accesible outside the class, no matter the circumstances

    CircularQueue() : Queue() {}

    void enqueue(const PCB& val) override;
    PCB dequeue() override;


    void advance();
    //TODO: maybe a different printQueue function as well
    void debugPrint();
};
#endif