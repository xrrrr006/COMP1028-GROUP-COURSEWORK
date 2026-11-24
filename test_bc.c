
#include <stdio.h>
#include "file_tokenizer.h"
#include "search.h"

int main(void)
{
    struct invertedindex index;
    index_init(&index);

    int total_words = 0;

    int doc_count = load_document_collection(
        "filelist.txt", &total_words, &index
    );

    if (doc_count <= 0) {
        printf("Failed to load documents.\n");
        index_destroy(&index);
        return 1;
    }

    searchresult results[ir_max_document] = {0};
    int result_count = 0;
    int capacity = ir_max_document;

    const char *query_terms[] = {"solar", "energy"};

    for (int i = 0; i < 2; i++) {

        const struct posting *post =
            index_lookup_postings(&index, query_terms[i]);

        while (post != NULL) {

            Posting entry = {
                post->document_id,
                post->term_frequency
            };

            if (!add_postings(results, &result_count,
                              capacity, &entry, 1)) {
                printf("Result capacity exceeded.\n");
                index_destroy(&index);
                return 1;
            }

            post = post->next;
        }
    }

    sortvalue(results, result_count);

    printf("Search results for: solar energy\n");

    for (int i = 0; i < result_count; i++) {
        printf("Rank %d: Doc %d, Score %d\n",
               i + 1,
               results[i].doc_number,
               results[i].score);
    }

    index_destroy(&index);

    return 0;
}
