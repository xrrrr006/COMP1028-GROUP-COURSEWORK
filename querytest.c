#include <stdio.h>
#include <string.h>
#include "search.h"
#include <ctype.h>

typedef struct {
    const char *word; const Posting *postings; int posting_count;
} Mockentry;
int main(void)
{
    Posting solar[] = {{1, 2}, {2, 1}};
    Posting energy[] = {{1, 3}, {2, 3}};
    
    Posting wind[] = {{1, 1}, {2, 1}};
    Posting renewable[] = {{1, 1}, {2, 2}};
    Posting computer[] = {{3, 1}};
    Posting science[] = {{3, 1}};

    Mockentry mock_index[] = {
    {"solar", solar, 2},
    {"energy", energy, 2},
    {"wind", wind, 2},
    {"renewable", renewable, 2},
    {"computer", computer, 1},
    {"science", science, 1}
    };

    searchresult results[3] = {0};
    int result_count = 0;
    int capacity = sizeof(results) / sizeof(results[0]);

    char query[200000];

    printf("Enter query: ");
    if (fgets(query, sizeof(query), stdin) == NULL) {
        return 1;
    }
    
    for (int i = 0; query[i] != '\0'; i++) {
        query[i] = (char)tolower((unsigned char)query[i]);
    }

    char *word = strtok(query, " \t\r\n,.;:!?()-");
    if (word == NULL) {
        printf("empty query!\n");
        return 0;
    }

    int term_count = sizeof(mock_index) / sizeof(mock_index[0]);
    int seen[sizeof(mock_index) / sizeof(mock_index[0])] = {0};

    while (word != NULL) {
        for(int i = 0; i < term_count; i++) {
            if (strcmp(word, mock_index[i].word) == 0 && seen[i] == 0) {
                if(!add_postings(results, &result_count, capacity, mock_index[i].postings, mock_index[i].posting_count)) {
                    printf("error: result capacity exceeded!\n");
                    return 1;
                }
                seen[i] = 1;
                break;
            }
        }

        word = strtok(NULL, " \t\r\n,.;:!?()-");
    }

    if (result_count == 0) {
        printf("no result found.\n");
        return 0;
    }
    sortvalue(results, result_count);

    int top_k;
    int display_count;
    printf("enter Top K: ");

    if (scanf("%d", &top_k) != 1 || top_k <= 0) {
        printf("invalid Top K! \n");
        return 1;
    }
    if (top_k < result_count) {
        display_count = top_k;
    }
    else {
        display_count = result_count;
    }

    for (int i = 0; i < display_count; i++) {
        printf("Rank %d: Doc %d, Score %d\n",
               i + 1,
               results[i].doc_number,
               results[i].score);
    }

    return 0;
}