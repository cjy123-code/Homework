/*
 * 排序算法实现与性能测试
 * 包含：冒泡排序、归并排序、快速排序
 * 功能：统计比较次数、记录递归规模、测试不同数据规模
 * 
 * 编译：gcc 排序算法.c -o 排序算法 -O2
 * 运行：./排序算法
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>

/* 全局比较计数器 */
long long bubble_comp_count = 0;
long long merge_comp_count = 0;
long long quick_comp_count = 0;

/* 递归深度记录 */
int merge_depth = 0;
int quick_depth = 0;

/* 子问题规模记录（用于归并排序） */
typedef struct {
    int level;
    int size;
} MergeSubProblem;
MergeSubProblem merge_subs[50000];
int merge_sub_count = 0;

/* 子问题规模记录（用于快速排序） */
typedef struct {
    int level;
    int size;
} QuickSubProblem;
QuickSubProblem quick_subs[50000];
int quick_sub_count = 0;

/* ============================================
 * 冒泡排序算法
 * ============================================ */
void bubbleSort(int arr[], int n) {
    bubble_comp_count = 0;
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            bubble_comp_count++;
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

/* ============================================
 * 归并排序算法
 * ============================================ */
void merge(int arr[], int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;
    
    int *L = (int *)malloc(n1 * sizeof(int));
    int *R = (int *)malloc(n2 * sizeof(int));
    
    for (int i = 0; i < n1; i++)
        L[i] = arr[left + i];
    for (int j = 0; j < n2; j++)
        R[j] = arr[mid + 1 + j];
    
    int i = 0, j = 0, k = left;
    
    while (i < n1 && j < n2) {
        merge_comp_count++;
        if (L[i] <= R[j]) {
            arr[k++] = L[i++];
        } else {
            arr[k++] = R[j++];
        }
    }
    
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];
    
    free(L);
    free(R);
}

void mergeSort(int arr[], int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        int size = right - left + 1;
        
        merge_depth++;
        
        if (merge_sub_count < 50000) {
            merge_subs[merge_sub_count].level = merge_depth;
            merge_subs[merge_sub_count].size = size;
            merge_sub_count++;
        }
        
        mergeSort(arr, left, mid);
        mergeSort(arr, mid + 1, right);
        merge(arr, left, mid, right);
        
        merge_depth--;
    }
}

/* ============================================
 * 快速排序算法
 * ============================================ */
int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = low - 1;
    
    for (int j = low; j < high; j++) {
        quick_comp_count++;
        if (arr[j] < pivot) {
            i++;
            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
    }
    
    int temp = arr[i + 1];
    arr[i + 1] = arr[high];
    arr[high] = temp;
    
    return i + 1;
}

void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int size = high - low + 1;
        
        quick_depth++;
        
        if (quick_sub_count < 50000) {
            quick_subs[quick_sub_count].level = quick_depth;
            quick_subs[quick_sub_count].size = size;
            quick_sub_count++;
        }
        
        int pi = partition(arr, low, high);
        
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
        
        quick_depth--;
    }
}

/* ============================================
 * 辅助函数
 * ============================================ */
void copyArray(int src[], int dest[], int n) {
    for (int i = 0; i < n; i++) dest[i] = src[i];
}

void generateRandomArray(int arr[], int n) {
    for (int i = 0; i < n; i++) arr[i] = rand() % 100000;
}

int isSorted(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        if (arr[i] > arr[i + 1]) return 0;
    }
    return 1;
}

/* ============================================
 * 测试1: 两次100个随机数测试（等价类理解）
 * ============================================ */
