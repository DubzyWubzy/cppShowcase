
#include <iostream>

#include <fstream>
#include <string>

#include <utility> // for the std::pair
#include <vector>

#include <algorithm> //for std::find

#include <iomanip> // for std::fixed and std::setprecision



// we aren't gonna return an array; an empty one will be passed thru here as an argument and filled
std::vector<int> vectorizer(std::string fileName) {
    std::string line;
    std::vector<int> pageRefs;

    std::ifstream inputFile(fileName);

    while (std::getline(inputFile, line)) {
        pageRefs.push_back(std::stoi(line));
    }
    return pageRefs;
}

// struct FOR the helper function
struct FindResult {
    std::pair<int, int> data;
    int index;
};

// helper function
FindResult finderHelper(std::vector<std::pair<int, int>> pagePairVector, int currentPageNum) {
    auto it = std::find_if(pagePairVector.begin(), pagePairVector.end(), 
        [currentPageNum](const auto& pair) { 
            return pair.first == currentPageNum; 
        });

    if (it != pagePairVector.end()) {
        int index = std::distance(pagePairVector.begin(), it);
        return {*it, index};
    } else {
        return {{-1, -1}, -1};
    }
}

FindResult findExtreme(std::vector<std::pair<int, int>> pagePairVector, bool findMax) {

    if (findMax) {
        auto it = std::max_element(pagePairVector.begin(), pagePairVector.end(),
            [](const auto& a, const auto& b) {
                return a.second < b.second;
            });
        int index = std::distance(pagePairVector.begin(), it);
        return {*it, index};
    } else {
        auto it = std::min_element(pagePairVector.begin(), pagePairVector.end(),
            [](const auto& a, const auto& b) {
                return a.second < b.second;
            });
        int index = std::distance(pagePairVector.begin(), it);
        return {*it, index};
    }

}

// let's knock out FIFO
std::vector<std::pair<int, int>> FIFO(int memorySize, std::vector<int> pageRefs)
{
    // std::pair<int, int>

    // declare array of [memorySize] amount of slots
    std::pair<int, int> currentPagePair;
    std::vector<std::pair<int, int>> pagePairVector(memorySize, {-1, -1}); //128, 256, 512, or 1024 frames

    int currentArrayIdx = 0;

    int pageFaultCount = 0;
    int currentPageNum;
    bool partB = false;

    // this here is a different vector to store page fault rates at different points
    std::vector<float> faultRateVector;

    for (int currentReferenceIdx = 0; static_cast<size_t>(currentReferenceIdx) < pageRefs.size(); currentReferenceIdx++) {
        currentPageNum = pageRefs[currentReferenceIdx];
        
        FindResult found = finderHelper(pagePairVector, currentPageNum);

        if (found.index == -1) { // if it's not found in the array, add it
            currentPagePair.first = currentPageNum;
            currentPagePair.second = currentReferenceIdx;

            if (!partB) {
                pagePairVector[currentArrayIdx] = currentPagePair;
                currentArrayIdx++; // once this reaches memorysize, we switch to part B of the plan
            } else {
                FindResult pairToReplace = findExtreme(pagePairVector, false);
                pagePairVector[pairToReplace.index] = currentPagePair;
            }

            if (currentArrayIdx == memorySize && !partB) {partB = true;}

            pageFaultCount++;
        }

        // update page fault rates (hard coded to intervals every 2000 cycles)
        
        if ((1 + currentReferenceIdx) % 2000 == 0) {

            faultRateVector.push_back(static_cast<float>(pageFaultCount)/currentReferenceIdx);
        }
    }

    std::cout << std::setw(8) << "FIFO";
    std::cout << std::setw(8) << pageFaultCount;
    for (float item : faultRateVector) {
        std::cout << std::fixed << std::setprecision(3) << std::setw(6) << item;
    }
    return pagePairVector;
}

std::vector<std::pair<int, int>> LRU(int memorySize, std::vector<int> pageRefs)
{
    // std::pair<int, int>

    // declare array of [memorySize] amount of slots
    std::pair<int, int> currentPagePair;
    std::vector<std::pair<int, int>> pagePairVector(memorySize, {-1, -1}); //128, 256, 512, or 1024 frames

    int currentArrayIdx = 0;

    int pageFaultCount = 0;
    
    int currentPageNum;

    bool partB = false;

    std::vector<float> faultRateVector;

    for (int currentReferenceIdx = 0; static_cast<size_t>(currentReferenceIdx) < pageRefs.size(); currentReferenceIdx++) {
        currentPageNum = pageRefs[currentReferenceIdx];
        
        FindResult found = finderHelper(pagePairVector, currentPageNum);

        if (found.index == -1) { // if it's not found in the array, add it
            currentPagePair.first = currentPageNum;
            currentPagePair.second = currentReferenceIdx;

            if (!partB) {
                pagePairVector[currentArrayIdx] = currentPagePair;
                currentArrayIdx++; // once this reaches memorysize, we switch to part B of the plan
            } else {
                FindResult pairToReplace = findExtreme(pagePairVector, false);
                pagePairVector[pairToReplace.index] = currentPagePair;
            }

            if (currentArrayIdx == memorySize && !partB) {partB = true;}
            pageFaultCount++;
        } else {
            pagePairVector[found.index].second = currentReferenceIdx;
        }
        if ((1 + currentReferenceIdx) % 2000 == 0) {
            faultRateVector.push_back(static_cast<float>(pageFaultCount)/currentReferenceIdx);
        }
    }

    std::cout << std::setw(8) << "LRU";
    std::cout << std::setw(8) << pageFaultCount;
    for (float item : faultRateVector) {
        std::cout << std::fixed << std::setprecision(3) << std::setw(6) << item;
    }
    return pagePairVector;
}

