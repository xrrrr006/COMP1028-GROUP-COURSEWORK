#include <limits.h>
#include <string.h>
#include "inverted_index.h"
#include <stdlib.h>

static int bucket_number(const char word[]){
    int i;
    int bucket = 0;

    for(i = 0; word[i] != '\0';i++){
        bucket = (bucket * 31 + (unsigned char)word[i]) % ir_bucket_count;
    }
    return bucket;
}

static struct termnode *find_word(struct termnode *term,const char word[]){
    while (term != NULL && strcmp(term->word,word) != 0 ){
        term = term->next;
    }
    return term;
}

void index_init(struct invertedindex *index){
    int i;

    if (index == NULL) return;
    for (i = 0;i < ir_bucket_count;i++){
        index->buckets[i] = NULL;
    }
    index->term_count = 0;
    index->posting_count = 0;
}

int index_add_token(
    struct invertedindex *index,
    const char word[],
    int document_id)
{
    int bucket;
    struct termnode *term;
    struct posting *post = NULL;
    if(index == NULL || word == NULL || word[0] == '\0') return 0;
    if (document_id < 1 || document_id > ir_max_document) return 0;
    if (strlen(word) >= ir_word_size) return 0;

bucket = bucket_number(word);
term = find_word(index->buckets[bucket],word);
if (term != NULL) post = term->post_head;
    while(post != NULL && post->document_id != document_id){
    post = post->next;
}

if (post != NULL) {
    if (post->term_frequency == INT_MAX) return 0;
    post->term_frequency++;
    return 1;
}


if (index->posting_count == INT_MAX ||
    (term == NULL && index->term_count == INT_MAX)) {
    return 0;
}

struct termnode *new_term = NULL;

if (term == NULL) {
    new_term = malloc(sizeof(struct termnode));

    if (new_term == NULL) {
        return 0;
    }

    strcpy(new_term->word, word);
    new_term->post_head = NULL;
    new_term->next = NULL;
}

post = malloc(sizeof(struct posting));

if (post == NULL) {
    free(new_term);
    return 0;
}

post->document_id = document_id;
post->term_frequency = 1;

if (new_term != NULL) {
    term = new_term;
    term->next = index->buckets[bucket];
    index->buckets[bucket] = term;
    index->term_count++;
}

post->next = term->post_head;
term->post_head = post;

index->posting_count++;

return 1;

}
const struct posting *index_lookup_postings(const struct invertedindex *index,const char word[]) {
    struct termnode *term;
    if (index == NULL || word ==NULL || word[0] == '\0')return 0;
    term = find_word(index->buckets[bucket_number(word)], word);
    if (term == NULL) {
        return 0;
    }else {
        return term->post_head;
    }
}


void index_destroy(struct invertedindex *index)
{
    if (index == NULL) {
        return;
    }

    for (int i = 0; i < ir_bucket_count; i++) {

        struct termnode *term = index->buckets[i];

        while (term != NULL) {

            struct posting *post = term->post_head;

            while (post != NULL) {
                struct posting *next_post = post->next;
                free(post);
                post = next_post;
            }

            struct termnode *next_term = term->next;
            free(term);
            term = next_term;
        }
    }

    index_init(index);
}
