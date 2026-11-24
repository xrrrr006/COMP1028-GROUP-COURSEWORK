#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>
#include "file_tokenizer.h"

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

//lecture7和9 字符串和文件处理和clock
int linear_search(const char *word)
{
    FILE *list = fopen("filelist.txt", "r");
    if (list == NULL) return -1;

    char path[256];
    char raw[256];
    int matches = 0;

    while (fscanf(list, "%255s", path) == 1) {
        FILE *fp = fopen(path, "r");
        if (fp == NULL) {
            fclose(list);
            return -1;
        }

        int found = 0;

        while (fscanf(fp, "%255s", raw) == 1) {
            char *token = normalize_token(raw);

            if (token != NULL) {
                if (strcmp(token, word) == 0) {
                    found = 1;
                    free(token);
                    break;
                }
                free(token);
            }
        }

        matches += found;
        fclose(fp);
    }

    fclose(list);
    return matches;
}

void run_benchmark(const struct invertedindex *index)
{
    int linear_count = 0;
    int index_count = 0;

    clock_t linear_start = clock();

    for (int i = 0; i < 100; i++) {
        linear_count = linear_search("solar");

        if (linear_count < 0) {
            printf("Linear search failed.\n");
            return;
        }
    }

    clock_t linear_end = clock();
    clock_t index_start = clock();

    for (int i = 0; i < 100; i++) {
        const struct posting *post =
            index_lookup_postings(index, "solar");

        index_count = 0;

        while (post != NULL) {
            index_count++;
            post = post->next;
        }
    }

    clock_t index_end = clock();

    if (linear_count != index_count) {
        printf("Benchmark results do not match.\n");
        return;
    }

    printf("Matching documents: %d\n", index_count);
    show_benchmark(linear_start, linear_end,
                   index_start, index_end);
}
