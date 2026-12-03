#include "search.h"

void sortvalue(searchresult results[], int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - 1 - i; j++) {
            if (results[j].score < results[j + 1].score || (results[j].score == results[j + 1].score && results[j].doc_number > results [j + 1].doc_number)) {
                searchresult temp = results[j];
                results[j] = results [j + 1];
                results [j + 1] = temp;
            }
        }
    }
}

// ./search_system