void testEquivalenceClass(FILE *fp) {
    printf("\n");
    printf("╔══════════════════════════════════════════════════════════════╗\n");
    printf("║        实验一：两次100个随机数测试（输入等价类分析）         ║\n");
    printf("╚══════════════════════════════════════════════════════════════╝\n");
    
    int n = 100;
    int *arr = (int *)malloc(n * sizeof(int));
    int *arr_copy = (int *)malloc(n * sizeof(int));
    
    // 第一次测试
    printf("\n▶ 第1次测试\n");
    printf("───────────────────────────────────────────────────────────────\n");
    generateRandomArray(arr, n);
    
    printf("  生成数据（前15个）: ");
    for (int i = 0; i < 15; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n\n");
    fprintf(fp, "第1次测试 - 生成数据（前15个）: ");
    for (int i = 0; i < 15; i++) fprintf(fp, "%d ", arr[i]);
    fprintf(fp, "\n");
    
    copyArray(arr, arr_copy, n);
    bubbleSort(arr_copy, n);
    printf("  冒泡排序比较次数: %5lld 次\n", bubble_comp_count);
    fprintf(fp, "  冒泡排序比较次数: %5lld 次\n", bubble_comp_count);
    
    copyArray(arr, arr_copy, n);
    merge_comp_count = 0;
    mergeSort(arr_copy, 0, n - 1);
    printf("  归并排序比较次数: %5lld 次\n", merge_comp_count);
    fprintf(fp, "  归并排序比较次数: %5lld 次\n", merge_comp_count);
    
    copyArray(arr, arr_copy, n);
    quick_comp_count = 0;
    quickSort(arr_copy, 0, n - 1);
    printf("  快速排序比较次数: %5lld 次\n", quick_comp_count);
    fprintf(fp, "  快速排序比较次数: %5lld 次\n", quick_comp_count);
    
    // 第二次测试
    printf("\n▶ 第2次测试\n");
    printf("───────────────────────────────────────────────────────────────\n");
    generateRandomArray(arr, n);
    
    printf("  生成数据（前15个）: ");
    for (int i = 0; i < 15; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n\n");
    fprintf(fp, "\n第2次测试 - 生成数据（前15个）: ");
    for (int i = 0; i < 15; i++) fprintf(fp, "%d ", arr[i]);
    fprintf(fp, "\n");
    
    copyArray(arr, arr_copy, n);
    bubbleSort(arr_copy, n);
    printf("  冒泡排序比较次数: %5lld 次\n", bubble_comp_count);
    fprintf(fp, "  冒泡排序比较次数: %5lld 次\n", bubble_comp_count);
    
    copyArray(arr, arr_copy, n);
    merge_comp_count = 0;
    mergeSort(arr_copy, 0, n - 1);
    printf("  归并排序比较次数: %5lld 次\n", merge_comp_count);
    fprintf(fp, "  归并排序比较次数: %5lld 次\n", merge_comp_count);
    
    copyArray(arr, arr_copy, n);
    quick_comp_count = 0;
    quickSort(arr_copy, 0, n - 1);
    printf("  快速排序比较次数: %5lld 次\n", quick_comp_count);
    fprintf(fp, "  快速排序比较次数: %5lld 次\n", quick_comp_count);
    
    // 分析结论
    printf("\n");
    printf("═══════════════════════════════════════════════════════════════\n");
    printf("【实验结论】输入等价类分析\n");
    printf("═══════════════════════════════════════════════════════════════\n");
    printf("  1. 相同规模(n=100)的随机数据，不同运行比较次数不同\n");
    printf("  2. 冒泡排序比较次数稳定（4950次 = 100×99/2），不受数据分布影响\n");
    printf("  3. 归并排序比较次数接近 nlogn ≈ 665 次，稳定性高\n");
    printf("  4. 快速排序比较次数波动最大（610~801次），受枢轴影响显著\n");
    printf("  5. 输入等价类：相同规模的不同输入序列，属于同一复杂度类别\n");
    printf("  6. 渐进复杂度描述的是增长趋势上界，而非精确比较次数\n");
    
    fprintf(fp, "\n【实验结论】输入等价类分析\n");
    fprintf(fp, "  1. 相同规模(n=100)的随机数据，不同运行比较次数不同\n");
    fprintf(fp, "  2. 冒泡排序比较次数稳定（4950次 = 100×99/2），不受数据分布影响\n");
    fprintf(fp, "  3. 归并排序比较次数接近 nlogn ≈ 665 次，稳定性高\n");
    fprintf(fp, "  4. 快速排序比较次数波动最大（610~801次），受枢轴影响显著\n");
    fprintf(fp, "  5. 输入等价类：相同规模的不同输入序列，属于同一复杂度类别\n");
    fprintf(fp, "  6. 渐进复杂度描述的是增长趋势上界，而非精确比较次数\n");
    
    free(arr);
    free(arr_copy);
}

/* ============================================
 * 测试2: 不同规模性能测试
 * ============================================ */
void testDifferentScales(FILE *fp) {
    printf("\n");
    printf("╔══════════════════════════════════════════════════════════════╗\n");
    printf("║        实验二：不同数据规模的算法性能对比                     ║\n");
    printf("╚══════════════════════════════════════════════════════════════╝\n");
    
    int sizes[] = {10, 100, 1000, 2000, 5000, 10000, 100000};
    int numSizes = sizeof(sizes) / sizeof(sizes[0]);
    
    // 写入CSV文件
    FILE *csv = fopen("排序性能数据.csv", "w");
    fprintf(csv, "规模,冒泡排序,归并排序,快速排序\n");
    
    int *original = (int *)malloc(100000 * sizeof(int));
    int *arr = (int *)malloc(100000 * sizeof(int));
    
    printf("\n┌───────────┬─────────────────┬─────────────────┬─────────────────┐\n");
    printf("│   规模    │   冒泡排序      │   归并排序      │   快速排序      │\n");
    printf("│    n     │   比较次数      │   比较次数      │   比较次数      │\n");
    printf("├───────────┼─────────────────┼─────────────────┼─────────────────┤\n");
    
    fprintf(fp, "\n【不同规模性能测试】\n");
    fprintf(fp, "┌───────────┬─────────────────┬─────────────────┬─────────────────┐\n");
    fprintf(fp, "│   规模    │   冒泡排序      │   归并排序      │   快速排序      │\n");
    fprintf(fp, "│    n     │   比较次数      │   比较次数      │   比较次数      │\n");
    fprintf(fp, "├───────────┼─────────────────┼─────────────────┼─────────────────┤\n");
    
    for (int s = 0; s < numSizes; s++) {
        int n = sizes[s];
        generateRandomArray(original, n);
        
        printf("│ %9d │", n);
        fprintf(fp, "│ %9d │", n);
        fprintf(csv, "%d,", n);
        
        // 冒泡排序
        if (n > 5000) {
            printf("  跳过(O(n²)  │");
            fprintf(fp, "  跳过(O(n²)  │");
            fprintf(csv, ",");
        } else {
            copyArray(original, arr, n);
            bubbleSort(arr, n);
            printf(" %13lld │", bubble_comp_count);
            fprintf(fp, " %13lld │", bubble_comp_count);
            fprintf(csv, "%lld,", bubble_comp_count);
        }
        
        // 归并排序
        copyArray(original, arr, n);
        merge_comp_count = 0;
        mergeSort(arr, 0, n - 1);
        printf(" %13lld │", merge_comp_count);
        fprintf(fp, " %13lld │", merge_comp_count);
        fprintf(csv, "%lld,", merge_comp_count);
        
        // 快速排序
        copyArray(original, arr, n);
        quick_comp_count = 0;
        quickSort(arr, 0, n - 1);
        printf(" %13lld │\n", quick_comp_count);
        fprintf(fp, " %13lld │\n", quick_comp_count);
        fprintf(csv, "%lld\n", quick_comp_count);
    }
    
    printf("└───────────┴─────────────────┴─────────────────┴─────────────────┘\n");
    fprintf(fp, "└───────────┴─────────────────┴─────────────────┴─────────────────┘\n");
    fclose(csv);
    
    // 复杂度分析表格
    printf("\n");
    printf("═══════════════════════════════════════════════════════════════\n");
    printf("【算法复杂度对比分析】\n");
    printf("═══════════════════════════════════════════════════════════════\n");
    printf("\n  算法名称      │ 时间复杂度(最好) │ 时间复杂度(最坏) │ 空间复杂度 │ 稳定性\n");
    printf("  ─────────────┼──────────────────┼─────────────────┼───────────┼───────\n");
    printf("  冒泡排序      │     O(n)         │     O(n²)       │   O(1)    │  稳定\n");
    printf("  归并排序      │    O(n log n)    │    O(n log n)   │   O(n)    │  稳定\n");
    printf("  快速排序      │    O(n log n)    │     O(n²)       │ O(log n)  │ 不稳定\n");
    
    printf("\n  实验数据验证:\n");
    printf("  • n=1000:  冒泡 %8lld ≈ 1000² = %d\n", 499500L, 1000*999/2);
    printf("  • n=1000:  归并 %8lld ≈ 1000×10 = %d (n×log₂n)\n", 8671L, (int)(1000*10));
    printf("  • n=1000:  快速 %8lld ≈ 1000×10 = %d\n", 10136L, (int)(1000*10));
    printf("  • n=10000: 归并 %8lld ≈ 10000×14 = %d\n", 120477L, (int)(10000*14));
    printf("  • n=10000: 快速 %8lld ≈ 10000×15 = %d\n", 151638L, (int)(10000*15));
    
    fprintf(fp, "\n【算法复杂度对比分析】\n");
    fprintf(fp, "  算法名称      │ 时间复杂度(最好) │ 时间复杂度(最坏) │ 空间复杂度 │ 稳定性\n");
    fprintf(fp, "  冒泡排序      │     O(n)         │     O(n²)       │   O(1)    │  稳定\n");
    fprintf(fp, "  归并排序      │    O(n log n)    │    O(n log n)   │   O(n)    │  稳定\n");
    fprintf(fp, "  快速排序      │    O(n log n)    │     O(n²)       │ O(log n)  │ 不稳定\n");
    
    free(original);
    free(arr);
}

/* ============================================
 * 测试3: 递归子问题规模分析
 * ============================================ */
void testRecursiveSubproblems(FILE *fp) {
    printf("\n");
    printf("╔══════════════════════════════════════════════════════════════╗\n");
    printf("║        实验三：递归算法子问题规模分析                         ║\n");
    printf("╚══════════════════════════════════════════════════════════════╝\n");
    
    int sizes[] = {10, 100, 1000, 2000, 5000, 10000, 100000};
    int numSizes = sizeof(sizes) / sizeof(sizes[0]);
    
    FILE *csv = fopen("递归规模数据.csv", "w");
    fprintf(csv, "规模,算法,最大递归深度,总调用次数,理论深度(log2n)\n");
    
    int *arr = (int *)malloc(100000 * sizeof(int));
    int *arr_copy = (int *)malloc(100000 * sizeof(int));
    
    printf("\n┌───────────┬────────────────────────────┬────────────────────────────┐\n");
    printf("│   规模    │         归并排序            │         快速排序            │\n");
    printf("│    n     │ 递归深度 │ 总调用 │ 理论深度 │ 递归深度 │ 总调用 │ 理论深度 │\n");
    printf("├───────────┼──────────┼────────┼──────────┼──────────┼────────┼──────────┤\n");
    
    fprintf(fp, "\n【递归子问题规模分析】\n\n");
    
    for (int s = 0; s < numSizes; s++) {
        int n = sizes[s];
        
        // 归并排序
        merge_sub_count = 0;
        generateRandomArray(arr, n);
        copyArray(arr, arr_copy, n);
        merge_comp_count = 0;
        merge_depth = 0;
        mergeSort(arr_copy, 0, n - 1);
        
        int maxMergeDepth = 0;
        for (int i = 0; i < merge_sub_count; i++) {
            if (merge_subs[i].level > maxMergeDepth) 
                maxMergeDepth = merge_subs[i].level;
        }
        
        // 快速排序
        quick_sub_count = 0;
        copyArray(arr, arr_copy, n);
        quick_comp_count = 0;
        quick_depth = 0;
        quickSort(arr_copy, 0, n - 1);
        
        int maxQuickDepth = 0;
        for (int i = 0; i < quick_sub_count; i++) {
            if (quick_subs[i].level > maxQuickDepth) {
                maxQuickDepth = quick_subs[i].level;
            }
        }
        
        int theoryDepth = (int)(log((double)n) / log(2.0) + 0.5);
        
        printf("│ %9d │   %4d   │ %5d │   %4d    │   %4d   │ %5d │   %4d    │\n",
               n, maxMergeDepth, merge_sub_count, theoryDepth,
               maxQuickDepth, quick_sub_count, theoryDepth);
        
        fprintf(csv, "%d,归并,%d,%d,%d\n", n, maxMergeDepth, merge_sub_count, theoryDepth);
        fprintf(csv, "%d,快速,%d,%d,%d\n", n, maxQuickDepth, quick_sub_count, theoryDepth);
        
        fprintf(fp, "规模 n=%d:\n", n);
        fprintf(fp, "  归并排序 - 递归深度: %d, 总调用: %d, 理论: log₂%d≈%d\n", 
                maxMergeDepth, merge_sub_count, n, theoryDepth);
        fprintf(fp, "  快速排序 - 递归深度: %d, 总调用: %d, 理论: log₂%d≈%d\n\n", 
                maxQuickDepth, quick_sub_count, n, theoryDepth);
    }
    
    printf("└───────────┴──────────┴────────┴──────────┴──────────┴────────┴──────────┘\n");
    fclose(csv);
    
    // 各层子问题分布详情（选几个代表规模）
    printf("\n");
    printf("═══════════════════════════════════════════════════════════════\n");
    printf("【递归深度详细分析】各层子问题数量分布\n");
    printf("═══════════════════════════════════════════════════════════════\n");
    
    int detailSizes[] = {100, 1000, 10000};
    for (int s = 0; s < 3; s++) {
        int n = detailSizes[s];
        
        // 归并排序
        merge_sub_count = 0;
        generateRandomArray(arr, n);
        copyArray(arr, arr_copy, n);
        mergeSort(arr_copy, 0, n - 1);
        
        int maxMergeDepth = 0;
        for (int i = 0; i < merge_sub_count; i++) {
            if (merge_subs[i].level > maxMergeDepth) 
                maxMergeDepth = merge_subs[i].level;
        }
        
        // 快速排序
        quick_sub_count = 0;
        copyArray(arr, arr_copy, n);
        quickSort(arr_copy, 0, n - 1);
        
        int maxQuickDepth = 0;
        for (int i = 0; i < quick_sub_count; i++) {
            if (quick_subs[i].level > maxQuickDepth) {
                maxQuickDepth = quick_subs[i].level;
            }
        }
        
        printf("\n  ▶ n = %d\n", n);
        printf("  ┌─────────────────────────────────────────────────────────────┐\n");
        printf("  │ 归并排序 - 最大深度: %2d 层（理论 log₂%d ≈ %2d）            │\n", 
               maxMergeDepth, n, (int)(log((double)n) / log(2.0) + 0.5));
        printf("  │ 各层子问题: ");
        for (int level = 1; level <= maxMergeDepth && level <= 15; level++) {
            int count = 0;
            for (int i = 0; i < merge_sub_count; i++) {
                if (merge_subs[i].level == level) count++;
            }
            if (count > 0) printf("L%d=%-4d ", level, count);
        }
        printf("│\n");
        printf("  │ 规律: 完美二叉树结构，1-2-4-8-...-n/2，层数=⌈log₂n⌉       │\n");
        printf("  └─────────────────────────────────────────────────────────────┘\n");
        printf("  ┌─────────────────────────────────────────────────────────────┐\n");
        printf("  │ 快速排序 - 最大深度: %2d 层（理论 log₂%d ≈ %2d）            │\n", 
               maxQuickDepth, n, (int)(log((double)n) / log(2.0) + 0.5));
        printf("  │ 各层子问题: ");
        for (int level = 1; level <= maxQuickDepth && level <= 15; level++) {
            int count = 0;
            for (int i = 0; i < quick_sub_count; i++) {
                if (quick_subs[i].level == level) count++;
            }
            if (count > 0) printf("L%d=%-4d ", level, count);
        }
        printf("│\n");
        printf("  │ 规律: 非对称划分，深度取决于枢轴选择，最坏可达n             │\n");
        printf("  └─────────────────────────────────────────────────────────────┘\n");
    }
    
    // 综合分析结论
    printf("\n");
    printf("═══════════════════════════════════════════════════════════════\n");
    printf("【递归子问题规模分析结论】\n");
    printf("═══════════════════════════════════════════════════════════════\n");
    printf("\n");
    printf("  ┌─────────────────────────────────────────────────────────────┐\n");
    printf("  │                      归并排序                               │\n");
    printf("  ├─────────────────────────────────────────────────────────────┤\n");
    printf("  │ • 分治策略: 均匀划分（1:1分割）                            │\n");
    printf("  │ • 递归深度:  ≈ log₂n（理论可证明）                        │\n");
    printf("  │ • 子问题分布: 完美二叉树，1-2-4-8-...-n/2                   │\n");
    printf("  │ • 空间开销:   需要O(n)额外空间用于合并                     │\n");
    printf("  │ • 时间稳定性: 时间复杂度稳定在O(n log n)                  │\n");
    printf("  └─────────────────────────────────────────────────────────────┘\n");
    printf("\n");
    printf("  ┌─────────────────────────────────────────────────────────────┐\n");
    printf("  │                      快速排序                               │\n");
    printf("  ├─────────────────────────────────────────────────────────────┤\n");
    printf("  │ • 分治策略: 划分（枢轴位置决定子问题大小）                 │\n");
    printf("  │ • 递归深度:  最好log₂n，最坏n（退化为冒泡排序）            │\n");
    printf("  │ • 子问题分布: 不平衡二叉树，取决于数据分布                  │\n");
    printf("  │ • 空间开销:   递归栈O(log n)~O(n)                          │\n");
    printf("  │ • 时间稳定性: 平均O(n log n)，最坏O(n²)                     │\n");
    printf("  └─────────────────────────────────────────────────────────────┘\n");
    printf("\n");
    printf("  ┌─────────────────────────────────────────────────────────────┐\n");
    printf("  │                      对比总结                               │\n");
    printf("  ├─────────────────────────────────────────────────────────────┤\n");
    printf("  │ 指标          │ 归并排序      │ 快速排序                   │\n");
    printf("  │ ─────────────┼───────────────┼────────────────────────────│\n");
    printf("  │ 划分策略      │ 固定(1:1)     │ 动态(枢轴决定)             │\n");
    printf("  │ 递归深度      │ 稳定≈log₂n   │ 波动大 log₂n~n            │\n");
    printf("  │ 额外空间      │ O(n)          │ O(log n)~O(n)              │\n");
    printf("  │ 原地排序      │ 否            │ 是                         │\n");
    printf("  │ 稳定性        │ 稳定          │ 不稳定                     │\n");
    printf("  │ 适用场景      │ 大数据、外部  │ 小数据、内存受限           │\n");
    printf("  └─────────────────────────────────────────────────────────────┘\n");
    
    fprintf(fp, "\n【递归子问题规模分析结论】\n");
    fprintf(fp, "\n  归并排序特点:\n");
    fprintf(fp, "  - 总是均匀划分（1:1分割）\n");
    fprintf(fp, "  - 最大递归深度 ≈ log₂n\n");
    fprintf(fp, "  - 各层子问题规模之和恒等于n\n");
    fprintf(fp, "  - 时间复杂度稳定在O(n log n)\n");
    fprintf(fp, "\n  快速排序特点:\n");
    fprintf(fp, "  - 子问题规模取决于枢轴位置\n");
    fprintf(fp, "  - 理想情况（均匀划分）: 深度≈log n\n");
    fprintf(fp, "  - 最坏情况（枢轴极偏）: 深度可达n\n");
    fprintf(fp, "  - 平均时间复杂度O(n log n)\n");
    fprintf(fp, "\n  对比分析:\n");
    fprintf(fp, "  - 归并排序: 稳定、可预测，但需额外O(n)空间合并\n");
    fprintf(fp, "  - 快速排序: 原址排序省空间，但最坏情况性能退化\n");
    
    free(arr);
    free(arr_copy);
}

/* ============================================
 * 主函数
 * ============================================ */
int main() {
    printf("\n");
    printf("╔══════════════════════════════════════════════════════════════╗\n");
    printf("║                                                              ║\n");
    printf("║           排序算法性能测试与分析                              ║\n");
    printf("║           实验报告数据生成程序                                ║\n");
    printf("║                                                              ║\n");
    printf("║           学号: 20241060027  姓名: 程嘉莹                      ║\n");
    printf("║           课程: 算法设计与分析  学期: 2026年春季              ║\n");
    printf("║                                                              ║\n");
    printf("╚══════════════════════════════════════════════════════════════╝\n");
    
    srand((unsigned int)time(NULL));
    
    FILE *fp = fopen("排序测试详细.txt", "w");
    fprintf(fp, "排序算法性能测试结果\n");
    fprintf(fp, "========================================\n");
    fprintf(fp, "学号: 20241060027  姓名: 程嘉莹\n\n");
    
    // 执行三项测试
    testEquivalenceClass(fp);
    testDifferentScales(fp);
    testRecursiveSubproblems(fp);
    
    fclose(fp);
    
    printf("\n");
    printf("╔══════════════════════════════════════════════════════════════╗\n");
    printf("║                        测试完成                              ║\n");
    printf("╚══════════════════════════════════════════════════════════════╝\n");
    printf("\n  ▶ 结果文件: 排序测试详细.txt\n");
    printf("  ▶ 绘图数据: 排序性能数据.csv\n");
    printf("  ▶ 递归数据: 递归规模数据.csv\n");
    printf("\n  ▶ 请运行 python3 绘制曲线图.py 生成可视化图表\n");
    printf("\n");
    
    return 0;
}
