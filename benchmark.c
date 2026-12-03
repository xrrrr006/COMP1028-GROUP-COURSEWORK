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
char buffer[DOC_BUFFER_SIZE];
int matches = 0;

for (int doc_id = 1; doc_id <= ir_max_document; doc_id++) {

    const char *path = get_document_path(doc_id);

    if (path == NULL) {
        break;
    }

    FILE *fp = fopen(path, "r");

    if (fp == NULL) {
        return -1;
    }

        int found = 0;

        while (fgets(buffer, sizeof(buffer), fp) != NULL && !found) {
            char *raw = strtok(buffer, TOKEN_DELIMITERS);

            while (raw != NULL) {
                char *token = normalize_token(raw);

                if (token != NULL) {
                    if (strcmp(token, word) == 0) {
                        found = 1;
                        free(token);
                        break;
                    }
                    free(token);
                }

                raw = strtok(NULL, TOKEN_DELIMITERS);
            }
        }

        matches += found;
        fclose(fp);
    }

    return matches;
}

void run_benchmark(const struct invertedindex *index)
{
    int linear_count = 0;
    int index_count = 0;
    char input[DOC_BUFFER_SIZE];
    char *word = NULL;

    printf("Enter benchmark keyword: ");

    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }

    if (fgets(input, sizeof(input), stdin) == NULL) {
        printf("Benchmark keyword input failed.\n");
        return;
    }

    char *raw = strtok(input, TOKEN_DELIMITERS);

    while (raw != NULL) {
        char *normalized = normalize_token(raw);

        if (normalized != NULL) {
            if (word != NULL) {
                free(normalized);
                free(word);
                printf("Please enter one benchmark keyword only.\n");
                return;
            }
            word = normalized;
        }

        raw = strtok(NULL, TOKEN_DELIMITERS);
    }

    if (word == NULL) {
        printf("Please enter a valid benchmark keyword.\n");
        return;
    }

    clock_t linear_start = clock();

    for (int i = 0; i < 100; i++) {
        linear_count = linear_search(word);

        if (linear_count < 0) {
            printf("Linear search failed.\n");
            free(word);
            return;
        }
    }

    clock_t linear_end = clock();
    clock_t index_start = clock();

    for (int i = 0; i < 100; i++) {
        const struct posting *post =
            index_lookup_postings(index, word);

        index_count = 0;

        while (post != NULL) {
            index_count++;
            post = post->next;
        }
    }

    clock_t index_end = clock();

    if (linear_count != index_count) {
        printf("Benchmark results do not match.\n");
        free(word);
        return;
    }

    printf("Keyword: %s\n", word);
    printf("Matching documents: %d\n", index_count);
    show_benchmark(linear_start, linear_end,
                   index_start, index_end);
    free(word);
}
