#ifndef FILE_TOKENIZER_H
#define FILE_TOKENIZER_H
#include "inverted_index.h"

#define MAX_TOKEN_LEN ir_word_size
#define DOC_BUFFER_SIZE 4096
#define TOKEN_DELIMITERS " \t\r\n!\"#$%&'()*+,-./:;<=>?@[\\]^_`{|}~"

typedef struct {
    int doc_id;         
    char *filename;     
    int total_terms;    
} DocumentMeta;

char* normalize_token(const char *raw_token);

int process_single_document(const char *filepath, int doc_id,
                            DocumentMeta *meta, struct invertedindex *index);

int load_document_collection(const char *filelist_path,
                             int *out_total_terms, struct invertedindex *index);

const char *get_document_path(int doc_id);
int get_document_total_terms(int doc_id);
#endif
