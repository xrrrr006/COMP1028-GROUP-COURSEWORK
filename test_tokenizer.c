#include <stdio.h>
#include "file_tokenizer.h"

void add_term_to_index(const char *token, int doc_id)
{
    printf("[DEBUG] doc_id=%d token=|%s|\n", doc_id, token);
}


int main(void)
{
    int total_words = 0;

    printf("===== Loading document collection =====\n");
    int doc_count = load_document_collection("filelist.txt", &total_words);

    printf("\n===== Collection statistics =====\n");
    printf("Documents loaded: %d\n", doc_count);
    printf("Total valid terms: %d\n", total_words);

    return 0;
}
