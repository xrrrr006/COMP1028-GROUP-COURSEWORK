#ifndef SEARCH_H
#define SEARCH_H

int calculate_score(int frequency1, int frequency2);

typedef struct {
    int doc_number;
    int score;
} searchresult;
void sortvalue(searchresult results[], int count);
#endif


typedef struct {
    int doc_number;
    int frequency;
} Posting;
int add_postings(searchresult results[], int *result_count, int capacity, const Posting postings[], int posting_count);