#include <stdio.h>
#include "job.h"

/*
    Greedy Earliest Finish Time (EFT) Scheduler

    IMPORTANT:
    The jobs passed to this function must already
    be sorted by ascending finish time.
*/
void scheduleEFT(Job jobs[], int n)
{
    int i;
    double lastFinishTime = 0.0;

    for (i = 0; i < n; i++)
    {
        jobs[i].selected = 0;

        /*
            Select the job if it does not overlap
            with the previously selected job.
        */
        if (jobs[i].startTime >= lastFinishTime)
        {
            jobs[i].selected = 1;
            lastFinishTime = jobs[i].finishTime;
        }
    }
}


/*
    First-Come, First-Served (FCFS) Scheduler

    Jobs are considered in their original
    dataset order. No sorting is performed.
*/
void scheduleFCFS(Job jobs[], int n)
{
    int i;
    double lastFinishTime = 0.0;

    for (i = 0; i < n; i++)
    {
        jobs[i].selected = 0;

        if (jobs[i].startTime >= lastFinishTime)
        {
            jobs[i].selected = 1;
            lastFinishTime = jobs[i].finishTime;
        }
    }
}


/*
    Display selected jobs.

    We limit the display so that large experiments
    do not print hundreds of lines.
*/
void displaySelectedJobs(Job jobs[], int n, int displayLimit)
{
    int i;
    int displayed = 0;

    printf("\nSelected Jobs:\n");
    printf("---------------------------------------------\n");
    printf("Job ID\tStart\t\tFinish\n");
    printf("---------------------------------------------\n");

    for (i = 0; i < n; i++)
    {
        if (jobs[i].selected == 1)
        {
            if (displayed < displayLimit)
            {
                printf(
                    "%d\t%.2f\t%.2f\n",
                    jobs[i].jobID,
                    jobs[i].startTime,
                    jobs[i].finishTime
                );
            }

            displayed++;
        }
    }

    if (displayed > displayLimit)
    {
        printf(
            "... %d additional selected jobs not displayed.\n",
            displayed - displayLimit
        );
    }

    printf("---------------------------------------------\n");
}