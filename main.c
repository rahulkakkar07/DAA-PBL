#include <stdio.h>
#include "job.h"

#define MAX_JOBS 1000

/* Functions from other C files */
int loadJobsFromCSV(const char *filename, Job jobs[], int maxJobs);
void mergeSort(Job jobs[], int left, int right);
void scheduleEFT(Job jobs[], int n);
void scheduleFCFS(Job jobs[], int n);
void calculateMetrics(Job jobs[], int n);

int main()
{
    Job allJobs[MAX_JOBS];
    Job eftJobs[MAX_JOBS];
    Job fcfsJobs[MAX_JOBS];

    int totalJobs;
    int jobsToUse;
    int i;

    printf("=============================================\n");
    printf("      CLOUD DATA CENTRE JOB SCHEDULER\n");
    printf("=============================================\n");

    /* Load real Google workload data */
    totalJobs = loadJobsFromCSV(
        "google_jobs.csv",
        allJobs,
        MAX_JOBS
    );

    if (totalJobs == 0)
    {
        printf("\nNo valid jobs could be loaded.\n");
        return 1;
    }

    printf("\nDataset: Google ClusterData2019\n");
    printf("Valid jobs loaded: %d\n", totalJobs);

    printf("\nSelect workload size:\n");
    printf("1. Small  - 100 jobs\n");
    printf("2. Medium - 500 jobs\n");
    printf("3. Large  - 1000 jobs\n");

    printf("\nEnter choice: ");

    int choice;
    scanf("%d", &choice);

    switch (choice)
    {
        case 1:
            jobsToUse = 100;
            break;

        case 2:
            jobsToUse = 500;
            break;

        case 3:
            jobsToUse = 1000;
            break;

        default:
            printf("\nInvalid choice.\n");
            return 1;
    }

    /* Protect against a smaller dataset */
    if (jobsToUse > totalJobs)
    {
        jobsToUse = totalJobs;
    }

    /*
       Create identical copies.

       EFT copy will be sorted by finish time.
       FCFS copy keeps original dataset order.
    */
    for (i = 0; i < jobsToUse; i++)
    {
        eftJobs[i] = allJobs[i];
        fcfsJobs[i] = allJobs[i];
    }

    printf("\nJobs used for experiment: %d\n", jobsToUse);

    /* ----------------------------------
       GREEDY EFT
       ---------------------------------- */

    mergeSort(eftJobs, 0, jobsToUse - 1);

    scheduleEFT(eftJobs, jobsToUse);

    calculateMetrics(eftJobs, jobsToUse);


    /* ----------------------------------
       FCFS BASELINE
       ---------------------------------- */

    scheduleFCFS(fcfsJobs, jobsToUse);

    calculateMetrics(fcfsJobs, jobsToUse);


    return 0;
}