#include "search.h"

int calculate_score(int frequency1, int frequency2) {
    return frequency1 + frequency2;
}


//explain how to cumulate relevant score
int add_postings(searchresult results[], int *result_count, int capacity,
                  const Posting postings[], int posting_count)
{
    for (int i = 0; i < posting_count; i++) {

        int found = -1;

        for (int j = 0; j < *result_count; j++) {
            if (results[j].doc_number == postings[i].doc_number) {
                found = j;
                break;
            }
        }

        if (found >= 0) {
            results[found].score += postings[i].frequency;
        }
        else{
            if (*result_count >= capacity) {
                return 0;
            }
            results[*result_count].doc_number = postings[i].doc_number;
            results[*result_count].score     = postings[i].frequency;
            (*result_count)++;
        }
    }
    return 1;
}