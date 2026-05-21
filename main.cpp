#include <algorithm>
#include <cstring>
#include <deque>
#include <iomanip>
#include <iostream>
#include <queue>
#include <sstream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <ncurses.h>

using namespace std;

enum class RoomType { SINGLE = 1, DOUBLE = 2, TRIPLE = 3 };

string roomTypeToString(RoomType type) {
    switch (type) {
        case RoomType::SINGLE: return "Single";
        case RoomType::DOUBLE: return "Double";
        case RoomType::TRIPLE: return "Triple";
    }
    return "Unknown";
}

RoomType roomTypeFromInt(int v) {
    if (v == 1) return RoomType::SINGLE;
    if (v == 2) return RoomType::DOUBLE;
    return RoomType::TRIPLE;
}

struct Student {
    int id{};
    string name;
    double cgpa{};
    int seniority{};
    bool specialNeeds{};
    int distanceKm{};
    int familyBackground{};
    int prevNoShow{};
    vector<RoomType> preferences;
    int fairnessScore{0};
    int waitTime{0};
    double allocationScore{0.0};
    double noShowProb{0.0};
    bool allocated{false};
    string roomId;
    int roommateId{-1};
    bool wantsRoommate{false};
};

struct Room {
    string id;
    RoomType type;
    int capacity{1};
    vector<int> occupants;
};

class RoomList {
public:
    struct Node {
        string roomId;
        Node* next{nullptr};
        explicit Node(const string& id) : roomId(id) {}
    };

    RoomList() = default;
    ~RoomList() { clear(); }

    void pushBack(const string& id) {
        if (inList.count(id)) return;
        Node* node = new Node(id);
        if (!head) {
            head = tail = node;
        } else {
            tail->next = node;
            tail = node;
        }
        inList.insert(id);
    }

    void remove(const string& id) {
        if (!head || !inList.count(id)) return;
        Node* prev = nullptr;
        Node* cur = head;
        while (cur) {
            if (cur->roomId == id) {
                if (prev) prev->next = cur->next;
                else head = cur->next;
                if (cur == tail) tail = prev;
                delete cur;
                inList.erase(id);
                return;
            }
            prev = cur;
            cur = cur->next;
        }
    }

    bool contains(const string& id) const { return inList.count(id) > 0; }
    Node* getHead() const { return head; }

    void clear() {
        Node* cur = head;
        while (cur) {
            Node* next = cur->next;
            delete cur;
            cur = next;
        }
        head = tail = nullptr;
        inList.clear();
    }

private:
    Node* head{nullptr};
    Node* tail{nullptr};
    unordered_set<string> inList;
};

struct EnumHash {
    size_t operator()(RoomType t) const noexcept {
        return static_cast<size_t>(t);
    }
};

class RoomInventory {
public:
    bool hasRoom(const string& id) const {
        return rooms.find(id) != rooms.end();
    }

    bool hasOccupant(const string& roomId, int studentId) const {
        auto it = rooms.find(roomId);
        if (it == rooms.end()) return false;
        const Room& room = it->second;
        return find(room.occupants.begin(), room.occupants.end(), studentId) != room.occupants.end();
    }

    void addRoom(const string& id, RoomType type, int capacity) {
        Room room;
        room.id = id;
        room.type = type;
        room.capacity = max(1, capacity);
        rooms[id] = room;
        available[type].pushBack(id);
    }

    bool allocateFromType(RoomType type, int studentId, string& roomIdOut) {
        RoomList& list = available[type];
        RoomList::Node* cur = list.getHead();
        while (cur) {
            Room& room = rooms[cur->roomId];
            if (static_cast<int>(room.occupants.size()) < room.capacity) {
                room.occupants.push_back(studentId);
                roomIdOut = room.id;
                if (static_cast<int>(room.occupants.size()) >= room.capacity) {
                    list.remove(room.id);
                }
                return true;
            } else {
                list.remove(room.id);
                cur = list.getHead();
                continue;
            }
            cur = cur->next;
        }
        return false;
    }

    bool allocateAny(const vector<RoomType>& prefs, int studentId, string& roomIdOut) {
        for (RoomType type : prefs) {
            if (allocateFromType(type, studentId, roomIdOut)) {
                return true;
            }
        }
        return false;
    }

