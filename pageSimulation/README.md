
Zachary White  
Operating Systems  
Lab 3

## Usage: ./main \[filename/filepath] \[memory frame count]

<img src="graph/128.png" alt="128 frame size" width="500">
<img src="graph/256.png" alt="256 frame size" width="500">
<img src="graph/512.png" alt="512 frame size" width="500">
<img src="graph/1024.png" alt="1024 frame size" width="500">

In general, FCFS and LRU were incredibly on-par with each other, with OPT paging predictably being the most efficient method.

With lower frame sizes, the page fault rate for FCFS and LRU barely changed at all as more page references came in,
 but the OPT algorithm was showing some improvement over time, compounding its already strong initial lead over both FCFS and LRU. Higher frame sizes, on 
 the other hand, gave FCFS and LRU time to decrease its page fault rate as more page fault references came in. Even in this case, however, OPT managed to get below a 50 percent
 page fault rate at the end of the 1024 frame size test, demonstrating how much more efficient this algorithm is compared to the other two. 

Unfortunately, however, OPT requires PERFECT foresight of which page references will be requested, something not possible in the real world.
