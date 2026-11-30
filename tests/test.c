#include <stdio.h>
#include "../job.h"

/* =================================================
   PROJECT FUNCTION DECLARATIONS
   ================================================= */

void mergeSort(Job jobs[], int left, int right);
void scheduleEFT(Job jobs[], int n);
int validateJob(Job job);


/* =================================================
   HELPER FUNCTION
   Count selected jobs
   ================================================= */

int countSelected(Job jobs[], int n)
{
    int count = 0;
    int i;

    for (i = 0; i < n; i++)
    {
        if (jobs[i].selected == 1)
        {
            count++;
        }
    }

    return count;
}


/* =================================================
   HELPER FUNCTION
   Count deadline violations
   ================================================= */

int countDeadlineViolations(Job jobs[], int n)
{
    int count = 0;
    int i;

    for (i = 0; i < n; i++)
    {
        if (jobs[i].selected == 1 &&
            jobs[i].finishTime > jobs[i].deadline)
        {
            count++;
        }
    }

    return count;
}


/* =================================================
   T1 - NORMAL CASE

   Mixture of compatible and overlapping jobs.

   Expected selected jobs:
   J1, J3, J5

   Expected completed jobs:
   3

   Expected deadline violations:
   1
   ================================================= */

void testT1()
{
    Job jobs[5] = {

        {1, 0, 0,
         1.0, 4.0, 3.0,
         5.0, 20.0,
         0, 100, 0,
         0.10, 0.20,
         1, 0},

        {2, 0, 0,
         3.0, 5.0, 2.0,
         6.0, 15.0,
         0, 100, 0,
         0.10, 0.20,
         1, 0},

        {3, 0, 0,
         4.0, 7.0, 3.0,
         7.0, 25.0,
         0, 100, 0,
         0.10, 0.20,
         1, 0},

        {4, 0, 0,
         6.0, 8.0, 2.0,
         10.0, 18.0,
         0, 100, 0,
         0.10, 0.20,
         1, 0},

        {5, 0, 0,
         7.0, 9.0, 2.0,
         8.0, 12.0,
         0, 100, 0,
         0.10, 0.20,
         1, 0}
    };

    int n = 5;

    mergeSort(jobs, 0, n - 1);

    scheduleEFT(jobs, n);

    if (countSelected(jobs, n) == 3 &&
        jobs[0].jobID == 1 &&
        jobs[0].selected == 1 &&
        jobs[2].jobID == 3 &&
        jobs[2].selected == 1 &&
        jobs[4].jobID == 5 &&
        jobs[4].selected == 1 &&
        countDeadlineViolations(jobs, n) == 1)
    {
        printf("T1 Normal Case               : PASS\n");
    }
    else
    {
        printf("T1 Normal Case               : FAIL\n");
    }
}


/* =================================================
   T2 - EXACT BOUNDARY

   Job 2 starts exactly when Job 1 finishes.

   Expected:
   Both jobs should be selected.
   ================================================= */

void testT2()
{
    Job jobs[2] = {

        {1, 0, 0,
         1.0, 4.0, 3.0,
         5.0, 10.0,
         0, 100, 0,
         0.10, 0.20,
         1, 0},

        {2, 0, 0,
         4.0, 7.0, 3.0,
         8.0, 10.0,
         0, 100, 0,
         0.10, 0.20,
         1, 0}
    };

    int n = 2;

    mergeSort(jobs, 0, n - 1);

    scheduleEFT(jobs, n);

    if (countSelected(jobs, n) == 2)
    {
        printf("T2 Exact Boundary            : PASS\n");
    }
    else
    {
        printf("T2 Exact Boundary            : FAIL\n");
    }
}


/* =================================================
   T3 - ALL JOBS OVERLAP

   Every job conflicts with the earliest
   finishing selected job.

   Expected:
   Only one job should be selected.
   ================================================= */

void testT3()
{
    Job jobs[4] = {

        {1, 0, 0,
         1.0, 10.0, 9.0,
         12.0, 10.0,
         0, 100, 0,
         0.10, 0.20,
         1, 0},

        {2, 0, 0,
         2.0, 8.0, 6.0,
         10.0, 10.0,
         0, 100, 0,
         0.10, 0.20,
         1, 0},

        {3, 0, 0,
         3.0, 7.0, 4.0,
         9.0, 10.0,
         0, 100, 0,
         0.10, 0.20,
         1, 0},

        {4, 0, 0,
         4.0, 6.0, 2.0,
         8.0, 10.0,
         0, 100, 0,
         0.10, 0.20,
         1, 0}
    };

    int n = 4;

    mergeSort(jobs, 0, n - 1);

    scheduleEFT(jobs, n);

    if (countSelected(jobs, n) == 1)
    {
        printf("T3 All Overlap               : PASS\n");
    }
    else
    {
        printf("T3 All Overlap               : FAIL\n");
    }
}