    bool allocateTwoInSameRoom(RoomType type, int studentA, int studentB, string& roomIdOut) {
        RoomList& list = available[type];
        RoomList::Node* cur = list.getHead();
        while (cur) {
            Room& room = rooms[cur->roomId];
            int freeSpots = room.capacity - static_cast<int>(room.occupants.size());
            if (freeSpots >= 2) {
                room.occupants.push_back(studentA);
                room.occupants.push_back(studentB);
                roomIdOut = room.id;
                if (static_cast<int>(room.occupants.size()) >= room.capacity) {
                    list.remove(room.id);
                }
                return true;
            }
            cur = cur->next;
        }
        return false;
    }

    bool replaceOccupant(const string& roomId, int oldId, int newId) {
        auto it = rooms.find(roomId);
        if (it == rooms.end()) return false;
        Room& room = it->second;
        for (int& occ : room.occupants) {
            if (occ == oldId) {
                occ = newId;
                return true;
            }
        }
        return false;
    }

    bool roomHasSpace(const string& roomId) const {
        auto it = rooms.find(roomId);
        if (it == rooms.end()) return false;
        const Room& room = it->second;
        return static_cast<int>(room.occupants.size()) < room.capacity;
    }

    const Room* getRoom(const string& roomId) const {
        auto it = rooms.find(roomId);
        if (it == rooms.end()) return nullptr;
        return &it->second;
    }

    double utilization() const {
        int used = 0;
        int total = 0;
        for (const auto& kv : rooms) {
            total += kv.second.capacity;
            used += static_cast<int>(kv.second.occupants.size());
        }
        if (total == 0) return 0.0;
        return static_cast<double>(used) / static_cast<double>(total);
    }

    void ensureListed(RoomType type, const string& roomId) {
        RoomList& list = available[type];
        if (!list.contains(roomId)) list.pushBack(roomId);
    }

private:
    unordered_map<string, Room> rooms;
    unordered_map<RoomType, RoomList, EnumHash> available;
};

class AVLTree {
public:
    struct Node {
        Student* student;
        Node* left;
        Node* right;
        int height;
        explicit Node(Student* s)
            : student(s), left(nullptr), right(nullptr), height(1) {}
    };

    ~AVLTree() { clear(root); }

    void insert(Student* student) { root = insert(root, student); }

    void inorder(vector<Student*>& result) const { inorder(root, result); }

private:
    Node* root{nullptr};

    int height(Node* node) const { return node ? node->height : 0; }

    int balance(Node* node) const { return node ? height(node->left) - height(node->right) : 0; }

    Node* rotateRight(Node* y) {
        Node* x = y->left;
        Node* t2 = x->right;
        x->right = y;
        y->left = t2;
        y->height = max(height(y->left), height(y->right)) + 1;
        x->height = max(height(x->left), height(x->right)) + 1;
        return x;
    }

    Node* rotateLeft(Node* x) {
        Node* y = x->right;
        Node* t2 = y->left;
        y->left = x;
        x->right = t2;
        x->height = max(height(x->left), height(x->right)) + 1;
        y->height = max(height(y->left), height(y->right)) + 1;
        return y;
    }

    bool less(Student* a, Student* b) const {
        if (a->cgpa != b->cgpa) return a->cgpa < b->cgpa;
        return a->id < b->id;
    }

    Node* insert(Node* node, Student* student) {
        if (!node) return new Node(student);
        if (less(student, node->student)) node->left = insert(node->left, student);
        else node->right = insert(node->right, student);

        node->height = 1 + max(height(node->left), height(node->right));
        int bf = balance(node);

        if (bf > 1 && less(student, node->left->student)) return rotateRight(node);
        if (bf < -1 && !less(student, node->right->student)) return rotateLeft(node);
        if (bf > 1 && !less(student, node->left->student)) {
            node->left = rotateLeft(node->left);
            return rotateRight(node);
        }
        if (bf < -1 && less(student, node->right->student)) {
            node->right = rotateRight(node->right);
            return rotateLeft(node);
        }
        return node;
    }

    void inorder(Node* node, vector<Student*>& result) const {
        if (!node) return;
        inorder(node->left, result);
        result.push_back(node->student);
        inorder(node->right, result);
    }

    void clear(Node* node) {
        if (!node) return;
        clear(node->left);
        clear(node->right);
        delete node;
    }
};

struct WaitEntry {
    int id;
    int waitTime;
    int fairnessScore;
};

struct WaitCompare {
    bool operator()(const WaitEntry& a, const WaitEntry& b) const {
        if (a.waitTime != b.waitTime) return a.waitTime < b.waitTime;
        return a.fairnessScore < b.fairnessScore;
    }
};

class SwapGraph {
public:
    void addEdge(int from, int to) { adj[from].push_back(to); }

