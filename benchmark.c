#include <stdio.h>
#include <time.h>

void show_benchmark(clock_t linear_start, clock_t linear_end, clock_t index_start, clock_t index_end)
{
    double linear_time;
    double index_time;

    linear_time = (double)(linear_end - linear_start) / CLOCKS_PER_SEC;
    index_time = (double)(index_end - index_start) / CLOCKS_PER_SEC;

    printf("Resut:\n");
    printf("Linear Time: %fs\n", linear_time);
    printf("Index Time: %fs\n", index_time);

    if (linear_time < index_time)
    {
        printf("Linear scan is faster.\n");
    }
    else if (index_time < linear_time)
    {
        printf("Index Search is faster.\n");
    }
    else
    {
        printf("Both take same time.\n");
    }


}