std::vector<std::pair<int, int>> OPT(int memorySize, std::vector<int> pageRefs)
{
    // std::pair<int, int>
    // declare array of [memorySize] amount of slots
    std::pair<int, int> currentPagePair;
    std::vector<std::pair<int, int>> pagePairVector(memorySize, {-1, -1}); //128, 256, 512, or 1024 frames
    int currentArrayIdx = 0;
    int pageFaultCount = 0;
    
    int currentPageNum;
    bool partB = false;

    std::vector<float> faultRateVector;
    for (int currentReferenceIdx = 0; static_cast<size_t>(currentReferenceIdx) < pageRefs.size(); currentReferenceIdx++) {
        currentPageNum = pageRefs[currentReferenceIdx];
        
        FindResult found = finderHelper(pagePairVector, currentPageNum);
        if (found.index == -1) { // if it's not found in the array, add it
            currentPagePair.first = currentPageNum;
            // the second piece of information is the location where this page # is NEXT found...
            // ...we'll need to look ahead in time it seems
            currentPagePair.second = 100000;  // Default: won't appear again
            for (int nextAppearence = currentReferenceIdx + 1; static_cast<size_t>(nextAppearence) < pageRefs.size(); nextAppearence++) {
                if (pageRefs[nextAppearence] == currentPageNum) {
                    currentPagePair.second = nextAppearence;
                    break;
                }
            }
            if (!partB) {
                pagePairVector[currentArrayIdx] = currentPagePair;
                currentArrayIdx++; // once this reaches memorysize, we switch to part B of the plan
            } else {
                FindResult pairToReplace = findExtreme(pagePairVector, true); // the true here means we're finding the MAX .second value as opposed to the min
                pagePairVector[pairToReplace.index] = currentPagePair;
            }
            if (currentArrayIdx == memorySize && !partB) {partB = true;}
            pageFaultCount++;
        } else {
            // Update the next occurrence time for this page
            pagePairVector[found.index].second = 100000;
            for (int nextAppearence = currentReferenceIdx + 1; static_cast<size_t>(nextAppearence) < pageRefs.size(); nextAppearence++) {
                if (pageRefs[nextAppearence] == currentPageNum) {
                    pagePairVector[found.index].second = nextAppearence;
                    break;
                }
            }
        }
        if ((1 + currentReferenceIdx) % 2000 == 0) {
            faultRateVector.push_back(static_cast<float>(pageFaultCount)/currentReferenceIdx);
        }
    }
    std::cout << std::setw(8) << "OPT";
    std::cout << std::setw(8) << pageFaultCount;
    for (float item : faultRateVector) {
        std::cout << std::fixed << std::setprecision(3) << std::setw(6) << item;
    }
    return pagePairVector;
}

int main(int argc, char *argv[])
{
    if (argc < 3) {
        std::cerr << "Usage: ./main [filename/filepath] [memory frame count]" << std::endl;
        return 1;
    }

    std::string filePath = argv[1];
    int frameCount = std::stoi(argv[2]);
    

    std::vector<int> pageRefs = vectorizer(filePath);
    // we would need to use some sort of dictionary, key/value pairs
    // not a map structure, we need it to be indexed (or at least rigid)
    // why not fixed-size arrays of structs?

    // EDIT: struct = PAIR, we will be using PAIR

    // this struct will have two things: the page # and another piece of information
    // which will vary based on the algorithm used

    std::cout << "\nWith a memory frame size of " << frameCount << ":" << std::endl;
    std::cout << "**********************************************" << std::endl;
    std::cout << std::setw(8) << "Algo";
    std::cout << std::setw(8) << "Faults";
    std::cout << std::setw(30) << "Page Fault Rates" << std::endl;
    std::cout << "                "; //it's scuffed, but it works
    for (int i =  0; i < 5; i++) {
        
        std::cout << std::fixed << std::setprecision(3) << std::setw(6) << 2000 * (i + 1);
    }
    std::cout << std::endl;
    std::cout << "----------------------------------------------" << std::endl;

    // FIFO: index/time of use (swap if it's the lowest)
    std::vector<std::pair<int, int>> FIFOtest = FIFO(frameCount, pageRefs);
    std::cout << std::endl;

    // LRU: again index/time of arrival, we swap if (currentTime - timeOfUse) is the highest
    std::vector<std::pair<int, int>> LRUtest = LRU(frameCount, pageRefs);
    std::cout << std::endl;

    // OPT will be the time/index when the page will be used next, the highest number [this one's gonna be fun]
    std::vector<std::pair<int, int>> OPTtest = OPT(frameCount, pageRefs);
    std::cout << "\n" << std::endl;
    
 
    return 0;
}