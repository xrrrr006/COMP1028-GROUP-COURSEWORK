#ifndef inverted_index_H
#define inverted_index_H
#include "ir_common.h"
#define ir_bucket_count 257

struct invertedindex {
    struct termnode *buckets[ir_bucket_count];
    int term_count;
    int posting_count;
};

struct posting {
    int document_id;
    int term_frequency;
    struct posting *next;
};

struct termnode {
    char word[ir_word_size];
    struct posting *post_head;
    struct termnode *next;
};

void index_init(struct invertedindex *index);

int index_add_token(
    struct invertedindex *index,
    const char word[],
    int document_id
);

const struct posting *index_lookup_postings(
    const  struct invertedindex *index,
    const char word[]
);

void index_destroy(struct invertedindex *index);

#endif