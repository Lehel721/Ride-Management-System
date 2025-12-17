#ifndef RIDESYSTEM_H
#define RIDESYSTEM_H

#include <iostream>
#include <vector>
#include <string>
#include <ctime>
#include <cstring>
#include <unistd.h> 

using namespace std;

#define MAX_RIDERS 3
#define MAX_DRIVERS 3
#define MAX_HISTORY 10
#define MAX_ONGOING 10
#define RIDE_TIME 40

const char* validPremiumUsers[] = {"Lehel", "Priston", "Anvyl"};
const int premiumUserCount = 3;


class Rider {
public:
    char name[30];
    char type[10];
};

class Driver {
public:
    char name[30];
    int busy;
};

class Ride {
public:
    Rider rider;
    Driver driver;
    time_t startTime;
    int duration;
    int active;
};

class Queue {
public:
    Rider queue[MAX_RIDERS];
    int front, rear;
};

class PriorityQueue {
public:
    Rider queue[MAX_RIDERS];
    int size;
};

class History {
public:
    char record[50];
};

Queue normalQ;
PriorityQueue premiumQ;
Queue driverQ;
Ride ongoing[MAX_ONGOING];
History history[MAX_HISTORY];
int historyCount = 0;

void copyString(char* dest, char* src) {
    int i = 0;
    while (src[i] != '\0') {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
}

void appendString(char* dest, char* src) {
    int i = 0;
    while (dest[i] != '\0') {
        i++;
    }
    int j = 0;
    while (src[j] != '\0') {
        dest[i] = src[j];
        i++;
        j++;
    }
    dest[i] = '\0';
}

void initQueue(Queue* q) {
    q->front = -1;
    q->rear = -1;
}

int isQueueEmpty(Queue* q) {
    return q->front == -1;
}

int isQueueFull(Queue* q) {
    return (q->rear + 1) % MAX_RIDERS == q->front;
}

void enqueue(Queue* q, Rider r) {
    if (isQueueFull(q)) {
        cout << "Queue Full" << endl;
        return;
    }
    
    if (q->front == -1) {
        q->front = 0;
        q->rear = 0;
    } else {
        q->rear = (q->rear + 1) % MAX_RIDERS;
    }
    
    q->queue[q->rear] = r;
}

Rider dequeue(Queue* q) {
    Rider dummy;
    copyString(dummy.name, (char*)""); 
    copyString(dummy.type, (char*)"");
    
    if (isQueueEmpty(q)) {
        cout << "Queue Empty" << endl;
        return dummy;
    }
    
    Rider r = q->queue[q->front];
    
    if (q->front == q->rear) {
        q->front = -1;
        q->rear = -1;
    } else {
        q->front = (q->front + 1) % MAX_RIDERS;
    }
    
    return r;
}

void displayQueue(Queue* q, const char* title) {
    cout << endl << title << ":" << endl;
    if (isQueueEmpty(q)) {
        cout << "Empty" << endl;
        return;
    }
    
    int i = q->front;
    while (1) {
        cout << q->queue[i].name << " (" << q->queue[i].type << ")" << endl;
        if (i == q->rear)
            break;
        i = (i + 1) % MAX_RIDERS;
    }
}

void initPQ(PriorityQueue* pq) {
    pq->size = 0;
}

void enqueuePQ(PriorityQueue* pq, Rider r) {
    if (pq->size == MAX_RIDERS) {
        cout << "Priority Queue Full" << endl;
        return;
    }
    pq->queue[pq->size++] = r;
}

Rider dequeuePQ(PriorityQueue* pq) {
    Rider dummy;
    copyString(dummy.name, (char*)"");
    copyString(dummy.type, (char*)"");

    if (pq->size == 0) {
        cout << "Priority Queue Empty" << endl;
        return dummy;
    }
    Rider r = pq->queue[0];
    for (int i = 0; i < pq->size - 1; i++)
        pq->queue[i] = pq->queue[i + 1];
    pq->size--;
    return r;
}

void displayPQ(PriorityQueue* pq) {
    cout << endl << "Premium Queue:" << endl;
    if (pq->size == 0) {
        cout << "Empty" << endl;
        return;
    }
    for (int i = 0; i < pq->size; i++) {
        cout << pq->queue[i].name << " (" << pq->queue[i].type << ")" << endl;
    }
}

void initDrivers() {
    Rider dummy;
    initQueue(&driverQ);
    char names[3][30] = {"Ramesh", "Suresh", "Nagesh"};
    for (int i = 0; i < 3; i++) {
        copyString(dummy.name, names[i]);
        copyString(dummy.type, (char*)"Driver");
        enqueue(&driverQ, dummy);
    }
}

Driver getDriver() {
    Driver d;
    copyString(d.name, (char*)"");
    d.busy = 0;
    if (isQueueEmpty(&driverQ))
        return d;
    Rider r = dequeue(&driverQ);
    copyString(d.name, r.name);
    d.busy = 1;
    return d;
}

void releaseDriver(Driver d) {
    Rider r;
    copyString(r.name, d.name);
    copyString(r.type, (char*)"Driver");
    enqueue(&driverQ, r);
}

void assignRide() {
    Rider r;
    Driver d;
    
    int hasDrivers = !isQueueEmpty(&driverQ);
    int hasPremiumRiders = (premiumQ.size > 0);
    int hasNormalRiders = !isQueueEmpty(&normalQ);
    
    if (!hasDrivers && !hasPremiumRiders && !hasNormalRiders) {
        return;
    }

    if (isQueueEmpty(&driverQ)) {
        return;
    }

    d = getDriver();

    int gotRider = 0;
    
    if (premiumQ.size > 0) {
        r = dequeuePQ(&premiumQ);
        gotRider = 1;

    } 
    else if (!isQueueEmpty(&normalQ)) {
        r = dequeue(&normalQ);
        gotRider = 1;
    }
    
    if (!gotRider) {
        releaseDriver(d);
        return;
    }

    int i;
    for (i = 0; i < MAX_ONGOING; i++) {
        if (ongoing[i].active == 0) {
            ongoing[i].rider = r;
            ongoing[i].driver = d;
            ongoing[i].startTime = time(NULL);
            ongoing[i].duration = RIDE_TIME;
            ongoing[i].active = 1;
            cout << endl << "Assigned Driver " << d.name << " to Rider " << r.name << " (" << r.type << ")" << endl;
            break;
        }
    }
}

void updateRides() {
    time_t now = time(NULL);
    
    int i;
    for (i = 0; i < MAX_ONGOING; i++) {
        if (ongoing[i].active == 1) {
            double elapsed = difftime(now, ongoing[i].startTime);
            
            if (elapsed >= ongoing[i].duration) {
                ongoing[i].active = 0;

                if (historyCount < MAX_HISTORY) {
                    copyString(history[historyCount].record, ongoing[i].rider.name);
                    appendString(history[historyCount].record, (char*)" with ");
                    appendString(history[historyCount].record, ongoing[i].driver.name);
                    historyCount++;
                } 
                else {
                    int k;
                    for (k = 1; k < MAX_HISTORY; k++) {
                        history[k - 1] = history[k];
                    }
                    copyString(history[MAX_HISTORY - 1].record, ongoing[i].rider.name);
                    appendString(history[MAX_HISTORY - 1].record, (char*)" with ");
                    appendString(history[MAX_HISTORY - 1].record, ongoing[i].driver.name);
                }

                cout << endl << "Ride Completed: " << ongoing[i].rider.name << " with " << ongoing[i].driver.name << endl;
                
                releaseDriver(ongoing[i].driver);
            }
        }
    }
}

void displayOngoing() {
    cout << endl << "Ongoing Rides:" << endl;
    int none = 1;
    for (int i = 0; i < MAX_ONGOING; i++) {
        if (ongoing[i].active) {
            time_t now = time(NULL);
            int remaining = ongoing[i].duration - (int)difftime(now, ongoing[i].startTime);
            cout << ongoing[i].rider.name << " with " << ongoing[i].driver.name << " (" << remaining << " sec left)" << endl;
            none = 0;
        }
    }
    if (none)
        cout << "No active rides." << endl;
}

void displayHistory() {
    cout << endl << "Ride History:" << endl;
    if (historyCount == 0) {
        cout << "No completed rides yet." << endl;
        return;
    }
    for (int i = 0; i < historyCount; i++) {
        cout << (i + 1) << ". " << history[i].record << endl;
    }
}

int isValidPremiumUser(char* name) {
    for (int i = 0; i < premiumUserCount; i++) {
        if (strcmp(name, validPremiumUsers[i]) == 0)
            return 1;
    }
    return 0;
}

#endif