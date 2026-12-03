#include <stdlib.h>
#include <string.h>
#include "search.h"
#include "file_tokenizer.h"

int search_documents(const struct invertedindex *index,
                     char query[],
                     searchresult results[],
                     int capacity)
{
    if (index == NULL || query == NULL ||
        results == NULL || capacity <= 0) {
        return -1;
    }

    int result_count = 0;
    int seen_count = 0;
    char seen[ir_max_queries][ir_word_size] = {{0}};

    char *raw = strtok(query, TOKEN_DELIMITERS);
    //1. splits the user's enter into separate words,

    while (raw != NULL) {
        char *word = normalize_token(raw);
        //2. standardizes each word

        if (word != NULL) {
            int duplicate = 0;

            for (int i = 0; i < seen_count; i++) {
                if (strcmp(seen[i], word) == 0) {
                    duplicate = 1;
                    break;
                }
            }
            // The "seen" array checks for repeated keywords, 
            //preventing repeated terms from being counted twice.

            if (!duplicate) {
                if (seen_count >= ir_max_queries) {
                    free(word);
                    return -1;
                }

                strcpy(seen[seen_count], word);
                seen_count++;

                const struct posting *post =
                    index_lookup_postings(index, word);

                while (post != NULL) {
                    Posting entry = {
                        post->document_id,
                        post->term_frequency
                    };
                    //For each posting, I store the document ID 
                    //and term frequency in my Posting structure, passing to add_posting

                    if (!add_postings(results,
                                      &result_count,
                                      capacity,
                                      &entry, 1)) {
                        free(word);
                        return -1;
                    }

                    post = post->next;
                }
            }

            free(word);
        }

        raw = strtok(NULL, TOKEN_DELIMITERS);
    }

    sortvalue(results, result_count);
    return result_count;
    //in the end,  "sortvalue" sorts the matching documents, 
    //and then returns the number of results.
}
