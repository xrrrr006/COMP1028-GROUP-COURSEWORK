#include <stdio.h>
#include "file_tokenizer.h"
#include "search.h"

void show_report(int document_count, int total_words,
                 int unique_words, int index_unique_words,
                 int total_postings);

void save_report(int document_count, int total_words,
                 int unique_words, int index_unique_words,
                 int total_postings);

void run_benchmark(const struct invertedindex *index);

int main()
{
    int choice=0;
    struct invertedindex index;
    index_init(&index);

    int doc_count = 0;
    int total_words = 0;

    do
    {
        printf("Welcome! What do you want to do?\n");
        printf("1. Load Collection (builds index)\n");
        printf("2. Rebuild Index\n");
        printf("3. Show Statistics\n");
        printf("4. Search Documents\n");
        printf("5. Save Report\n");
        printf("6. Run Benchmark\n");
        printf("7. Show Document Statistics\n");
        printf("-1. Exit\n");

        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1) {
            printf("You've entered invalid choice, please try again.\n");

            int c;
            while ((c = getchar()) != '\n' && c != EOF) {
            }
            if (c == EOF) {
              break;
            }
            continue; 
        }

        switch (choice)
        {
          case 1:
            index_destroy(&index);
            index_init(&index);
            total_words = 0;
            doc_count = load_document_collection("filelist.txt", &total_words, &index);
            printf("Documents loaded and index built: %d\n", doc_count);
            break;

          case 2:
            index_destroy(&index);
            index_init(&index);
            total_words = 0;
            doc_count = load_document_collection("filelist.txt", &total_words, &index);
            printf("Index rebuilt. Documents loaded: %d\n", doc_count);
            break;

          case 3:
            if (doc_count == 0) {
                printf("Please load documents first.\n");
                break;
            }

            show_report(doc_count, total_words,
                        index.term_count, index.term_count,
                        index.posting_count);
            break;

          case 4: {
            if (doc_count == 0) {
            printf("Please load documents first.\n");
            break;
            }

            char query[5200];
            searchresult results[ir_max_document];
            int top_k;

            printf("Enter query: ");

            int c;
            while ((c = getchar()) != '\n' && c != EOF) {
            }

            if (fgets(query, sizeof(query), stdin) == NULL) {
            break;
            }

            int result_count = search_documents(&index, query, results, ir_max_document);

            if (result_count < 0) {
                printf("Search failed.\n");
                break;
            }

            if (result_count == 0) {
                printf("No result found.\n");
                break;
            }

            printf("Enter Top K: ");

            if (scanf("%d", &top_k) != 1 || top_k <= 0) {
            printf("Invalid Top K.\n");
            break;
            }

           if (top_k > result_count) {
           top_k = result_count;
           }

           for (int i = 0; i < top_k; i++) {
               printf("Rank %d: Doc %d, Score %d\n",
                      i + 1,
                      results[i].doc_number,
                      results[i].score);
                
               const char *filename = get_document_path(results[i].doc_number);
               if (filename != NULL) {
                   printf("File: %s\n", filename);
            }
          }
          break;
        }
            


          case 5:
          if (doc_count == 0) {
          printf("Please load documents first.\n");
          break;
          }

          save_report(doc_count, total_words,
                      index.term_count, index.term_count,
                      index.posting_count);
          break;

          case 6:
          if (doc_count == 0) {
              printf("Please load documents first.\n");
              break;
          }
          run_benchmark(&index);
          break;

          case 7: {
              if (doc_count == 0) {
                  printf("Please load documents first.\n");
                  break;
              }

              int doc_id;
              printf("Enter Document ID: ");

              if (scanf("%d", &doc_id) != 1 ||
                  doc_id < 1 || doc_id > doc_count) {
                  printf("Invalid Document ID.\n");
                  break;
              }

              const char *filename = get_document_path(doc_id);
              printf("Document ID: %d\n", doc_id);
              printf("File: %s\n", filename == NULL ? "Unknown" : filename);
              printf("Total words: %d\n", get_document_total_terms(doc_id));
              break;
          }

          case -1:
            break;

          default:
            printf("You've entered invalid choice, please try again.\n");
        }
    } while (choice != -1);
      printf("Thanks for using!\n");
      index_destroy(&index);
      return 0;
}
