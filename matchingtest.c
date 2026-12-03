#include <stdio.h>
#include "search.h"

int main(void)
{
    // 模拟 B 组员的倒排索引
    Posting solar[] = {{1, 2}, {2, 1}};
    Posting energy[] = {{1, 3}, {2, 3}};

    // 最多存储 3 篇文档的搜索结果
    searchresult results[3] = {0};
    int result_count = 0;

    // 第一个关键词：solar
    add_postings(results, &result_count,3, solar, 2);

    // 第二个关键词：energy
    add_postings(results, &result_count,3, energy, 2);

    // 按相关性分数排序
    sortvalue(results, result_count);

    // 显示搜索结果
    for (int i = 0; i < result_count; i++) {
        printf("Rank %d: Doc %d, Score %d\n",
               i + 1,
               results[i].doc_number,
               results[i].score);
    }

    return 0;
}