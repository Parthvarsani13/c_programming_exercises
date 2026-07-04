#include "header.h"

// rev an array in place
void rev_array(uint8_t *arr, size_t arr_size)
{
    if (arr == NULL)
    {
        return;
    }

    uint8_t left = 0;
    uint8_t right = arr_size - 1;

    while (left < right)
    {
        uint8_t temp = arr[left];
        arr[left] = arr[right];
        arr[right] = temp;

        left++;
        right--;
    }

    return;
}

// find max & min onepass
void min_max(uint8_t *arr, size_t arr_size, uint8_t *min, uint8_t *max)
{
    if (arr == NULL || min == NULL || max == NULL)
    {
        return;
    }

    uint8_t min_val = arr[0];
    uint8_t max_val = arr[0];

    for (size_t i = 1; i < arr_size; i++)
    {
        if (arr[i] > max_val)
        {
            max_val = arr[i];
        }

        if (arr[i] < min_val)
        {
            min_val = arr[i];
        }
    }

    *min = min_val;
    *max = max_val;

    return;
}

// 2 num sum = target
void sum_of_2(uint8_t *arr, size_t arr_size, uint8_t target, uint8_t *ele_a, uint8_t *ele_b)
{
    if (arr == NULL || ele_a == NULL || ele_b == NULL)
    {
        return;
    }

    for (size_t i = 0; i < arr_size; i++)
    {
        if ((arr[i] + arr[i + 1]) == target)
        {
            *ele_a = arr[i];
            *ele_b = arr[i + 1];

            return;
        }
    }

    return;
}

// move zeros to end

void custom_arr(uint8_t *arr, size_t arr_size)
{
    if (arr == NULL)
    {
        return;
    }

    uint8_t write = 0;

    for (size_t i = 0; i < arr_size; i++)
    {
        if (arr[i] != 0)
        {
            arr[write++] = arr[i];
        }
    }

    for (size_t i = write; i < arr_size; i++)
    {
        arr[i] = 0;
    }

    return;
}

// rotate array by k position
void rotate_arr(uint8_t *arr, size_t arr_size)
{
    if(arr == NULL)
    {
        return ;
    }

    
}