    void removeEdge(int from, int to) {
        auto it = adj.find(from);
        if (it == adj.end()) return;
        auto& edges = it->second;
        edges.erase(remove(edges.begin(), edges.end(), to), edges.end());
        if (edges.empty()) adj.erase(it);
    }

    vector<int> findFirstCycle() const {
        unordered_map<int, int> color;
        vector<int> path;
        unordered_map<int, int> indexInPath;
        for (const auto& kv : adj) {
            int node = kv.first;
            if (color[node] == 0) {
                vector<int> cycle;
                if (dfs(node, color, path, indexInPath, cycle)) return cycle;
            }
        }
        return {};
    }

private:
    unordered_map<int, vector<int>> adj;

    bool dfs(int u, unordered_map<int, int>& color, vector<int>& path,
             unordered_map<int, int>& indexInPath, vector<int>& cycle) const {
        color[u] = 1;
        indexInPath[u] = static_cast<int>(path.size());
        path.push_back(u);
        auto it = adj.find(u);
        if (it != adj.end()) {
            for (int v : it->second) {
                if (color[v] == 0) {
                    if (dfs(v, color, path, indexInPath, cycle)) return true;
                } else if (color[v] == 1) {
                    int startIdx = indexInPath[v];
                    cycle.assign(path.begin() + startIdx, path.end());
                    return true;
                }
            }
        }
        color[u] = 2;
        indexInPath.erase(u);
        path.pop_back();
        return false;
    }
};

struct SwapRecord {
    vector<pair<int, string>> before;
    vector<pair<int, string>> after;
};

class HostelSystem {
public:
    string addRoom(const string& id, RoomType type, int cap) {
        if (id.empty()) return "Room ID cannot be empty.";
        if (inventory.hasRoom(id)) return "Room already exists.";
        inventory.addRoom(id, type, cap);
        return "Room added.";
    }

    string addStudent(const Student& student) {
        if (student.id <= 0) return "Invalid student ID.";
        if (students.count(student.id)) return "Student already exists.";
        if (student.name.empty()) return "Student name required.";
        Student s = student;
        s.wantsRoommate = (s.roommateId != -1);
        students[s.id] = s;
        studentTree.insert(&students[s.id]);
        return "Student added.";
    }

    string addCompatibility(int a, int b, bool compatibleFlag) {
        if (!students.count(a) || !students.count(b)) return "Invalid student IDs.";
        compatibility[a][b] = compatibleFlag;
        compatibility[b][a] = compatibleFlag;
        return "Compatibility updated.";
    }

    string addSwapRequest(int from, int to) {
        if (!students.count(from) || !students.count(to)) {
            return "Invalid student IDs.";
        }
        if (!isCompatible(from, to)) {
            return "Swap request rejected (compatibility conflict).";
        }
        swapGraph.addEdge(from, to);
        return "Swap request added.";
    }

    string allocateCycle() {
        attemptRoommatePairs();
        processFairnessQueue();

        vector<Student*> pending;
        for (auto& kv : students) {
            Student& s = kv.second;
            if (!s.allocated && !inFairnessQueue.count(s.id)) {
                computeScoreAndNoShow(s);
                pending.push_back(&s);
            }
        }

        sort(pending.begin(), pending.end(), [](const Student* a, const Student* b) {
            if (a->allocationScore != b->allocationScore) return a->allocationScore > b->allocationScore;
            int prefA = a->preferences.empty() ? 99 : static_cast<int>(a->preferences[0]);
            int prefB = b->preferences.empty() ? 99 : static_cast<int>(b->preferences[0]);
            if (prefA != prefB) return prefA < prefB;
            return a->seniority > b->seniority;
        });

        for (Student* s : pending) {
            if (tryAllocateStudent(*s)) continue;
            addToWaitlist(*s);
        }

        return "Allocation cycle complete.";
    }

    string processWaitlistOnce() {
        if (waitlist.empty()) {
            return "Waitlist empty.";
        }
        while (!waitlist.empty()) {
            WaitEntry entry = waitlist.top();
            waitlist.pop();
            if (!students.count(entry.id)) continue;
            Student& s = students[entry.id];
            if (s.allocated) continue;
            if (entry.waitTime != s.waitTime || entry.fairnessScore != s.fairnessScore) continue;
            if (tryAllocateStudent(s)) {
                inWaitlist.erase(s.id);
                ostringstream out;
                out << "Allocated from waitlist: " << s.id << " -> " << s.roomId;
                return out.str();
            } else {
                s.waitTime++;
                s.fairnessScore++;
                waitlist.push({s.id, s.waitTime, s.fairnessScore});
                addToFairnessQueue(s.id);
                ostringstream out;
                out << "Still waiting: " << s.id;
                return out.str();
            }
        }
        return "No valid waitlist entries.";
    }

