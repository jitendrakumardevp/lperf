# lperf — Linux Performance Toolkit

**A lightweight Linux system performance monitoring tool built with C++17.**

`lperf` is a modular command-line utility designed to monitor Linux system resources, including CPU utilization, per-core CPU usage, memory consumption, and disk utilization.

The project focuses on Linux system programming, performance monitoring, Linux kernel interfaces, and modern C++ development practices.

---

## Features

### 1. CPU Monitoring
- Monitor overall CPU utilization.
- Collect CPU statistics from `/proc/stat`.
- Calculate CPU usage using cumulative CPU-time snapshots and delta calculations.
- Display detailed CPU statistics, including user, system, idle, I/O wait, IRQ, and other CPU times.

### 2. Per-Core CPU Monitoring
- Monitor individual logical CPU utilization.
- Collect per-core statistics (`cpu0`, `cpu1`, etc.) from `/proc/stat`.
- Calculate utilization independently for each CPU core.

### 3. Continuous Monitoring
- Support continuous CPU monitoring using `--watch`.
- Support per-core monitoring with `--per-core`.
- Combine both options for continuous per-core CPU monitoring.

### 4. Memory Monitoring
- Collect memory statistics from `/proc/meminfo`.
- Display total, free, available, cached, buffered, and swap memory.
- Convert memory values into human-readable formats (MB/GB).

### 5. Disk Monitoring
- Monitor filesystem utilization using Linux `statvfs()`.
- Calculate total, used, and available disk space.
- Display disk utilization percentage.

### 6. Command-Line Interface
- Modular command and option parsing.
- Command validation and error handling.
- Help and version information.
- Extensible CLI architecture for future monitoring features.

---

## Technology Stack

| Category | Technologies |
|---|---|
| Programming Language | C++17 |
| Operating System | Linux |
| Standard Library | C++ STL |
| System Interfaces | `/proc`, `statvfs()` |
| Build System | CMake |
| Development Tools | Git, Make |
| Monitoring | CPU, Memory, Disk |

---

## Supported Commands

| Command | Description |
|---|---|
| `lperf --help` | Display help information |
| `lperf --version` | Display application version |
| `lperf cpu` | Display overall CPU utilization |
| `lperf cpu --watch` | Continuously monitor CPU utilization |
| `lperf cpu --per-core` | Display individual CPU core utilization |
| `lperf cpu --per-core --watch` | Continuously monitor per-core CPU utilization |
| `lperf mem` | Display memory statistics |
| `lperf disk` | Display disk utilization |

---

## Build and Installation

### Prerequisites

Make sure the following tools are installed:

- Linux operating system
- GCC or Clang compiler with C++17 support
- CMake
- Make

### Clone the Repository

```bash
git clone https://github.com/jitendrakumardevp/lperf.git

cd lperf
```

### Build the Project

```bash
cmake -S . -B build

cmake --build build -j$(nproc)
```

### Run lperf

For example:

```bash
./build/lperf --help
```

If your CMake configuration places the executable elsewhere, use the generated executable path.

---

## Usage Examples

**Overall CPU monitoring**

```bash
./build/lperf cpu
```

**Continuous CPU monitoring**

```bash
./build/lperf cpu --watch
```

**Per-core CPU monitoring**

```bash
./build/lperf cpu --per-core
```

**Continuous per-core monitoring**

```bash
./build/lperf cpu --per-core --watch
```

**Memory monitoring**

```bash
./build/lperf mem
```

**Disk monitoring**

```bash
./build/lperf disk
```

---

## Technical Implementation

### CPU Utilization Calculation

Linux exposes cumulative CPU statistics through `/proc/stat`.

`lperf` collects two CPU snapshots at different intervals and calculates utilization using the difference between the snapshots.

This approach supports both overall CPU and individual CPU-core utilization.

### Memory Monitoring

Memory information is collected by parsing `/proc/meminfo`.

The implementation extracts relevant memory metrics and converts values into human-readable units.

### Disk Monitoring

Filesystem statistics are collected using the Linux `statvfs()` system interface.

The implementation calculates total space, used space, available space, and filesystem utilization.

---

## Project Design Principles

The project follows modular software design principles:

- Separation of data collection, processing, and presentation.
- Reusable monitoring components.
- Encapsulation and class-based design.
- STL containers and standard library utilities.
- RAII and const-correctness.
- Clear separation of interfaces and implementations.
- Extensible command-line architecture.

---

## Project Roadmap

Planned and ongoing improvements:

- [ ] Complete process monitoring using `/proc/<pid>/stat`.
- [ ] Process CPU utilization calculation.
- [ ] Process memory usage reporting.
- [ ] Process state and command information.
- [ ] Extended monitoring and reporting capabilities.
- [ ] Additional Linux system performance metrics.

---

## Project Structure

The project is organized into modular components for individual monitoring responsibilities.

```text

lperf/
├── CMakeLists.txt
├── docs/                       # Project documentation
├── include/                    # Header files
│   ├── cli/
│   │   └── CommandParser.h
│   ├── common/
│   │   ├── Help.h
│   │   ├── PrintUtils.h
│   │   └── Version.h
│   ├── cpu/
│   │   └── CpuMonitor.h
│   ├── disk/
│   │   └── DiskMonitor.h
│   ├── memory/
│   │   └── MemoryMonitor.h
│   └── process/
│       └── ProcessMonitor.h
├── scripts/                    # Utility and automation scripts
├── src/                        # Source implementations
│   ├── cli/
│   │   └── CommandParser.cpp
│   ├── common/
│   │   ├── Help.cpp
│   │   ├── PrintUtils.cpp
│   │   └── Version.cpp
│   ├── cpu/
│   │   └── CpuMonitor.cpp
│   ├── disk/
│   │   └── DiskMonitor.cpp
│   ├── memory/
│   │   └── MemoryMonitor.cpp
│   ├── process/
│   │   └── ProcessMonitor.cpp
│   └── main.cpp
└── tests/                      # Unit and integration tests

```
---

## Learning Objectives

This project explores practical concepts in:

- Modern C++17 development.
- Linux system programming.
- Linux `/proc` filesystem.
- CPU utilization and performance calculations.
- Memory and filesystem monitoring.
- Linux system interfaces.
- Modular software architecture.
- Command-line application development.

---

## Author

**Jitendra Kumar**

Software Engineer | C/C++ | Linux | Systems Programming | 5G | SCTP | 

- GitHub: https://github.com/jitendrakumardevp
- LinkedIn: https://linkedin.com/in/jitendrakumardevp

---

**lperf — Understanding Linux Performance, One Metric at a Time.**
