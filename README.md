# Cloud Data Centre Job Scheduler

## 1. Project Overview

The Cloud Data Centre Job Scheduler is an offline C-based application developed as a Design and Analysis of Algorithms (DAA) project.

The system uses real-world workload records derived from Google ClusterData2019 and compares two scheduling approaches:

- Greedy Earliest Finish Time (EFT)
- First-Come, First-Served (FCFS)

The Greedy EFT approach uses Merge Sort to arrange jobs according to their finish time and then selects compatible non-overlapping jobs.

FCFS is used as a baseline algorithm for empirical comparison.

---

## 2. Dataset

The project uses a selected subset of real workload records from Google ClusterData2019.

Dataset file:

`google_jobs.csv`

The experimental dataset contains 1000 valid workload records.

Important workload attributes include:

- Job ID
- Google Collection ID
- Instance Index
- Start Time
- Finish Time
- Execution Time
- Machine ID
- Priority
- Scheduling Class
- CPU Request
- Memory Request

Deadline and energy score are derived experimental metrics used for analysis. They are not claimed to be directly measured deadline or energy values from Google ClusterData2019.

---

## 3. Algorithms

### Merge Sort

Merge Sort is used to sort jobs in ascending order of finish time before applying the Greedy EFT scheduler.

Time Complexity:

`O(n log n)`

Auxiliary Space Complexity:

`O(n)`

### Greedy Earliest Finish Time (EFT)

After sorting, the scheduler scans the jobs and selects a job when its start time is greater than or equal to the finish time of the previously selected job.

EFT Selection Time Complexity:

`O(n)`

Overall EFT Complexity including Merge Sort:

`O(n log n)`

Auxiliary Space Complexity:

`O(n)` due to Merge Sort.

### First-Come, First-Served (FCFS)

FCFS processes jobs according to their original dataset order and is used as the baseline for comparison.

Time Complexity:

`O(n)`

Extra Algorithmic Space Complexity:

`O(1)`

---

## 4. Project Files

```text
DAA PBL/
|
|-- google_jobs.csv
|-- job.h
|-- input.c
|-- main.c
|-- merge_sort.c
|-- scheduler.c
|-- metrics.c
|-- scheduler.exe
|-- README.md
|
`-- tests/
    |-- test.c
    |-- test.exe
    |-- benchmark.c
    `-- benchmark.exe
```

### File Description

`job.h`  
Defines the Job structure used throughout the project.

`input.c`  
Loads workload records from the CSV file and validates job data.

`merge_sort.c`  
Contains the Merge Sort implementation used to sort jobs according to finish time.

`scheduler.c`  
Contains the Greedy EFT and FCFS scheduling algorithms.

`metrics.c`  
Calculates and displays scheduling metrics.

`main.c`  
Main driver of the application.

`test.c`  
Automated test suite containing normal, boundary, invalid and adversarial test cases.

`benchmark.c`  
Performs empirical runtime measurements for different workload sizes.

---

## 5. Compilation and Execution

The project requires a C compiler such as GCC.

### Compile Main Scheduler

From the project root directory:

```text
gcc main.c input.c merge_sort.c scheduler.c metrics.c -o scheduler
```

Run on Windows PowerShell:

```text
.\scheduler.exe
```

The user can select one of the following workload sizes:

- Small: 100 jobs
- Medium: 500 jobs
- Large: 1000 jobs

---

## 6. Automated Testing

Move to the tests directory:

```text
cd tests
```

Compile:

```text
gcc test.c ../input.c ../merge_sort.c ../scheduler.c -o test
```

Run:

```text
.\test.exe
```

The automated test suite contains:

- T1: Normal Case
- T2: Exact Boundary
- T3: All Jobs Overlap
- T4: No Jobs
- T5: Invalid Interval
- T6: Negative Values
- T7: Deadline Miss
- T8: Same Finish Time

All eight tests passed during Phase II testing.

---

## 7. Empirical Runtime Benchmark

From the tests directory, compile the benchmark using:

```text
gcc benchmark.c ../input.c ../merge_sort.c ../scheduler.c -o benchmark
```

Run:

```text
.\benchmark.exe
```

Each runtime measurement is repeated 10,000 times and the average runtime is reported.

### Measured Results

| Jobs | Merge Sort (ms) | EFT Scan (ms) | Total EFT (ms) | FCFS (ms) |
|---:|---:|---:|---:|---:|
| 100 | 0.011800 | 0.000300 | 0.012100 | 0.000200 |
| 500 | 0.078400 | 0.001300 | 0.079700 | 0.001300 |
| 1000 | 0.179200 | 0.003100 | 0.182300 | 0.002400 |

The empirical results show that FCFS has lower computational overhead because it does not require sorting.

Greedy EFT has additional Merge Sort overhead, but it makes scheduling decisions based on earliest finish time rather than simply processing jobs in their original order.

The measured growth is consistent with the theoretical complexities:

- Merge Sort: `O(n log n)`
- Greedy EFT Scan: `O(n)`
- Total EFT: `O(n log n)`
- FCFS: `O(n)`

---

## 8. Input Validation

The application validates workload records before they are accepted for scheduling.

Examples of invalid data include:

- Negative start time
- Finish time less than or equal to start time
- Invalid execution time
- Negative deadline
- Negative energy score
- Negative CPU request
- Negative memory request

Invalid records are rejected rather than being scheduled.

---

## 9. Limitations

The current implementation has the following limitations:

1. Greedy EFT primarily optimizes interval compatibility and does not optimize every cloud scheduling objective.
2. CPU and memory requests are available in the workload data but are not currently enforced as complete machine-capacity constraints during scheduling.
3. The current implementation performs static scheduling after loading the workload rather than dynamically accepting continuously arriving jobs.
4. Deadline is a derived experimental SLA metric rather than a directly provided Google workload deadline.
5. Energy score is a modelled experimental metric and should not be interpreted as actual Google data-centre power consumption.
6. FCFS is intentionally used as a simple baseline rather than as an optimized cloud scheduling algorithm.
7. Experiments use a selected subset of 1000 workload records, so the results should not be generalized to the entire Google infrastructure.

---

## 10. Future Improvements

Future versions of the project could:

- Incorporate CPU and memory capacity constraints directly into scheduling decisions.
- Support dynamically arriving workloads.
- Introduce multi-machine resource allocation.
- Compare additional scheduling algorithms.
- Incorporate directly measured energy data where available.
- Extend deadline-aware scheduling using suitable real-world SLA information.

---

## 11. Phase II Improvements

Phase II extends the earlier project work through:

- Integration of real Google ClusterData2019 workload records.
- Complete offline C implementation.
- Input validation.
- Greedy EFT scheduling using Merge Sort.
- FCFS baseline comparison.
- Automated testing.
- Boundary, invalid and adversarial test cases.
- Empirical runtime benchmarking.
- Theoretical time and space complexity analysis.
- Error analysis and documented limitations.

---

## 12. Conclusion

The project demonstrates the practical application of Design and Analysis of Algorithms concepts to a cloud workload scheduling problem.

Merge Sort provides predictable `O(n log n)` sorting performance, while the Greedy Earliest Finish Time strategy efficiently selects compatible jobs. FCFS provides a simple baseline for comparison.

The combination of theoretical complexity analysis, automated testing and empirical benchmarking demonstrates both the correctness and performance characteristics of the implemented scheduling approaches.