# Role Division for main.cpp

| Member | Role (as assigned) | main.cpp ownership |
| --- | --- | --- |
| **Prathamesh (P1)** | Student records (BST) + Room inventory (Linked list per room type) | `Student` model, `AVLTree` (insert/inorder), `Room`, `RoomList`, `RoomInventory` (addRoom, allocateFromType/Any, utilization) |
| **Prince (P2)** | Waitlist queue (fair rotation) + Swap stack (undo) + Conflict detection | `WaitEntry`, `WaitCompare`, `waitlist` priority queue, `fairnessQueue` rotation (`addToFairnessQueue`, `addToWaitlist`, `processWaitlistOnce`, `processFairnessQueue`), `SwapRecord`, `swapStack`, `undoLastSwap`, compatibility map + `addCompatibility`, `isCompatible`, `isCompatibleWithRoom` |
| **Sneha (P3)** | Allocation scoring (weighted greedy) + No-show prediction (DP) + Sorting | `computeScoreAndNoShow`, `predictNoShow` (DP), `tryAllocateStudent`, allocation sorting inside `allocateCycle`, special-needs priority logic |
| **Swaraj (P4)** | Compatibility graph (DFS swap chains) + Reports + Integration | `SwapGraph` + `detectSwapChains`/`executeSwapChain`, `report`, `NcursesUI` + `main()` (menu-driven TUI integration) |



# GO TO "notes" FOLDER TO FIND YOUR SPECIFIC PREPARATION NOTES AND VIVA NOTES. (ALSO DO DELETE THIS SENTENCE TT.)
