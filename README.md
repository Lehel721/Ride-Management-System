## Developed by Lehel Dsilva - A C++ simulation of ride-sharing backend logic

This is a C++ project made as a project for my college. This Project uses Queue data structure and I have made this project inspired by Uber Queue System.

This system manages concurrent rider requests and driver allocation using custom data structures to optimize wait times and resource utilization.

## Key Technical Features 

    Priority Scheduling: Implemented a Priority Queue to handle tiered user access, ensuring Premium users(eg:"Lehel") are served before Standard requests.

    Resource Locking: Simulates driver availability using a state machine; drivers are "locked" during active rides(Currently the ride time is fixed to 40 seconds) and automatically released to the pool upon completion.

    Efficient Memory Management: Utilizes Circular Queues for standard rider waitlists and driver pools to ensure enqueue/dequeue operations without memory overhead.

    Real-Time State Tracking: Monitors active ride lifecycles with time-based event handling for automatic completion and history logging.

    The system follows a resource allocation flow where Riders and Drivers are matched based on priority.

## Running Commands

# Compile:
g++ Project.cpp -o Project

# Run:
./Project

This project was developed as part of a Data Structures coursework.
