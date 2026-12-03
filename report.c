#include <stdio.h>
void show_report(int document_count, int total_words, int unique_words, int index_unique_words, int total_postings)
{
    printf("Report\n");
    printf("Total number of documents: %d\n", document_count);
    printf("Total words: %d\n", total_words);
    printf("Unique words: %d\n", unique_words);
    printf("Unique words in index: %d\n", index_unique_words);
    printf("Total posting entries: %d\n", total_postings);
}

void save_report(int document_count, int total_words, int unique_words, int index_unique_words, int total_postings)
{
    FILE *file;
    file = fopen("report.txt", "w");
    if (file == NULL)
    {
        printf("Cannot create report file.\n");
        return;
    }
    fprintf(file, "Report\n");
    fprintf(file, "Total number of documents: %d\n", document_count);
    fprintf(file, "Total words: %d\n", total_words);
    fprintf(file, "Unique words: %d\n", unique_words);
    fprintf(file, "Unique terms in index: %d\n", index_unique_words);
    fprintf(file, "Total posting entries: %d\n", total_postings);
    
    fclose(file);
    printf("Report saved successfully.\n");
}