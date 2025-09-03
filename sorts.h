#ifndef SORTS_H_
#define SORTS_H_
#include <vector>
#include <iostream>
using namespace std;

void BubbleSort(vector<int> &vec, int first, int last)
{
    if (first < 0)
    {
        return;
    }
    if (first < last)
    {
        int size = last - first + 1;

        for (int i = 0; i < size - 1; i++)
        {
            for (int k = 0; k < size - i - 1; k++)
            {
                if (vec[k] > vec[k + 1])
                {
                    swap(vec[k], vec[k + 1]);
                }
            }
        }
    }
}

void InsertionSort(vector<int> &vec, int first, int last)
{
    if (first < 0)
    {
        return;
    }
    if (first < last)
    {
        int size = last - first + 1;

        for (int place = 1; place < size; place++)
        {
            int temp = vec[place];
            int i = place;
            while ((i > 0) && (vec[i - 1] > temp))
            {
                vec[i] = vec[i - 1];
                i--;
            }
            vec[i] = temp;
        }
    }
}

void Merge(vector<int> &vec, int first, int mid, int last)
{
    int size = last - first + 1;
    int *tmp_arr;
    tmp_arr = new int[size];
    int first1 = first;
    int last1 = mid;
    int first2 = mid + 1;
    int last2 = last;
    int index = 0;

    while ((first1 <= last1) && (first2 <= last2))
    {
        if (vec[first1] < vec[first2])
        {
            tmp_arr[index] = vec[first1];
            first1++;
        }
        else
        {
            tmp_arr[index] = vec[first2];
            first2++;
        }
        index++;
    }
    while (first1 <= last1)
    {
        tmp_arr[index] = vec[first1];
        first1++;
        index++;
    }
    while (first2 <= last2)
    {
        tmp_arr[index] = vec[first2];
        first2++;
        index++;
    }
    for (index = 0; index < size; index++)
    {
        vec[first] = tmp_arr[index];
        first++;
    }
    delete[] tmp_arr;
    tmp_arr = nullptr;
}

void MergeSort(vector<int> &vec, int first, int last)
{
    if (first < 0)
    {
        return;
    }
    if (first < last)
    {
        int mid = (first + last) / 2;
        MergeSort(vec, first, mid);
        MergeSort(vec, mid + 1, last);
        Merge(vec, first, mid, last);
    }
}

void IterativeMergeSort(vector<int> &vec, int first, int last)
{
    if (first < 0)
    {
        return;
    }
    if (first < last)
    {
        int size = last - first + 1;
        int *temp;
        temp = new int[size];
        int current_size = 1;

        for (int i = 0; i < first; i++)
        {
            temp[i] = vec[i];
        }

        while (current_size < size)
        {
            int first1 = first;
            int temp_index = first;
            int index1;
            int index2;

            while ((first1 + current_size) < size)
            {
                int first2 = first1 + current_size;
                int last1 = first2 - 1;
                int last2;
                index1 = first1;
                index2 = first2;

                if ((first2 + current_size - 1) < size)
                {
                    last2 = first2 + current_size - 1;
                }
                else
                {
                    last2 = size - 1;
                }

                while ((index1 <= last1) && (index2 <= last2))
                {
                    if (vec[index1] <= vec[index2])
                    {
                        temp[temp_index] = vec[index1];
                        index1++;
                    }
                    else
                    {
                        temp[temp_index] = vec[index2];
                        index2++;
                    }
                    temp_index++;
                }

                while (index1 <= last1)
                {
                    temp[temp_index] = vec[index1];
                    index1++;
                    temp_index++;
                }
                while (index2 <= last2)
                {
                    temp[temp_index] = vec[index2];
                    index2++;
                    temp_index++;
                }

                first1 = last2 + 1;
            }

            index1 = first1;
            while (temp_index < size)
            {
                temp[temp_index] = vec[index1];
                index1++;
                temp_index++;
            }
            
            for (int i = first; i < size; i++)
            {
                vec[i] = temp[i];
            }
            current_size = 2 * current_size;
        }
        delete[] temp;
        temp = nullptr;
    }
}

int Partition(vector<int> &vec, int first, int last)
{
 
    int pivot = vec[first];
    int count = 0;

    for (int i = first + 1; i <= last; i++) 
    {
        if (vec[i] <= pivot)
        {
            count++;
        }
    }
 
    int pivotIndex = first + count;
    swap(vec[pivotIndex], vec[first]);
    int left = first;
    int right = last;
 
    while ((left < pivotIndex) && (right > pivotIndex)) 
    {
 
        while (vec[left] <= pivot) 
        {
            left++;
        }
        while (vec[right] > pivot) 
        {
            right--;
        }
 
        if ((left < pivotIndex) && (right > pivotIndex)) 
        {
            swap(vec[left++], vec[right--]);
        }
    }
    return pivotIndex;
}
 
void QuickSort(vector<int> &vec, int first, int last)
{
    if (first < 0)
    {
        return;
    }
    if (first < last)
    {
        int pivot_index = Partition(vec, first, last);
        QuickSort(vec, first, pivot_index - 1);
        QuickSort(vec, pivot_index + 1, last);
    }
    
}

void ShellSort(vector<int> &vec, int first, int last)
{
    if (first < 0)
    {
        return;
    }
    if (first < last)
    {
        int size = last - first + 1;

        for (int gap = size / 2; gap > 0; gap = (gap == 2) ? 1 : int(gap / 2.2))
        {
            for (int i = gap; i < size; i++)
            {
                int tmp = vec[i];
                int j = i;
                for ( ; (j >= gap) && (tmp < vec[j - gap]); j -= gap)
                {
                    vec[j] = vec[j - gap];
                }
                vec[j] = tmp;
            }
        }
    }
}
#endif