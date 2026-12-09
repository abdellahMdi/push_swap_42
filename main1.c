#include <stdio.h>
#include <string.h>

void    swap(int *a, int *b)
{
    int tmp;

    tmp = *a;
    *a = *b;
    *b = tmp;
}

int *echange_sort(int *arr, int size)
{
    int i;
    int j;

    i = 0;
    while (i < size - 1)
    {
        j = i + 1;
        while (j < size) 
        {
            if (arr[i] > arr[j])
                swap(&arr[i], &arr[j]);
            j++;
        }
        i++;
    }
    return (arr);
}

void    selection_sort(int  *arr, int size)
{
    int i;
    int j;
    int min;

    i = 0;
    while (i < size - 1)
    {
        min = i;
        j = i + 1;
        while (j < size)
        {
            if (arr[j] < arr[min])
                min = j;
            j++;
        }
        if (min != i)
            swap(&arr[i], &arr[min]);
        i++;
    }
}

int *bubbel_sort(int *arr, int size)
{
    int i;
    int j;

    i = 0;
    while (i < size)
    {
        j = 0;
        while (j < size - 1)
        {
            if (arr[j] > arr[j + 1])
                swap(&arr[j], &arr[j + 1]);
            j++;
        }
        i++;
    }
    return (arr);
}

int *insertion_sort(int *arr, int size)
{
    int i;
    int j;

    i = 0;
    while (i < size)
    {
        j = 0;
        while (j < size)
        {
            if (arr[j] > arr[i])
                swap(&arr[j], &arr[i]);
            j++;
        }
        i++;
    }
    return (arr);
}

int	partiton(int *arr, int first_box, int last_box)
{
    int	pivot;
    int	i;
    int j;

    i = first_box - 1;
    pivot = arr[last_box];
    j = first_box;
    while (j < last_box)
    {
        if (arr[j] <= pivot)
        {
            i++;
            swap(&arr[j], &arr[i]);
        }
        j++;
    }
    i++;
    swap(&arr[i], &arr[last_box]);

	return (i);
}

void	quick_sort(int *arr, int first_box, int last_box)
{
	int	i;

    if (first_box >= last_box)
        return ;
	i = partiton(arr, first_box, last_box);
    quick_sort(arr, first_box, i - 1);
	quick_sort(arr, i + 1, last_box);
}
int main()
{
    int arr[17] = {10, 9, 8, 7, 6, 5, 4, 3, 2, 1, 199, 122, 21, 51,3, 4,0};
    int *arr1;

    int i;

    i = 0;
    quick_sort(arr, 0, 16);
    while (i < 17)
        printf("%d\n", arr[i++]);
    return (0);
}
