
#include <stdio.h>
#include "inverted_index.h"

int main(void)
{
    struct invertedindex index;
    index_init(&index);

    if (!index_add_token(&index, "solar", 1) ||
        !index_add_token(&index, "solar", 1) ||
        !index_add_token(&index, "solar", 2)) {
        printf("Insert failed!\n");
        index_destroy(&index);
        return 1;
    }

    const struct posting *post =
        index_lookup_postings(&index, "solar");

    while (post != NULL) {
        printf("Doc %d, Frequency %d\n",
               post->document_id,
               post->term_frequency);
        post = post->next;
    }

    printf("Terms: %d\n", index.term_count);
    printf("Postings: %d\n", index.posting_count);

    index_destroy(&index);
    return 0;
}