    string detectSwapChains() {
        vector<int> cycle = swapGraph.findFirstCycle();
        if (cycle.empty()) {
            return "No swap chains detected.";
        }
        ostringstream out;
        out << "Swap chain detected: ";
        for (size_t i = 0; i < cycle.size(); ++i) {
            out << cycle[i] << (i + 1 == cycle.size() ? "" : " -> ");
        }
        if (executeSwapChain(cycle)) {
            for (size_t i = 0; i < cycle.size(); ++i) {
                int from = cycle[i];
                int to = cycle[(i + 1) % cycle.size()];
                swapGraph.removeEdge(from, to);
            }
            out << "\nSwap chain executed.";
        } else {
            out << "\nSwap chain failed due to conflicts.";
        }
        return out.str();
    }

    string undoLastSwap() {
        if (swapStack.empty()) {
            return "No swap to undo.";
        }
        const SwapRecord& rec = swapStack.back();
        if (rec.before.size() != rec.after.size() || rec.before.empty()) {
            return "Undo failed: invalid swap record.";
        }

        size_t n = rec.before.size();
        for (size_t i = 0; i < n; ++i) {
            int id = rec.before[i].first;
            const string& currentRoom = rec.after[i].second;
            if (!students.count(id) || !inventory.hasOccupant(currentRoom, id)) {
                return "Undo failed: room state changed.";
            }
        }

        for (size_t i = 0; i < n; ++i) {
            int id = rec.before[i].first;
            int restoreId = rec.before[(i + 1) % n].first;
            const string& currentRoom = rec.after[i].second;
            const string& originalRoom = rec.before[i].second;
            if (!inventory.replaceOccupant(currentRoom, id, restoreId)) {
                return "Undo failed: room state changed.";
            }
            students[id].roomId = originalRoom;
        }

        swapStack.pop_back();
        return "Last swap undone.";
    }

    string report() const {
        int allocatedCount = 0;
        double totalNoShow = 0.0;
        for (const auto& kv : students) {
            if (kv.second.allocated) {
                allocatedCount++;
                totalNoShow += kv.second.noShowProb;
            }
        }
        double avgNoShow = allocatedCount ? totalNoShow / allocatedCount : 0.0;
        ostringstream out;
        out << "Report:\n";
        out << "Allocated students: " << allocatedCount << "\n";
        out << "Waitlist size: " << inWaitlist.size() << "\n";
        out << "Fairness queue size: " << inFairnessQueue.size() << "\n";
        out << "Hostel utilization: " << fixed << setprecision(2) << inventory.utilization() * 100 << "%\n";
        out << "Average no-show probability: " << fixed << setprecision(2) << avgNoShow * 100 << "%\n";
        out << "Custom features: roommate pairing + analytics report\n";
        return out.str();
    }

    string listStudentsByCgpa() const {
        vector<Student*> list;
        studentTree.inorder(list);
        ostringstream out;
        out << "Students sorted by CGPA (BST/AVL):\n";
        for (const Student* s : list) {
            out << s->id << " | " << s->name << " | CGPA " << s->cgpa
                << " | Seniority " << s->seniority << "\n";
        }
        return out.str();
    }

    string loadSampleData() {
        if (!inventory.hasRoom("S-101")) inventory.addRoom("S-101", RoomType::SINGLE, 1);
        if (!inventory.hasRoom("D-201")) inventory.addRoom("D-201", RoomType::DOUBLE, 2);
        if (!inventory.hasRoom("D-202")) inventory.addRoom("D-202", RoomType::DOUBLE, 2);
        if (!inventory.hasRoom("T-301")) inventory.addRoom("T-301", RoomType::TRIPLE, 3);

        addSampleStudent(1, "Asha", 9.1, 3, true, 4, 0, 0, {RoomType::SINGLE, RoomType::DOUBLE}, -1);
        addSampleStudent(2, "Bharat", 8.2, 2, false, 18, 1, 1, {RoomType::DOUBLE, RoomType::TRIPLE}, 3);
        addSampleStudent(3, "Chetan", 8.0, 2, false, 20, 2, 0, {RoomType::DOUBLE, RoomType::TRIPLE}, 2);
        addSampleStudent(4, "Diya", 9.5, 4, false, 6, 0, 0, {RoomType::SINGLE, RoomType::DOUBLE}, -1);
        compatibility[2][3] = compatibility[3][2] = true;
        return "Sample data loaded.";
    }

private:
    unordered_map<int, Student> students;
    AVLTree studentTree;
    RoomInventory inventory;
    deque<int> fairnessQueue;
    unordered_set<int> inFairnessQueue;
    priority_queue<WaitEntry, vector<WaitEntry>, WaitCompare> waitlist;
    unordered_set<int> inWaitlist;
    unordered_map<int, unordered_map<int, bool>> compatibility;
    SwapGraph swapGraph;
    vector<SwapRecord> swapStack;

