#include <stdio.h>
#include <time.h>
#include "../job.h"

#define MAX_JOBS 1000
#define REPEAT_COUNT 10000

/* Functions from our project */
int loadJobsFromCSV(const char *filename, Job jobs[], int maxJobs);
void mergeSort(Job jobs[], int left, int right);
void scheduleEFT(Job jobs[], int n);
void scheduleFCFS(Job jobs[], int n);


/* Copy jobs so every experiment starts
   with exactly the same input data */
void copyJobs(Job destination[], Job source[], int n)
{
    int i;

    for (i = 0; i < n; i++)
    {
        destination[i] = source[i];
    }
}


/* Benchmark one workload size */
void benchmarkSize(Job originalJobs[], int n)
{
    Job testJobs[MAX_JOBS];

    clock_t start;
    clock_t end;

    double mergeSortTime = 0.0;
    double eftSelectionTime = 0.0;
    double fcfsTime = 0.0;

    int repeat;


    /* -----------------------------------------
       BENCHMARK MERGE SORT
       ----------------------------------------- */

    for (repeat = 0; repeat < REPEAT_COUNT; repeat++)
    {
        copyJobs(testJobs, originalJobs, n);

        start = clock();

        mergeSort(testJobs, 0, n - 1);

        end = clock();

        mergeSortTime +=
            (double)(end - start) / CLOCKS_PER_SEC;
    }


    /* -----------------------------------------
       BENCHMARK GREEDY EFT SELECTION
       ----------------------------------------- */

    copyJobs(testJobs, originalJobs, n);

    /* EFT requires sorted input */
    mergeSort(testJobs, 0, n - 1);

    for (repeat = 0; repeat < REPEAT_COUNT; repeat++)
    {
        start = clock();

        scheduleEFT(testJobs, n);

        end = clock();

        eftSelectionTime +=
            (double)(end - start) / CLOCKS_PER_SEC;
    }


    /* -----------------------------------------
       BENCHMARK FCFS
       ----------------------------------------- */

    for (repeat = 0; repeat < REPEAT_COUNT; repeat++)
    {
        copyJobs(testJobs, originalJobs, n);

        start = clock();

        scheduleFCFS(testJobs, n);

        end = clock();

        fcfsTime +=
            (double)(end - start) / CLOCKS_PER_SEC;
    }


    /* Convert totals into average milliseconds */

    double avgMergeSort =
        (mergeSortTime / REPEAT_COUNT) * 1000.0;

    double avgEFTSelection =
        (eftSelectionTime / REPEAT_COUNT) * 1000.0;

    double avgFCFS =
        (fcfsTime / REPEAT_COUNT) * 1000.0;

    double avgTotalEFT =
        avgMergeSort + avgEFTSelection;


    /* -----------------------------------------
       DISPLAY RESULTS
       ----------------------------------------- */

    printf(
        "%-10d %-15.6f %-15.6f %-15.6f %-15.6f\n",
        n,
        avgMergeSort,
        avgEFTSelection,
        avgTotalEFT,
        avgFCFS
    );
}


int main()
{
    Job jobs[MAX_JOBS];

    int totalJobs;

    printf("\n");
    printf("=============================================================\n");
    printf("       EMPIRICAL RUNTIME BENCHMARK\n");
    printf("=============================================================\n");

    printf("\nLoading Google ClusterData2019 workload...\n");

    totalJobs = loadJobsFromCSV(
        "../google_jobs.csv",
        jobs,
        MAX_JOBS
    );

    if (totalJobs < 1000)
    {
        printf(
            "Error: Expected 1000 jobs but only %d were loaded.\n",
            totalJobs
        );

        return 1;
    }

    printf("Jobs loaded: %d\n", totalJobs);

    printf("Each measurement repeated: %d times\n\n",
           REPEAT_COUNT);

    printf(
        "%-10s %-15s %-15s %-15s %-15s\n",
        "Jobs",
        "Merge(ms)",
        "EFT Scan(ms)",
        "Total EFT(ms)",
        "FCFS(ms)"
    );

    printf(
        "-----------------------------------------------------------------------\n"
    );

    benchmarkSize(jobs, 100);
    benchmarkSize(jobs, 500);
    benchmarkSize(jobs, 1000);

    printf(
        "-----------------------------------------------------------------------\n"
    );

    printf("\nTheoretical Complexity:\n");
    printf("Merge Sort       : O(n log n)\n");
    printf("Greedy EFT Scan  : O(n)\n");
    printf("Total EFT        : O(n log n)\n");
    printf("FCFS             : O(n)\n");

    return 0;
}