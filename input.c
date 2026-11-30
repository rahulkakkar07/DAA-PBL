#include <stdio.h>
#include <string.h>
#include "job.h"

/* Validate one job */
int validateJob(Job job)
{
    if (job.startTime < 0 ||
        job.finishTime <= job.startTime ||
        job.executionTime <= 0 ||
        job.deadline < 0 ||
        job.energyScore < 0 ||
        job.cpuRequest < 0 ||
        job.memoryRequest < 0)
    {
        return 0;
    }

    return 1;
}


/* Read jobs from Google ClusterData CSV */
int loadJobsFromCSV(const char *filename, Job jobs[], int maxJobs)
{
    FILE *file;
    char line[1024];

    int count = 0;

    file = fopen(filename, "r");

    if (file == NULL)
    {
        printf("Error: Could not open %s\n", filename);
        return 0;
    }

    /* Skip CSV header */
    fgets(line, sizeof(line), file);

    while (fgets(line, sizeof(line), file) != NULL &&
           count < maxJobs)
    {
        Job job;

        int fieldsRead = sscanf(
            line,
            "%d,%lld,%d,%lf,%lf,%lf,%lf,%lf,%lld,%d,%d,%lf,%lf",
            &job.jobID,
            &job.googleCollectionID,
            &job.instanceIndex,
            &job.startTime,
            &job.finishTime,
            &job.executionTime,
            &job.deadline,
            &job.energyScore,
            &job.machineID,
            &job.priority,
            &job.schedulingClass,
            &job.cpuRequest,
            &job.memoryRequest
        );

        if (fieldsRead == 13)
        {
            job.valid = validateJob(job);
            job.selected = 0;

            if (job.valid == 1)
            {
                jobs[count] = job;
                count++;
            }
        }
    }

    fclose(file);

    return count;
}