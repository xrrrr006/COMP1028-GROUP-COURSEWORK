#ifndef FILE_TOKENIZER_H
#define FILE_TOKENIZER_H

#define MAX_TOKEN_LEN 256
#define DOC_BUFFER_SIZE 4096

typedef struct {
    int doc_id;         
    char *filename;     
    int total_terms;    
} DocumentMeta;

char* normalize_token(const char *raw_token);

int process_single_document(const char *filepath, int doc_id, DocumentMeta *meta);

int load_document_collection(const char *filelist_path, int *out_total_terms);

#endif