    void addSampleStudent(int id, const string& name, double cgpa, int seniority, bool specialNeeds,
                          int distance, int family, int prevNoShow, const vector<RoomType>& prefs,
                          int roommateId) {
        if (students.count(id)) return;
        Student s;
        s.id = id;
        s.name = name;
        s.cgpa = cgpa;
        s.seniority = seniority;
        s.specialNeeds = specialNeeds;
        s.distanceKm = distance;
        s.familyBackground = family;
        s.prevNoShow = prevNoShow;
        s.preferences = prefs;
        s.roommateId = roommateId;
        s.wantsRoommate = (roommateId != -1);
        students[s.id] = s;
        studentTree.insert(&students[s.id]);
    }

    bool isCompatible(int a, int b) const {
        auto it = compatibility.find(a);
        if (it == compatibility.end()) return true;
        auto jt = it->second.find(b);
        if (jt == it->second.end()) return true;
        return jt->second;
    }

    void computeScoreAndNoShow(Student& s) {
        double baseScore = s.cgpa * max(1, s.seniority);
        if (s.specialNeeds) baseScore += 5.0;
        s.allocationScore = baseScore;
        s.noShowProb = predictNoShow(s);
    }

    double predictNoShow(const Student& s) const {
        double pDistance = (s.distanceKm <= 5) ? 0.10 : (s.distanceKm <= 15) ? 0.20 : (s.distanceKm <= 30) ? 0.35 : 0.50;
        double pFamily = (s.familyBackground == 0) ? 0.10 : (s.familyBackground == 1) ? 0.20 : 0.30;
        double pPattern = (s.prevNoShow == 0) ? 0.05 : (s.prevNoShow == 1) ? 0.25 : 0.45;

        vector<double> probs = {pDistance, pFamily, pPattern};
        vector<double> dp(probs.size() + 1, 0.0);
        dp[0] = 1.0;
        for (double p : probs) {
            vector<double> next(dp.size(), 0.0);
            for (size_t k = 0; k < dp.size(); ++k) {
                next[k] += dp[k] * (1.0 - p);
                if (k + 1 < dp.size()) next[k + 1] += dp[k] * p;
            }
            dp.swap(next);
        }
        double probNoShow = 0.0;
        for (size_t k = 2; k < dp.size(); ++k) probNoShow += dp[k];
        return probNoShow;
    }

    bool tryAllocateStudent(Student& s) {
        if (s.allocated) return true;
        computeScoreAndNoShow(s);
        if (s.noShowProb > 0.60 && !s.specialNeeds) {
            return false;
        }

        vector<RoomType> prefs = s.preferences;
        if (s.specialNeeds) {
            if (prefs.empty() || prefs[0] != RoomType::SINGLE) {
                prefs.insert(prefs.begin(), RoomType::SINGLE);
            }
        }

        string roomId;
        if (inventory.allocateAny(prefs, s.id, roomId)) {
            s.allocated = true;
            s.roomId = roomId;
            removeFromQueues(s.id);
            return true;
        }
        return false;
    }

    void addToFairnessQueue(int id) {
        if (!inFairnessQueue.count(id)) {
            fairnessQueue.push_back(id);
            inFairnessQueue.insert(id);
        }
    }

    void addToWaitlist(Student& s) {
        s.waitTime++;
        s.fairnessScore++;
        if (!inWaitlist.count(s.id)) {
            waitlist.push({s.id, s.waitTime, s.fairnessScore});
            inWaitlist.insert(s.id);
        } else {
            waitlist.push({s.id, s.waitTime, s.fairnessScore});
        }
        addToFairnessQueue(s.id);
    }

    void removeFromQueues(int id) {
        inFairnessQueue.erase(id);
        inWaitlist.erase(id);
    }

