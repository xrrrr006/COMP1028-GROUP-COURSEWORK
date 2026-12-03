
#include <stdio.h>
#include "file_tokenizer.h"

int main(void)
{
    struct invertedindex index;
    index_init(&index);

    int total_words = 0;

    int doc_count = load_document_collection(
        "filelist.txt", &total_words, &index
    );

    printf("Documents: %d\n", doc_count);
    printf("Total words: %d\n", total_words);
    printf("Unique terms: %d\n", index.term_count);
    printf("Total postings: %d\n", index.posting_count);

    const struct posting *post =
        index_lookup_postings(&index, "solar");

    printf("\nSearch for solar:\n");

    while (post != NULL) {
        printf("Doc %d, Frequency %d\n",
               post->document_id,
               post->term_frequency);

        post = post->next;
    }

    index_destroy(&index);

    return 0;
}
