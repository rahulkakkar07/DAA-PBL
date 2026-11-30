#include <stdio.h>
#include "job.h"

/*
    Calculates and displays scheduling metrics
    for the selected jobs.
*/
void calculateMetrics(Job jobs[], int n)
{
    int i;

    int completedJobs = 0;
    int rejectedJobs = 0;
    int deadlineViolations = 0;

    double totalExecutionTime = 0.0;
    double totalEnergyScore = 0.0;

    /*
        Examine every job after the scheduling
        algorithm has marked it selected/rejected.
    */
    for (i = 0; i < n; i++)
    {
        if (jobs[i].selected == 1)
        {
            completedJobs++;

            totalExecutionTime += jobs[i].executionTime;
            totalEnergyScore += jobs[i].energyScore;

            /*
                Deadline is our derived experimental SLA.

                A violation occurs if the selected job
                finishes after its deadline.
            */
            if (jobs[i].finishTime > jobs[i].deadline)
            {
                deadlineViolations++;
            }
        }
        else
        {
            rejectedJobs++;
        }
    }

    printf("\n---------------------------------------------\n");
    printf("              SCHEDULING METRICS\n");
    printf("---------------------------------------------\n");

    printf("Input Jobs             : %d\n", n);

    printf(
        "Completed Jobs         : %d\n",
        completedJobs
    );

    printf(
        "Rejected Jobs          : %d\n",
        rejectedJobs
    );

    printf(
        "Deadline Violations    : %d\n",
        deadlineViolations
    );

    printf(
        "Total Execution Time   : %.2f seconds\n",
        totalExecutionTime
    );

    printf(
        "Total Energy Score     : %.6f\n",
        totalEnergyScore
    );

    /*
        Completion rate:
        percentage of input jobs successfully selected.
    */
    if (n > 0)
    {
        printf(
            "Completion Rate        : %.2f%%\n",
            ((double)completedJobs / n) * 100.0
        );
    }

    /*
        Normalized metrics allow fairer comparison
        when EFT and FCFS complete different
        numbers of jobs.
    */
    if (completedJobs > 0)
    {
        printf(
            "Avg Execution / Job    : %.2f seconds\n",
            totalExecutionTime / completedJobs
        );

        printf(
            "Energy Score / Job     : %.6f\n",
            totalEnergyScore / completedJobs
        );
    }

    printf("---------------------------------------------\n");
}