    void processFairnessQueue() {
        size_t size = fairnessQueue.size();
        for (size_t i = 0; i < size; ++i) {
            int id = fairnessQueue.front();
            fairnessQueue.pop_front();
            if (!students.count(id)) continue;
            Student& s = students[id];
            if (s.allocated) {
                inFairnessQueue.erase(id);
                continue;
            }
            if (tryAllocateStudent(s)) {
                inFairnessQueue.erase(id);
            } else {
                s.waitTime++;
                s.fairnessScore++;
                fairnessQueue.push_back(id);
                inFairnessQueue.insert(id);
                waitlist.push({id, s.waitTime, s.fairnessScore});
                inWaitlist.insert(id);
            }
        }
    }

    void attemptRoommatePairs() {
        unordered_set<int> processed;
        for (auto& kv : students) {
            Student& s = kv.second;
            if (s.allocated || !s.wantsRoommate || processed.count(s.id)) continue;
            if (!students.count(s.roommateId)) continue;
            Student& r = students[s.roommateId];
            if (r.allocated || !isCompatible(s.id, r.id)) continue;
            string roomId;
            if (inventory.allocateTwoInSameRoom(RoomType::DOUBLE, s.id, r.id, roomId)) {
                s.allocated = true;
                r.allocated = true;
                s.roomId = roomId;
                r.roomId = roomId;
                removeFromQueues(s.id);
                removeFromQueues(r.id);
                processed.insert(s.id);
                processed.insert(r.id);
            }
        }
    }

    bool isCompatibleWithRoom(int studentId, const string& roomId) const {
        const Room* room = inventory.getRoom(roomId);
        if (!room) return false;
        for (int occ : room->occupants) {
            if (occ == studentId) continue;
            if (!isCompatible(studentId, occ)) return false;
        }
        return true;
    }

    bool executeSwapChain(const vector<int>& cycle) {
        for (size_t i = 0; i < cycle.size(); ++i) {
            int studentId = cycle[i];
            int targetId = cycle[(i + 1) % cycle.size()];
            if (!students.count(studentId) || !students.count(targetId)) return false;
            if (!students[studentId].allocated || !students[targetId].allocated) return false;
            const string& targetRoom = students[targetId].roomId;
            if (!isCompatibleWithRoom(studentId, targetRoom)) return false;
        }

        SwapRecord rec;
        unordered_map<int, string> oldRoom;
        unordered_set<string> roomSet;
        for (int id : cycle) {
            rec.before.push_back({id, students[id].roomId});
            oldRoom[id] = students[id].roomId;
            if (!roomSet.insert(oldRoom[id]).second) return false;
        }

        for (size_t i = 0; i < cycle.size(); ++i) {
            int id = cycle[i];
            int nextId = cycle[(i + 1) % cycle.size()];
            students[id].roomId = oldRoom[nextId];
        }

        for (size_t i = 0; i < cycle.size(); ++i) {
            int id = cycle[i];
            int nextId = cycle[(i + 1) % cycle.size()];
            const string& targetRoom = oldRoom[nextId];
            inventory.replaceOccupant(targetRoom, nextId, id);
        }

        for (int id : cycle) {
            rec.after.push_back({id, students[id].roomId});
        }
        swapStack.push_back(rec);
        return true;
    }
};

namespace {
string trim(const string& s) {
    size_t start = s.find_first_not_of(" \t\r\n");
    if (start == string::npos) return "";
    size_t end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}

vector<string> splitLines(const string& s) {
    vector<string> lines;
    string line;
    istringstream iss(s);
    while (getline(iss, line)) lines.push_back(line);
    if (lines.empty()) lines.push_back("");
    return lines;
}

bool parseInt(const string& s, int& out) {
    stringstream ss(s);
    ss >> out;
    return ss && ss.eof();
}

bool parseDouble(const string& s, double& out) {
    stringstream ss(s);
    ss >> out;
    return ss && ss.eof();
}
}  // namespace

class NcursesUI {
public:
    void run() {
        initscr();
        cbreak();
        noecho();
        keypad(stdscr, TRUE);
        curs_set(0);
        colorsEnabled = has_colors();
        if (colorsEnabled) {
            start_color();
            init_pair(1, COLOR_CYAN, COLOR_BLACK);
            init_pair(2, COLOR_BLACK, COLOR_CYAN);
        }

        vector<string> menuItems = {
            "Add student",
            "Add room",
            "Add compatibility",
            "Run allocation cycle",
            "Process waitlist once",
            "Add swap request",
            "Detect swap chains",
            "Undo last swap",
            "Show report",
            "List students by CGPA (BST)",
            "Load sample data",
            "Exit"
        };

        int choice = 0;
        bool running = true;
        while (running) {
            drawMenu(menuItems, choice);
            int ch = getch();
            switch (ch) {
                case KEY_UP:
                    choice = (choice == 0) ? static_cast<int>(menuItems.size()) - 1 : choice - 1;
                    break;
                case KEY_DOWN:
                    choice = (choice + 1) % static_cast<int>(menuItems.size());
                    break;
                case 10:
                case KEY_ENTER:
                    running = handleSelection(choice);
                    break;
                default:
                    break;
            }
        }

        endwin();
    }

private:
    HostelSystem system;
    bool colorsEnabled{false};

