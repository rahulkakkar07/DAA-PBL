#ifndef JOB_H
#define JOB_H

typedef struct
{
    int jobID;

    long long googleCollectionID;
    int instanceIndex;

    double startTime;
    double finishTime;
    double executionTime;

    double deadline;
    double energyScore;

    long long machineID;
    int priority;
    int schedulingClass;

    double cpuRequest;
    double memoryRequest;

    int valid;
    int selected;

} Job;

#endif