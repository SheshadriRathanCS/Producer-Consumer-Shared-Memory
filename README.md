# Producer–Consumer Problem using Shared Memory and Semaphores

![Language](https://img.shields.io/badge/Language-C-blue)
![Platform](https://img.shields.io/badge/Platform-Linux-green)
![IPC](https://img.shields.io/badge/System%20V-IPC-orange)
![License](https://img.shields.io/badge/License-MIT-yellow)

## Overview

This project implements the classic **Producer–Consumer Problem** in C using **System V Inter-Process Communication (IPC)** mechanisms. It demonstrates process synchronization by creating **two producer processes** and **one consumer process** using `fork()`, which communicate through a **shared circular buffer** stored in shared memory.

Synchronization is achieved using **three semaphores** (`mutex`, `empty`, and `full`) with **atomic multi-semaphore operations** using `semop()`. This ensures safe concurrent access to the shared buffer while preventing race conditions.

---

## Features

* Creates two producer processes and one consumer process using `fork()`
* Uses System V Shared Memory for inter-process communication
* Implements a shared circular buffer
* Synchronizes access using three System V semaphores (`mutex`, `empty`, and `full`)
* Uses atomic multi-semaphore operations with `semop()`
* Modular implementation with separate buffer management (`buff.c` and `buff.h`)
* Cleans up shared memory and semaphore resources after execution

---

## Technologies Used

* C
* Linux
* System V Shared Memory (`shmget`, `shmat`, `shmctl`)
* System V Semaphores (`semget`, `semctl`, `semop`)
* Process Management (`fork`, `wait`)
* Makefile

---

## Project Structure

```text
producer-consumer-shared-memory/
│
├── main.c          # Main program
├── buff.c          # Buffer operations
├── buff.h          # Shared buffer definition
├── Makefile        # Build configuration
├── README.md
└── LICENSE
```

---

## System Architecture

```mermaid
flowchart LR
    P1["Producer 1"] -->|Produces Items| B["Shared Circular Buffer<br/>(Shared Memory)"]
    P2["Producer 2"] -->|Produces Items| B
    B -->|Consumes Items| C["Consumer"]

    M["Mutex Semaphore"] -. Controls Exclusive Access .-> B
    E["Empty Semaphore"] -. Tracks Available Slots .-> B
    F["Full Semaphore"] -. Tracks Occupied Slots .-> B
```

---

## Synchronization Logic

The implementation uses three semaphores to coordinate access to the shared buffer:

| Semaphore | Purpose                                       |
| --------- | --------------------------------------------- |
| **Mutex** | Ensures exclusive access to the shared buffer |
| **Empty** | Tracks the number of available buffer slots   |
| **Full**  | Tracks the number of occupied buffer slots    |

### Producer Workflow

1. Waits until an empty slot is available.
2. Acquires exclusive access to the shared buffer.
3. Inserts an item into the circular buffer.
4. Releases the mutex.
5. Signals that a new item is available.

### Consumer Workflow

1. Waits until an item is available.
2. Acquires exclusive access to the shared buffer.
3. Removes an item from the circular buffer.
4. Releases the mutex.
5. Signals that a buffer slot has become available.

---

## Circular Buffer

The shared buffer is implemented as a circular queue using two indices:

* **in** – Position where the next item is inserted.
* **out** – Position from which the next item is removed.

One buffer slot is intentionally left unused to distinguish between **full** and **empty** buffer states, allowing efficient synchronization without additional state variables.

---

## Building the Project

Compile the project using:

```bash
make
```

---

## Running the Program

Execute the program using:

```bash
./prodcons <items_per_producer> <buffer_size>
```

Example:

```bash
./prodcons 5 4
```

---

## Concepts Demonstrated

This project provided practical experience with:

* Inter-process communication (IPC)
* Shared memory management
* Process synchronization using semaphores
* Atomic multi-semaphore operations
* Circular buffer implementation
* Concurrent programming using multiple processes
* Resource management and cleanup in Linux

---

## Author

**Sheshadri Rathan CS**

GitHub: **https://github.com/SheshadriRathanCS**
