#include <bits/stdc++.h>
using namespace std;

// =============================
// CUSTOM SEMAPHORE (MIN-GW SAFE)
// =============================
class MySemaphore {
private:
    mutex mtx;
    condition_variable cv;
    int count;

public:
    MySemaphore(int init) : count(init) {}

    void acquire() {
        unique_lock<mutex> lock(mtx);
        cv.wait(lock, [&]() { return count > 0; });
        count--;
    }

    void release() {
        unique_lock<mutex> lock(mtx);
        count++;
        cv.notify_one();
    }
};

// ========================================
// 1) DINING PHILOSOPHERS (STOP AFTER ONCE)
// ========================================

const int N_PHIL = 5;
mutex forksArr[N_PHIL];
MySemaphore roomSem(N_PHIL - 1);

bool hasEaten[N_PHIL] = {false};
int eatenCount = 0;
mutex eatenMtx;
atomic<bool> stopPhilosophers(false);

void philosopher(int id) {
    while (!stopPhilosophers.load()) {

        this_thread::sleep_for(chrono::milliseconds(200 + rand() % 200));

        roomSem.acquire();

        forksArr[id].lock();
        forksArr[(id + 1) % N_PHIL].lock();

        if (!stopPhilosophers.load()) {
            cout << "[Philosopher " << id << "] Eating...\n";
            this_thread::sleep_for(chrono::milliseconds(300));

            lock_guard<mutex> lg(eatenMtx);
            if (!hasEaten[id]) {
                hasEaten[id] = true;
                eatenCount++;
                cout << " Philosopher " << id << " has eaten.\n";

                if (eatenCount == N_PHIL) {
                    cout << "\n ALL Philosophers have eaten! Stopping...\n";
                    stopPhilosophers = true;
                }
            }
        }

        forksArr[id].unlock();
        forksArr[(id + 1) % N_PHIL].unlock();
        roomSem.release();
    }

    cout << "[Philosopher " << id << "] Thread exiting.\n";
}

void runDiningPhilosophers() {
    cout << "\n=== Dining Philosophers (Stop After Everyone Eats) ===\n";

    vector<thread> th;
    stopPhilosophers = false;
    eatenCount = 0;
    fill(begin(hasEaten), end(hasEaten), false);

    for (int i = 0; i < N_PHIL; i++)
        th.emplace_back(philosopher, i);

    for (auto &t : th)
        t.join();

    cout << "Returned to main menu.\n";
}



// ================================
// 2) READERS-WRITERS (STOP ONCE)
// =================================

int readCount = 0;
mutex readCountMtx;
mutex rwMtx;            // Writer lock
mutex orderMtx;         // Fairness lock

bool readerDone[5] = {false};
bool writerDone[2] = {false};
int doneReaders = 0, doneWriters = 0;

atomic<bool> stopRW(false);

void reader(int id) {
    // ensure fairness
    lock_guard<mutex> orderLock(orderMtx);

    {
        lock_guard<mutex> rcLock(readCountMtx);
        readCount++;
        if (readCount == 1)
            rwMtx.lock(); // first reader locks writers
    }

    cout << "[Reader " << id << "] Reading data...\n";
    this_thread::sleep_for(chrono::milliseconds(300));

    {
        lock_guard<mutex> rcLock(readCountMtx);
        readCount--;
        if (readCount == 0)
            rwMtx.unlock(); // last reader unlocks writers
    }

    readerDone[id] = true;
    doneReaders++;

    if (doneReaders == 5 && doneWriters == 2) stopRW = true;

    cout << "[Reader " << id << "] Thread exiting.\n";
}

void writer(int id) {
    // fairness
    lock_guard<mutex> orderLock(orderMtx);

    rwMtx.lock();
    cout << "[Writer " << id << "] Writing data...\n";
    this_thread::sleep_for(chrono::milliseconds(400));
    rwMtx.unlock();

    writerDone[id] = true;
    doneWriters++;

    if (doneReaders == 5 && doneWriters == 2) stopRW = true;

    cout << "[Writer " << id << "] Thread exiting.\n";
}

void runReadersWriters() {
    cout << "\n=== Readers-Writers (Each Runs Once Then Stop) ===\n";

    stopRW = false;
    doneReaders = 0;
    doneWriters = 0;
    fill(begin(readerDone), end(readerDone), false);
    fill(begin(writerDone), end(writerDone), false);

    vector<thread> readers, writers;

    for (int i = 0; i < 5; i++)
        readers.emplace_back(reader, i);

    for (int i = 0; i < 2; i++)
        writers.emplace_back(writer, i);

    for (auto &t : readers) t.join();
    for (auto &t : writers) t.join();

    cout << "All readers & writers completed. Returning to main menu.\n";
}



// =================
// MAIN MENU
// =================

int main() {
    srand(time(nullptr));
    int choice;

    while (true) {
        cout << "\n==============================\n";
        cout << "   Synchronization Problems\n";
        cout << "==============================\n";
        cout << "1. Dining Philosophers\n";
        cout << "2. Readers-Writers\n";
        cout << "3. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: runDiningPhilosophers(); break;
            case 2: runReadersWriters(); break;
            case 3: cout << "Exiting...\n"; return 0;
            default: cout << "Invalid choice!\n";
        }
    }
}
