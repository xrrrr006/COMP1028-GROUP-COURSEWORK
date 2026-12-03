#include "file_tokenizer.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

void add_term_to_index(const char *token, int doc_id);
static char document_paths[ir_max_document + 1][ir_max_path];
static int document_total_terms[ir_max_document + 1];

const char *get_document_path(int doc_id)
{
    if (doc_id < 1 || doc_id > ir_max_document) {
        return NULL;
    }

    if (document_paths[doc_id][0] == '\0') {
        return NULL;
    }

    return document_paths[doc_id];
}

int get_document_total_terms(int doc_id)
{
    if (doc_id < 1 || doc_id > ir_max_document) {
        return -1;
    }

    return document_total_terms[doc_id];
}

void add_term_to_index(const char *token, int doc_id);


char* normalize_token(const char *raw_token)
{
    if (raw_token == NULL) {
        return NULL;
    }

    char *result = (char*)malloc(MAX_TOKEN_LEN * sizeof(char));
    if (result == NULL) {
        return NULL;
    }

    int i = 0;

    while (*raw_token != '\0') {
        
        unsigned char ch = (unsigned char)*raw_token;

        if (isalpha(ch)) {
            if (i >= MAX_TOKEN_LEN - 1) {
                free(result);
                return NULL;
            }

            result[i] = (char)tolower(ch);
            i++;
        }
        raw_token++;
    }

    result[i] = '\0'; 

    if (i == 0) {
        free(result);
        return NULL;
    }

    return result;
}


int process_single_document(
    const char *filepath,
    int doc_id,
    DocumentMeta *meta,
    struct invertedindex *index
)
{
    FILE *fp = fopen(filepath, "r");
    if (fp == NULL) {
        printf("[WARNING] Cannot open file: %s, skipped.\n", filepath);
        return 0;
    }

    meta->doc_id = doc_id;
    meta->filename = (char*)malloc(strlen(filepath) + 1);
    if (meta->filename == NULL) {
    printf("[WARNING] Memory allocation failed.\n");
    fclose(fp);
    return 0;
    }
    strcpy(meta->filename, filepath);
    meta->total_terms = 0;

    char buffer[DOC_BUFFER_SIZE];
    const char *delims = TOKEN_DELIMITERS;

    while (fgets(buffer, DOC_BUFFER_SIZE, fp) != NULL) {

        char *raw = strtok(buffer, delims);

        
while (raw != NULL) {
    char *norm = normalize_token(raw);

    if (norm != NULL) {
        meta->total_terms++;

        if (!index_add_token(index, norm, doc_id)) {
            fprintf(stderr, "Failed to insert token into index.\n");
            free(norm);
            free(meta->filename);
            fclose(fp);
            return 0;
        }

        free(norm);
    }

    raw = strtok(NULL, delims);
}
}


    fclose(fp);

    if (meta->total_terms == 0) {
        printf("[WARNING] Document %d (%s) has no valid terms.\n", doc_id, filepath);
    }

    return 1;
}


int load_document_collection(
    const char *filelist_path,
    int *out_total_terms,
    struct invertedindex *index
)
{
    memset(document_paths, 0, sizeof(document_paths));
    memset(document_total_terms, 0, sizeof(document_total_terms));
    FILE *fp_list = fopen(filelist_path, "r");
    if (fp_list == NULL) {
        printf("[ERROR] Cannot open file list: %s\n", filelist_path);
        *out_total_terms = 0;
        return 0;
    }

    char path[ir_max_path];
    int doc_id = 1; 
    int total = 0;    

    while (fgets(path, sizeof(path), fp_list) != NULL) {
        int len = strlen(path);

        if (len > 0 && path[len-1] != '\n' && !feof(fp_list)) {
            int c = fgetc(fp_list);
            if (c != '\n' && c != EOF) {
                while ((c = fgetc(fp_list)) != '\n' && c != EOF) {
                }
                printf("[WARNING] File path is too long, skipped.\n");
                continue;
            }
        }

        if (len > 0 && path[len-1] == '\n') {
            path[len-1] = '\0';
            len--;
        }
        if (len > 0 && path[len-1] == '\r') {
            path[len-1] = '\0';
        }
        if (path[0] == '\0') {
            continue;
        }
        if (doc_id > ir_max_document) {
            printf("[WARNING] Maximum document count reached.\n");
            break;
        }

        DocumentMeta meta;
        int ok = process_single_document(path, doc_id, &meta, index);

        if (ok == 1) {
            total += meta.total_terms;
            if (doc_id <= ir_max_document) {
                strcpy(document_paths[doc_id], path);
                document_total_terms[doc_id] = meta.total_terms;
            }
            doc_id++;
            free(meta.filename);
        }
    }

    fclose(fp_list);
    *out_total_terms = total;
    return doc_id - 1;
}

