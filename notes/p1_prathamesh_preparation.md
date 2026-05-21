# P1 Preparation Notes — Prathamesh

## Your role
You handled **student records** using a BST/AVL tree and **room inventory** using a linked list per room type.

## What you did in `main.cpp`
- `Student` structure for all student data.
- `AVLTree` for storing students by CGPA in balanced form.
- `Room`, `RoomList`, and `RoomInventory` for rooms and availability.
- Room insertion and allocation helpers:
  - `addRoom()`
  - `allocateFromType()`
  - `allocateAny()`
  - `allocateTwoInSameRoom()`
  - `utilization()`

## How to present it
Say that your part makes the system **organized and fast**:
- AVL tree keeps student lookup/order balanced.
- Linked list keeps room types separated and easy to manage.
- The inventory layer supports allocation without mixing room categories.

## Viva points to prepare
1. Why AVL instead of normal BST?
2. Why linked list for room inventory?
3. What is the time complexity of insert/search in AVL?
4. How does `allocateAny()` check preferences?
5. How is room utilization calculated?

## Short answers
- **AVL tree**: a self-balancing BST that avoids skewed height.
- **Linked list**: simple structure for room-type-wise room tracking.
- **Utilization**: allocated capacity divided by total capacity.

## Good demo line
“My module stores students in a balanced tree and rooms in type-wise linked lists, so allocation stays fast and structured.”

