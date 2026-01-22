
#include <iostream>
#include <string>

#include <fstream>
#include <sstream>

#include <vector>

#include "queues.h"



// I'm only using the vector to store the file contents and PCB information for output, NOT the actual queue processes for my scheduling algorithms.
// TODO: CLARIFY THAT^^ IN THE README
std::vector<PCB> inputParser(std::string fileName) { 
    int id;
    int arrivalTime;
    int cpuBurst;
    std::vector<PCB> prequeueStorage;

    std::ifstream file(fileName);
    if (!file.is_open()) {
        std::cerr << "Error opening file!" << std::endl;
        return prequeueStorage;
    }


    while (file >> id >> arrivalTime >> cpuBurst) {
        PCB currentPCB;
        currentPCB.pID = id;
        currentPCB.arrivalTime = arrivalTime;
        currentPCB.cpuBurst = cpuBurst;
        currentPCB.originalBurst = cpuBurst;
        
        prequeueStorage.push_back(currentPCB);
    }

    file.close();
    return prequeueStorage;
}

std::vector<PCB> firstComeFirstServe(std::vector<PCB>& PCBs) {
    Queue fcfsQueue;
    std::vector<PCB> completedPCBs;

    float timeElapsed = 0.0; // in ms
    int currentIndex = 0;
    int pcbCount = PCBs.size();
    float computationTimeRemaining = 0.0;

    PCB nextProcess; 


    while (completedPCBs.size() < pcbCount) {
        // initial arrival time is ALWAYS 0
        // tickrate = 0.5ms

        // add items to queue based on time "arrived"
        if ((static_cast<float>(PCBs[currentIndex].arrivalTime) == timeElapsed) && (pcbCount > currentIndex)) {
            fcfsQueue.enqueue(PCBs[currentIndex]); // here's where I use my in-house queue function
            currentIndex++;
        }
        
        // check the queue each half millisecond IF no computation time is remaining (nothing is actively being processed in this case)
        if ((computationTimeRemaining == 0.0) && (fcfsQueue.isEmpty() == false)) {
            nextProcess = fcfsQueue.dequeue();

            computationTimeRemaining = nextProcess.cpuBurst;
            nextProcess.startTime = timeElapsed;
            nextProcess.completionTime = timeElapsed + nextProcess.cpuBurst;
            completedPCBs.push_back(nextProcess);
        
        }

        if (computationTimeRemaining >= 0.5) {
            computationTimeRemaining = computationTimeRemaining - 0.5;
        }
        timeElapsed = timeElapsed + 0.5;
    }
    return completedPCBs;
}

std::vector<PCB> leastRemainingTime(std::vector<PCB>& PCBs) {
    PriorityQueue lrtQueue;
    std::vector<PCB> completedPCBs;

    float timeElapsed = 0.0; // in ms
    int currentIndex = 0;
    int pcbCount = PCBs.size();
    float computationTimeRemaining = 0.0;

    PCB currentProcess; 
    bool hasRunningProcess = false;

    while (completedPCBs.size() < pcbCount) {
        while ((static_cast<float>(PCBs[currentIndex].arrivalTime) <= timeElapsed) && (currentIndex < pcbCount)) {
            // time for the preemptive part of the algorithm!
            if (hasRunningProcess && PCBs[currentIndex].cpuBurst < computationTimeRemaining) {
                // this takes the running process and puts it back into my priority queue
                timeElapsed += 0.5; // for the context switch
                currentProcess.contextCount += 1;
                currentProcess.cpuBurst = computationTimeRemaining;
                lrtQueue.enqueue(currentProcess);
                hasRunningProcess = false;
            }
            lrtQueue.enqueue(PCBs[currentIndex]);
            currentIndex++;
        }
        

        // check the queue each half millisecond IF no process is currently running
        
        if (!hasRunningProcess && !lrtQueue.isEmpty()) {
            currentProcess = lrtQueue.dequeue();
            computationTimeRemaining = currentProcess.cpuBurst;
            currentProcess.startTime = timeElapsed;
            hasRunningProcess = true;

        }

        // do 0.5ms of processing
        if (hasRunningProcess) {
            float executionTime = std::min(0.5f, computationTimeRemaining);
            computationTimeRemaining -= executionTime;
            timeElapsed += executionTime;

            // Check if process completed
            if (computationTimeRemaining <= 0.0001) { 
                currentProcess.completionTime = timeElapsed;
                completedPCBs.push_back(currentProcess);
                hasRunningProcess = false;
            }
        } else {
            // if no currently running process...
            if (currentIndex < pcbCount) {
                timeElapsed = static_cast<float>(PCBs[currentIndex].arrivalTime);
            } else {
                break; //  the input vector is fully iterated through and the queue is empty at this point
            }
        }
    }
    
    return completedPCBs;
}