/* =================================================
   T4 - NO JOBS

   Input contains zero jobs.

   Expected:
   Scheduler handles empty input safely.
   ================================================= */

void testT4()
{
    Job jobs[1];

    int n = 0;

    scheduleEFT(jobs, n);

    if (countSelected(jobs, n) == 0)
    {
        printf("T4 No Jobs                   : PASS\n");
    }
    else
    {
        printf("T4 No Jobs                   : FAIL\n");
    }
}


/* =================================================
   T5 - INVALID INTERVAL

   Finish time is smaller than start time.

   This test uses the ACTUAL validateJob()
   function from input.c.

   Expected:
   validateJob() returns 0.
   ================================================= */

void testT5()
{
    Job job = {

        1, 0, 0,

        5.0,      /* Start time */

        3.0,      /* INVALID: finish <= start */

        -2.0,     /* Invalid execution time */

        6.0,
        10.0,

        0, 100, 0,

        0.10,
        0.20,

        0,
        0
    };

    if (validateJob(job) == 0)
    {
        printf("T5 Invalid Interval          : PASS\n");
    }
    else
    {
        printf("T5 Invalid Interval          : FAIL\n");
    }
}


/* =================================================
   T6 - NEGATIVE VALUES

   Negative start time, deadline and energy.

   This test also uses the ACTUAL
   validateJob() function from input.c.

   Expected:
   validateJob() returns 0.
   ================================================= */

void testT6()
{
    Job job = {

        1, 0, 0,

        -2.0,     /* INVALID start time */

        4.0,

        6.0,

        -1.0,     /* INVALID deadline */

        -5.0,     /* INVALID energy score */

        0, 100, 0,

        0.10,
        0.20,

        0,
        0
    };

    if (validateJob(job) == 0)
    {
        printf("T6 Negative Values           : PASS\n");
    }
    else
    {
        printf("T6 Negative Values           : FAIL\n");
    }
}


/* =================================================
   T7 - DEADLINE MISS

   Job is compatible and selected,
   but finishes after its deadline.

   Start    = 1
   Finish   = 8
   Deadline = 5

   Expected:
   Selected = yes
   Deadline violations = 1
   ================================================= */

void testT7()
{
    Job jobs[1] = {

        {1, 0, 0,

         1.0,
         8.0,
         7.0,

         5.0,

         10.0,

         0, 100, 0,

         0.10,
         0.20,

         1,
         0}
    };

    scheduleEFT(jobs, 1);

    if (jobs[0].selected == 1 &&
        countDeadlineViolations(jobs, 1) == 1)
    {
        printf("T7 Deadline Miss             : PASS\n");
    }
    else
    {
        printf("T7 Deadline Miss             : FAIL\n");
    }
}


/* =================================================
   T8 - SAME FINISH TIME

   Two jobs have identical finish times.

   Our Merge Sort uses <= during merging,
   making it stable.

   Therefore equal-finish jobs should remain
   in their original relative order.

   Expected order:
   J1, J2, J3
   ================================================= */

void testT8()
{
    Job jobs[3] = {

        {1, 0, 0,
         1.0, 5.0, 4.0,
         6.0, 10.0,
         0, 100, 0,
         0.10, 0.20,
         1, 0},

        {2, 0, 0,
         2.0, 5.0, 3.0,
         6.0, 10.0,
         0, 100, 0,
         0.10, 0.20,
         1, 0},

        {3, 0, 0,
         5.0, 8.0, 3.0,
         9.0, 10.0,
         0, 100, 0,
         0.10, 0.20,
         1, 0}
    };

    int n = 3;

    mergeSort(jobs, 0, n - 1);

    if (jobs[0].jobID == 1 &&
        jobs[1].jobID == 2 &&
        jobs[2].jobID == 3)
    {
        printf("T8 Same Finish Time          : PASS\n");
    }
    else
    {
        printf("T8 Same Finish Time          : FAIL\n");
    }
}


/* =================================================
   MAIN TEST DRIVER
   ================================================= */

int main()
{
    printf("\n");
    printf("=============================================\n");
    printf("       AUTOMATED TEST SUITE\n");
    printf("=============================================\n\n");

    testT1();
    testT2();
    testT3();
    testT4();
    testT5();
    testT6();
    testT7();
    testT8();

    printf("\n");
    printf("=============================================\n");
    printf("              TESTING COMPLETE\n");
    printf("=============================================\n");

    return 0;
}