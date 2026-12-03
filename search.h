#ifndef SEARCH_H
#define SEARCH_H

typedef struct {
    int doc_number;
    int score;
} searchresult;

typedef struct {
    int doc_number;
    int frequency;
} Posting;

int calculate_score(int frequency1, int frequency2);

void sortvalue(searchresult results[], int count);

int add_postings(searchresult results[], int *result_count, int capacity, const Posting postings[], int posting_count);

struct invertedindex;

int search_documents(const struct invertedindex *index,
                     char query[],
                     searchresult results[],
                     int capacity);

#endif