std::vector<PCB> roundRobin(std::vector<PCB>& PCBs, float quantum) {
    CircularQueue rrQueue;
    std::vector<PCB> completedPCBs;

    float tickSize = 0.5; // TODO: maybe make this a global variable?

    float timeElapsed = 0.0; // in ms
    int currentIndex = 0;
    int pcbCount = PCBs.size();
    float computationTimeRemaining = 0.0;

    float changingQuantum = quantum;

    bool hasRunningProcess = false;

    while (completedPCBs.size() < pcbCount) {
        while (currentIndex < pcbCount && static_cast<float>(PCBs[currentIndex].arrivalTime) <= timeElapsed) {
        // same implementation as FCFS for initial enqueuing
            rrQueue.enqueue(PCBs[currentIndex]); // here's where I use my in-house queue function
            currentIndex++;
        }

        // time for the fun part (:|)

        //if no process is running currently AND the queue is not empty, START to process the CURRENT node for [quantum] seconds (in [tickrate] intervals)
        if (!hasRunningProcess && !rrQueue.isEmpty()) {
            if (rrQueue.currentNode == nullptr) {
                std::cerr << "ERROR: currentNode is null but queue not empty!\n";
                break;
            }
            computationTimeRemaining = rrQueue.currentNode->data.cpuBurst;
                if (rrQueue.currentNode->data.startTime < 0) {  //using a -1 sentinal
        rrQueue.currentNode->data.startTime = timeElapsed;
    }
            hasRunningProcess = true;
        }

        //if a process IS running currently, do another tick to the processing time
        if (hasRunningProcess) {
            float executionTime = std::min(0.5f, computationTimeRemaining);
            computationTimeRemaining -= executionTime;
            changingQuantum -= executionTime;
            timeElapsed += executionTime;


            //if a process's total remaining computation time becomes 0, pop a dequeue()
            if (computationTimeRemaining <= 0.0001) { 
                rrQueue.currentNode->data.completionTime = timeElapsed;
                changingQuantum = quantum;
                PCB completedProcess = rrQueue.dequeue();
                completedPCBs.push_back(completedProcess);
                hasRunningProcess = false;
            }

            //once the quantum is up (changingQuantum == 0), pop an advance() plus a context switch
            else if (changingQuantum <= 0.0001) { 
                rrQueue.currentNode->data.cpuBurst = computationTimeRemaining;
                changingQuantum = quantum;
                rrQueue.currentNode->data.contextCount += 1;
                rrQueue.advance();
                if (!rrQueue.isEmpty() && rrQueue.currentNode == nullptr) {
                    std::cerr << "ERROR: advance() broke currentNode!\n";
                }
                timeElapsed += 0.5; // for the context switch
                hasRunningProcess = false;
            }
        } else {timeElapsed += tickSize;} // if the system is idle
    }
    return completedPCBs;
}


int main() {
    
    std::string theFile = "input/t10";
    std::vector<PCB> allPCBs = inputParser(theFile);

    // TODO: fix the first two output things as I did with the third one

    std::vector<PCB> fcfsPCBs = firstComeFirstServe(allPCBs);


    std::cout << "\n***FIRST COME FIRST SERVE***\n" << std::endl;

    for (PCB element : fcfsPCBs) {
        std::cout << "Process ID: " << element.pID << " | ";
        std::cout << "Time of completion: " << element.completionTime << " | ";
        std::cout << "Waiting time: " << (element.completionTime - element.arrivalTime - element.originalBurst) << " | ";
        std::cout << "Turnaround time: " << (element.completionTime - element.arrivalTime) << " | ";
        std::cout << "Response time: " << (element.startTime - element.arrivalTime) << " | ";
        std::cout << "No. of Context Switches: " << element.contextCount << std::endl;
    }

    std::vector<PCB> lrtfPFBs = leastRemainingTime(allPCBs);


    std::cout << "\n***LEAST REMAINING TIME***\n" << std::endl;

    for (PCB element : lrtfPFBs) {
        std::cout << "Process ID: " << element.pID << " | ";
        std::cout << "Time of completion: " << element.completionTime << " | ";
        std::cout << "Waiting time: " << (element.completionTime - element.arrivalTime - element.originalBurst) << " | ";
        std::cout << "Turnaround time: " << (element.completionTime - element.arrivalTime) << " | ";
        std::cout << "Response time: " << (element.startTime - element.arrivalTime) << " | ";
        std::cout << "No. of Context Switches: " << element.contextCount << std::endl;
    }

    std::vector<PCB> roundRobinPCBs = roundRobin(allPCBs, 3.0);


    std::cout << "\n***ROUND ROBIN***\n" << std::endl;

    for (PCB element : roundRobinPCBs) {
        std::cout << "Process ID: " << element.pID << " | ";
        std::cout << "Time of completion: " << element.completionTime << " | ";
        std::cout << "Waiting time: " << (element.completionTime - element.arrivalTime - element.originalBurst) << " | ";
        std::cout << "Turnaround time: " << (element.completionTime - element.arrivalTime) << " | ";
        std::cout << "Response time: " << (element.startTime - element.arrivalTime) << " | ";
        std::cout << "No. of Context Switches: " << element.contextCount << std::endl;
    }
    return 0;
    
}