    void drawMenu(const vector<string>& items, int selected) {
        clear();
        if (colorsEnabled) attron(COLOR_PAIR(1));
        mvprintw(1, 2, "Campus Hostel Allocation - UI");
        if (colorsEnabled) attroff(COLOR_PAIR(1));
        mvprintw(2, 2, "Use ↑/↓ to navigate, Enter to select");

        int startRow = 4;
        for (size_t i = 0; i < items.size(); ++i) {
            if (static_cast<int>(i) == selected) {
                if (colorsEnabled) attron(COLOR_PAIR(2));
                mvprintw(startRow + static_cast<int>(i), 4, "%s", items[i].c_str());
                if (colorsEnabled) attroff(COLOR_PAIR(2));
            } else {
                mvprintw(startRow + static_cast<int>(i), 4, "%s", items[i].c_str());
            }
        }
        refresh();
    }

    void showMessage(const string& title, const string& message) {
        if (LINES < 8 || COLS < 40) {
            clear();
            mvprintw(0, 0, "%s", title.c_str());
            mvprintw(1, 0, "%s", message.c_str());
            mvprintw(3, 0, "Terminal too small for full dialog.");
            refresh();
            getch();
            return;
        }
        vector<string> lines = splitLines(message);
        int width = 0;
        for (const string& line : lines) width = max(width, static_cast<int>(line.size()));
        int maxWidth = max(10, COLS - 6);
        int maxHeight = max(6, LINES - 6);
        width = min(maxWidth, max(30, width + 4));
        int height = min(maxHeight, static_cast<int>(lines.size()) + 6);

        WINDOW* win = newwin(height, width, (LINES - height) / 2, (COLS - width) / 2);
        if (!win) {
            clear();
            mvprintw(0, 0, "%s", title.c_str());
            mvprintw(1, 0, "%s", message.c_str());
            refresh();
            getch();
            return;
        }
        box(win, 0, 0);
        mvwprintw(win, 1, 2, "%s", title.c_str());
        int row = 3;
        for (const string& line : lines) {
            if (row >= height - 2) break;
            mvwprintw(win, row++, 2, "%s", line.c_str());
        }
        mvwprintw(win, height - 2, 2, "Press any key to continue");
        wrefresh(win);
        wgetch(win);
        delwin(win);
        touchwin(stdscr);
        refresh();
    }

    void showTextViewer(const string& title, const string& text) {
        if (LINES < 8 || COLS < 40) {
            showMessage(title, text);
            return;
        }
        vector<string> lines = splitLines(text);
        int offset = 0;
        int viewHeight = max(1, LINES - 6);
        while (true) {
            clear();
            if (colorsEnabled) attron(COLOR_PAIR(1));
            mvprintw(1, 2, "%s", title.c_str());
            if (colorsEnabled) attroff(COLOR_PAIR(1));
            mvprintw(2, 2, "Use ↑/↓ to scroll, q to close");
            for (int i = 0; i < viewHeight; ++i) {
                int idx = offset + i;
                if (idx >= static_cast<int>(lines.size())) break;
                mvprintw(4 + i, 2, "%s", lines[idx].c_str());
            }
            refresh();
            int ch = getch();
            if (ch == 'q' || ch == 27) break;
            if (ch == KEY_UP && offset > 0) offset--;
            if (ch == KEY_DOWN && offset + viewHeight < static_cast<int>(lines.size())) offset++;
        }
    }

    bool promptString(const string& label, string& out, int maxLen = 64) {
        if (LINES < 8 || COLS < 40) {
            showMessage("Input error", "Terminal too small for input dialog.");
            return false;
        }
        int width = min(max(10, COLS - 6), max(40, static_cast<int>(label.size()) + maxLen + 6));
        int height = 7;
        WINDOW* win = newwin(height, width, (LINES - height) / 2, (COLS - width) / 2);
        if (!win) {
            return false;
        }
        box(win, 0, 0);
        mvwprintw(win, 1, 2, "%s", label.c_str());
        mvwprintw(win, 2, 2, "(blank to cancel)");
        wmove(win, 4, 2);
        wrefresh(win);
        echo();
        curs_set(1);
        char buf[256];
        memset(buf, 0, sizeof(buf));
        wgetnstr(win, buf, min(maxLen, static_cast<int>(sizeof(buf) - 1)));
        noecho();
        curs_set(0);
        delwin(win);
        touchwin(stdscr);
        refresh();
        out = trim(string(buf));
        return !out.empty();
    }

