#include "job.h"

/* Merges two sorted parts of the jobs array */
void merge(Job jobs[], int left, int mid, int right)
{
    int i, j, k;

    int n1 = mid - left + 1;
    int n2 = right - mid;

    Job leftArray[n1];
    Job rightArray[n2];

    for (i = 0; i < n1; i++)
    {
        leftArray[i] = jobs[left + i];
    }

    for (j = 0; j < n2; j++)
    {
        rightArray[j] = jobs[mid + 1 + j];
    }

    i = 0;
    j = 0;
    k = left;

    while (i < n1 && j < n2)
    {
        if (leftArray[i].finishTime <= rightArray[j].finishTime)
        {
            jobs[k] = leftArray[i];
            i++;
        }
        else
        {
            jobs[k] = rightArray[j];
            j++;
        }

        k++;
    }

    while (i < n1)
    {
        jobs[k] = leftArray[i];
        i++;
        k++;
    }

    while (j < n2)
    {
        jobs[k] = rightArray[j];
        j++;
        k++;
    }
}


/* Sorts jobs in ascending order of finish time */
void mergeSort(Job jobs[], int left, int right)
{
    if (left < right)
    {
        int mid = left + (right - left) / 2;

        mergeSort(jobs, left, mid);
        mergeSort(jobs, mid + 1, right);

        merge(jobs, left, mid, right);
    }
}