#include <stdio.h>
#include "search.h"

int main(void)
{
    searchresult results[3] = {
        {1, 4},
        {2, 5},
        {3, 0}
    };

    // 调用你在 ranking.c 中编写的排序函数
    sortvalue(results, 3);

    // 打印排序后的结果
    for (int i = 0; i < 3; i++) {
        printf("Rank %d: Doc %d, Score %d\n",
               i + 1,
               results[i].doc_number,
               results[i].score);
    }

    return 0;
}