    bool promptInt(const string& label, int& out) {
        while (true) {
            string input;
            if (!promptString(label, input, 32)) return false;
            if (parseInt(input, out)) return true;
            showMessage("Input error", "Please enter a valid integer.");
        }
    }

    bool promptDouble(const string& label, double& out) {
        while (true) {
            string input;
            if (!promptString(label, input, 32)) return false;
            if (parseDouble(input, out)) return true;
            showMessage("Input error", "Please enter a valid number.");
        }
    }

    bool handleSelection(int choice) {
        switch (choice) {
            case 0: handleAddStudent(); break;
            case 1: handleAddRoom(); break;
            case 2: handleAddCompatibility(); break;
            case 3: showMessage("Allocation", system.allocateCycle()); break;
            case 4: showMessage("Waitlist", system.processWaitlistOnce()); break;
            case 5: handleAddSwapRequest(); break;
            case 6: showTextViewer("Swap chains", system.detectSwapChains()); break;
            case 7: showMessage("Undo swap", system.undoLastSwap()); break;
            case 8: showTextViewer("Report", system.report()); break;
            case 9: showTextViewer("Students (BST)", system.listStudentsByCgpa()); break;
            case 10: showMessage("Sample data", system.loadSampleData()); break;
            case 11: return false;
            default: break;
        }
        return true;
    }

    void handleAddRoom() {
        string id;
        if (!promptString("Room ID", id, 32)) return;
        int typeInt;
        if (!promptInt("Room type (1=Single,2=Double,3=Triple)", typeInt)) return;
        if (typeInt < 1 || typeInt > 3) {
            showMessage("Input error", "Room type must be 1, 2, or 3.");
            return;
        }
        int cap;
        if (!promptInt("Capacity", cap)) return;
        if (cap <= 0) {
            showMessage("Input error", "Capacity must be positive.");
            return;
        }
        string result = system.addRoom(id, roomTypeFromInt(typeInt), cap);
        showMessage("Add room", result);
    }

    void handleAddStudent() {
        Student s;
        if (!promptInt("Student ID", s.id)) return;
        if (!promptString("Name", s.name, 64)) return;
        if (!promptDouble("CGPA", s.cgpa)) return;
        if (!promptInt("Seniority (year)", s.seniority)) return;
        int special;
        if (!promptInt("Special needs? (1=yes,0=no)", special)) return;
        s.specialNeeds = (special == 1);
        if (!promptInt("Distance to campus (km)", s.distanceKm)) return;
        if (!promptInt("Family background (0=low,1=mid,2=high support)", s.familyBackground)) return;
        if (!promptInt("Previous no-show count", s.prevNoShow)) return;
        int prefCount;
        if (!promptInt("Number of room preferences (0-3)", prefCount)) return;
        if (prefCount < 0 || prefCount > 3) {
            showMessage("Input error", "Preference count must be between 0 and 3.");
            return;
        }
        for (int i = 0; i < prefCount; ++i) {
            int prefInt;
            if (!promptInt("Preference (1=Single,2=Double,3=Triple)", prefInt)) return;
            if (prefInt < 1 || prefInt > 3) {
                showMessage("Input error", "Preference must be 1, 2, or 3.");
                return;
            }
            s.preferences.push_back(roomTypeFromInt(prefInt));
        }
        if (!promptInt("Roommate request ID (-1 if none)", s.roommateId)) return;

        string result = system.addStudent(s);
        showMessage("Add student", result);
    }

    void handleAddCompatibility() {
        int a, b, val;
        if (!promptInt("Student A ID", a)) return;
        if (!promptInt("Student B ID", b)) return;
        if (!promptInt("Compatible? (1=yes,0=no)", val)) return;
        string result = system.addCompatibility(a, b, val == 1);
        showMessage("Compatibility", result);
    }

    void handleAddSwapRequest() {
        int from, to;
        if (!promptInt("Swap requester ID", from)) return;
        if (!promptInt("Requested student ID", to)) return;
        string result = system.addSwapRequest(from, to);
        showMessage("Swap request", result);
    }
};

int main() {
    NcursesUI ui;
    ui.run();
    return 0;
}
