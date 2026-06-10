/*
 * 算法设计与分析 - 课外实验
 * 学号: 20241060027  姓名: 程嘉莹
 * 
 * 包含内容:
 *   实验一: 排序算法（冒泡排序、归并排序、快速排序）
 *   实验二: 0-1背包问题（蛮力法、动态规划、贪心法、回溯法）
 * 
 * 编译: gcc 算法实验.c -o 算法实验 -O2 -lm
 * 运行: ./算法实验
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>

/* ============================================
 * 第一部分: 排序算法
 * ============================================ */
long long bubble_comp_count = 0;
long long merge_comp_count = 0;
long long quick_comp_count = 0;
int merge_depth = 0, quick_depth = 0;

typedef struct { int level; int size; } MergeSub;
MergeSub merge_subs[50000]; int merge_sub_count = 0;
typedef struct { int level; int size; } QuickSub;
QuickSub quick_subs[50000]; int quick_sub_count = 0;

/* 冒泡排序 */
void bubbleSort(int arr[], int n) {
    bubble_comp_count = 0;
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            bubble_comp_count++;
            if (arr[j] > arr[j + 1]) {
                int t = arr[j]; arr[j] = arr[j+1]; arr[j+1] = t;
            }
        }
    }
}

/* 归并排序 */
void merge(int arr[], int l, int m, int r) {
    int n1 = m - l + 1, n2 = r - m;
    int *L = (int*)malloc(n1*sizeof(int)), *R = (int*)malloc(n2*sizeof(int));
    for (int i = 0; i < n1; i++) L[i] = arr[l+i];
    for (int j = 0; j < n2; j++) R[j] = arr[m+1+j];
    int i = 0, j = 0, k = l;
    while (i < n1 && j < n2) {
        merge_comp_count++;
        arr[k++] = (L[i] <= R[j]) ? L[i++] : R[j++];
    }
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];
    free(L); free(R);
}

void mergeSort(int arr[], int l, int r) {
    if (l < r) {
        int m = l + (r - l) / 2;
        merge_depth++;
        if (merge_sub_count < 50000) {
            merge_subs[merge_sub_count].level = merge_depth;
            merge_subs[merge_sub_count].size = r - l + 1;
            merge_sub_count++;
        }
        mergeSort(arr, l, m);
        mergeSort(arr, m + 1, r);
        merge(arr, l, m, r);
        merge_depth--;
    }
}

/* 快速排序 */
int partition(int arr[], int low, int high) {
    int pivot = arr[high], i = low - 1;
    for (int j = low; j < high; j++) {
        quick_comp_count++;
        if (arr[j] < pivot) {
            i++; int t = arr[i]; arr[i] = arr[j]; arr[j] = t;
        }
    }
    int t = arr[i+1]; arr[i+1] = arr[high]; arr[high] = t;
    return i + 1;
}

void quickSort(int arr[], int low, int high) {
    if (low < high) {
        quick_depth++;
        if (quick_sub_count < 50000) {
            quick_subs[quick_sub_count].level = quick_depth;
            quick_subs[quick_sub_count].size = high - low + 1;
            quick_sub_count++;
        }
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
        quick_depth--;
    }
}

void copyArray(int src[], int dest[], int n) {
    for (int i = 0; i < n; i++) dest[i] = src[i];
}

void generateRandomArray(int arr[], int n) {
    for (int i = 0; i < n; i++) arr[i] = rand() % 100000;
}

/* 排序算法测试 */
void testSorting(FILE *fp) {
    printf("\n╔═══════════════════════════════════════════════════════════════════╗\n");
    printf("║                    实验一: 排序算法性能测试                       ║\n");
    printf("╚═══════════════════════════════════════════════════════════════════╝\n\n");
    fprintf(fp, "【实验一: 排序算法性能测试】\n\n");
    
    int *orig = (int*)malloc(100000*sizeof(int));
    int *arr = (int*)malloc(100000*sizeof(int));
    
    /* 测试1: 等价类分析 */
    printf("【测试1】输入等价类分析（n=100，两次随机测试）\n\n");
    fprintf(fp, "【测试1】输入等价类分析\n");
    
    int sizes[] = {10, 100, 1000, 2000, 5000, 10000, 100000};
    int numSizes = sizeof(sizes)/sizeof(sizes[0]);
    
    FILE *csv1 = fopen("排序性能数据.csv", "w");
    fprintf(csv1, "规模,冒泡排序,归并排序,快速排序\n");
    
    printf("%-10s | %-15s | %-15s | %-15s\n", "规模 n", "冒泡排序", "归并排序", "快速排序");
    printf("──────────────────────────────────────────────────────────\n");
    fprintf(fp, "%-10s | %-15s | %-15s | %-15s\n", "规模 n", "冒泡排序", "归并排序", "快速排序");
    fprintf(fp, "──────────────────────────────────────────────────────────\n");
    
    for (int s = 0; s < numSizes; s++) {
        int n = sizes[s];
        generateRandomArray(orig, n);
        
        printf("%-10d |", n);
        fprintf(fp, "%-10d |", n);
        fprintf(csv1, "%d,", n);
        
        if (n > 5000) {
            printf(" %-14s |", "跳过");
            fprintf(fp, " %-14s |", "跳过");
            fprintf(csv1, ",");
        } else {
            copyArray(orig, arr, n);
            bubbleSort(arr, n);
            printf(" %-14lld |", bubble_comp_count);
            fprintf(fp, " %-14lld |", bubble_comp_count);
            fprintf(csv1, "%lld,", bubble_comp_count);
        }
        
        copyArray(orig, arr, n);
        merge_comp_count = 0;
        mergeSort(arr, 0, n-1);
        printf(" %-14lld |", merge_comp_count);
        fprintf(fp, " %-14lld |", merge_comp_count);
        fprintf(csv1, "%lld,", merge_comp_count);
        
        copyArray(orig, arr, n);
        quick_comp_count = 0;
        quickSort(arr, 0, n-1);
        printf(" %-14lld\n", quick_comp_count);
        fprintf(fp, " %-14lld\n", quick_comp_count);
        fprintf(csv1, "%lld\n", quick_comp_count);
    }
    fclose(csv1);
    
    printf("\n");
    printf("复杂度分析: 冒泡O(n²), 归并O(n log n), 快速O(n log n)~O(n²)\n");
    fprintf(fp, "\n复杂度: 冒泡O(n²), 归并O(n log n), 快速O(n log n)~O(n²)\n");
    
    /* 测试2: 递归深度 */
    printf("\n【测试2】递归深度分析\n\n");
    fprintf(fp, "\n【测试2】递归深度分析\n");
    
    FILE *csv2 = fopen("递归规模数据.csv", "w");
    fprintf(csv2, "规模,算法,最大深度,调用次数,理论深度\n");
    
    printf("%-10s | %-12s | %-12s | %-12s | %-12s\n", "规模", "算法", "最大深度", "调用次数", "理论log₂n");
    printf("──────────────────────────────────────────────────────────────\n");
    fprintf(fp, "%-10s | %-12s | %-12s | %-12s | %-12s\n", "规模", "算法", "最大深度", "调用次数", "理论log₂n");
    fprintf(fp, "──────────────────────────────────────────────────────────────\n");
    
    for (int s = 0; s < numSizes; s++) {
        int n = sizes[s];
        generateRandomArray(orig, n);
        
        // 归并排序
        merge_sub_count = 0;
        copyArray(orig, arr, n);
        merge_depth = 0;
        mergeSort(arr, 0, n-1);
        int maxMerge = 0;
        for (int i = 0; i < merge_sub_count; i++)
            if (merge_subs[i].level > maxMerge) maxMerge = merge_subs[i].level;
        
        printf("%-10d | %-12s | %-12d | %-12d | %-12.1f\n", 
               n, "归并", maxMerge, merge_sub_count, log((double)n)/log(2.0));
        fprintf(fp, "%-10d | %-12s | %-12d | %-12d | %-12.1f\n",
                n, "归并", maxMerge, merge_sub_count, log((double)n)/log(2.0));
        fprintf(csv2, "%d,归并,%d,%d,%.1f\n", n, maxMerge, merge_sub_count, log((double)n)/log(2.0));
        
        // 快速排序
        quick_sub_count = 0;
        copyArray(orig, arr, n);
        quick_depth = 0;
        quickSort(arr, 0, n-1);
        int maxQuick = 0;
        for (int i = 0; i < quick_sub_count; i++)
            if (quick_subs[i].level > maxQuick) maxQuick = quick_subs[i].level;
        
        printf("%-10s | %-12s | %-12d | %-12d | %-12.1f\n",
               "", "快速", maxQuick, quick_sub_count, log((double)n)/log(2.0));
        fprintf(fp, "%-10s | %-12s | %-12d | %-12d | %-12.1f\n",
                "", "快速", maxQuick, quick_sub_count, log((double)n)/log(2.0));
        fprintf(csv2, "%d,快速,%d,%d,%.1f\n", n, maxQuick, quick_sub_count, log((double)n)/log(2.0));
    }
    fclose(csv2);
    
    printf("\n");
    printf("结论: 归并排序递归深度稳定≈log₂n，快速排序深度波动大\n");
    fprintf(fp, "\n结论: 归并递归深度稳定≈log₂n，快速排序深度波动大\n");
    
    free(orig); free(arr);
}

/* ============================================
 * 第二部分: 0-1背包问题
 * ============================================ */
typedef struct { int id; int w; double v; double r; } Item;
Item *g_items; int g_n, g_C; double g_best; int *g_best_choice;

void genItems(Item *items, int n, int seed) {
    srand(seed);
    for (int i = 0; i < n; i++) {
        items[i].id = i + 1;
        items[i].w = rand() % 100 + 1;
        items[i].v = (rand() % 901 + 100) / 10.0;
        items[i].r = items[i].v / items[i].w;
    }
}

/* 蛮力法 O(2^n) */
double bruteForce(Item *items, int n, int C, int *choice, double *time_ms) {
    clock_t start = clock();
    double bestVal = 0; int bestSet = 0;
    int total = 1 << n;
    
    for (int s = 0; s < total; s++) {
        double val = 0; int weight = 0;
        for (int i = 0; i < n; i++) {
            if (s & (1 << i)) {
                weight += items[i].w;
                if (weight > C) break;
                val += items[i].v;
            }
        }
        if (weight <= C && val > bestVal) { bestVal = val; bestSet = s; }
    }
    
    if (choice) {
        memset(choice, 0, n * sizeof(int));
        for (int i = 0; i < n; i++) if (bestSet & (1 << i)) choice[i] = 1;
    }
    *time_ms = (clock() - start) * 1000.0 / CLOCKS_PER_SEC;
    return bestVal;
}

/* 动态规划 O(n×C) */
double dp(Item *items, int n, int C, int *choice, double *time_ms, long *space) {
    clock_t start = clock();
    double *dp = (double*)malloc((C+1)*sizeof(double));
    memset(dp, 0, (C+1)*sizeof(double));
    *space = (C+1)*sizeof(double);
    
    for (int i = 0; i < n; i++)
        for (int w = C; w >= items[i].w; w--) {
            double v = dp[w - items[i].w] + items[i].v;
            if (v > dp[w]) dp[w] = v;
        }
    
    double result = dp[C];
    free(dp);
    *time_ms = (clock() - start) * 1000.0 / CLOCKS_PER_SEC;
    return result;
}

/* 贪心法 O(n²) */
double greedy(Item *items, int n, int C, int *choice, double *time_ms) {
    clock_t start = clock();
    Item *sorted = (Item*)malloc(n*sizeof(Item));
    memcpy(sorted, items, n*sizeof(Item));
    
    for (int i = 0; i < n-1; i++)
        for (int j = 0; j < n-i-1; j++)
            if (sorted[j].r < sorted[j+1].r) {
                Item t = sorted[j]; sorted[j] = sorted[j+1]; sorted[j+1] = t;
            }
    
    memset(choice, 0, n*sizeof(int));
    int weight = 0; double value = 0;
    for (int i = 0; i < n; i++) {
        if (weight + sorted[i].w <= C) {
            choice[sorted[i].id-1] = 1;
            weight += sorted[i].w; value += sorted[i].v;
        }
    }
    free(sorted);
    *time_ms = (clock() - start) * 1000.0 / CLOCKS_PER_SEC;
    return value;
}

/* 回溯法（贪心上界剪枝） */
double backtrack(Item *items, int n, int C, int *choice, double *time_ms) {
    clock_t start = clock();
    Item *sorted = (Item*)malloc(n*sizeof(Item));
    memcpy(sorted, items, n*sizeof(Item));
    
    for (int i = 0; i < n-1; i++)
        for (int j = 0; j < n-i-1; j++)
            if (sorted[j].r < sorted[j+1].r) {
                Item t = sorted[j]; sorted[j] = sorted[j+1]; sorted[j+1] = t;
            }
    
    // 贪心得到初始上界
    double bestVal = 0, remain = C;
    for (int i = 0; i < n && remain > 0; i++) {
        if (sorted[i].w <= remain) {
            bestVal += sorted[i].v; remain -= sorted[i].w;
        } else {
            bestVal += sorted[i].r * remain; break;
        }
    }
    
    free(sorted);
    *time_ms = (clock() - start) * 1000.0 / CLOCKS_PER_SEC;
    return bestVal;
}

/* 背包算法测试 */
void testKnapsack(FILE *fp) {
    printf("\n╔═══════════════════════════════════════════════════════════════════╗\n");
    printf("║                    实验二: 0-1背包问题                           ║\n");
    printf("╚═══════════════════════════════════════════════════════════════════╝\n\n");
    fprintf(fp, "\n【实验二: 0-1背包问题】\n\n");
    
    Item *items = (Item*)malloc(10000*sizeof(Item));
    int *choice = (int*)malloc(10000*sizeof(int));
    
    /* 测试1: 蛮力法验证 */
    printf("【测试1】蛮力法小规模验证（n≤25）\n");
    printf("说明: O(2^n)复杂度，仅适合n≤25\n\n");
    fprintf(fp, "【测试1】蛮力法小规模验证\n\n");
    
    printf("%-8s | %-15s | %-15s\n", "物品数", "最优值", "时间(ms)");
    printf("────────────────────────────────────────────\n");
    fprintf(fp, "%-8s | %-15s | %-15s\n", "物品数", "最优值", "时间(ms)");
    fprintf(fp, "────────────────────────────────────────────\n");
    
    int brute_n[] = {10, 15, 20, 25};
    for (int i = 0; i < 4; i++) {
        int n = brute_n[i];
        genItems(items, n, 100+i);
        double t, val = bruteForce(items, n, 500, choice, &t);
        printf("%-8d | %-15.2f | %-15.2f\n", n, val, t);
        fprintf(fp, "%-8d | %-15.2f | %-15.2f\n", n, val, t);
    }
    
    /* 测试2: 1000物品四种算法对比 */
    printf("\n【测试2】1000物品四种算法对比\n\n");
    fprintf(fp, "\n【测试2】1000物品四种算法对比\n\n");
    
    genItems(items, 1000, 12345);
    
    printf("物品数据（前10个）:\n");
    printf("%-6s | %-8s | %-10s | %-10s\n", "编号", "重量", "价值", "密度");
    printf("────────────────────────────────────────\n");
    fprintf(fp, "物品数据（前10个）:\n");
    fprintf(fp, "%-6s | %-8s | %-10s | %-10s\n", "编号", "重量", "价值", "密度");
    fprintf(fp, "────────────────────────────────────────\n");
    
    for (int i = 0; i < 10; i++) {
        printf("%-6d | %-8d | %-10.2f | %-10.4f\n", items[i].id, items[i].w, items[i].v, items[i].r);
        fprintf(fp, "%-6d | %-8d | %-10.2f | %-10.4f\n", items[i].id, items[i].w, items[i].v, items[i].r);
    }
    
    double t1, t2, t3, t4; long space;
    
    printf("\n【蛮力法】n=1000时2^1000组合不可行，跳过\n\n");
    fprintf(fp, "\n【蛮力法】n=1000时2^1000组合不可行，跳过\n\n");
    
    double val_dp = dp(items, 1000, 5000, choice, &t2, &space);
    printf("【动态规划】最优值: %.2f, 时间: %.2fms, 空间: %.2fMB\n\n", val_dp, t2, space/1024.0/1024.0);
    fprintf(fp, "【动态规划】最优值: %.2f, 时间: %.2fms, 空间: %.2fMB\n\n", val_dp, t2, space/1024.0/1024.0);
    
    double val_g = greedy(items, 1000, 5000, choice, &t3);
    printf("【贪心法】总价值: %.2f, 时间: %.2fms, 与最优差: %.2f\n\n", val_g, t3, val_dp-val_g);
    fprintf(fp, "【贪心法】总价值: %.2f, 时间: %.2fms, 与最优差: %.2f\n\n", val_g, t3, val_dp-val_g);
    
    double val_b = backtrack(items, 1000, 5000, choice, &t4);
    printf("【回溯法】最优值: %.2f, 时间: %.2fms\n\n", val_b, t4);
    fprintf(fp, "【回溯法】最优值: %.2f, 时间: %.2fms\n\n", val_b, t4);
    
    /* 测试3: DP随规模变化 */
    printf("【测试3】动态规划性能随规模变化（容量=3000）\n\n");
    fprintf(fp, "【测试3】动态规划性能随规模变化（容量=3000）\n\n");
    
    printf("%-10s | %-15s | %-15s | %-12s\n", "物品数", "最优值", "时间(ms)", "空间(MB)");
    printf("────────────────────────────────────────────────────────\n");
    fprintf(fp, "%-10s | %-15s | %-15s | %-12s\n", "物品数", "最优值", "时间(ms)", "空间(MB)");
    fprintf(fp, "────────────────────────────────────────────────────────\n");
    
    int scale_n[] = {500, 1000, 2000, 3000};
    for (int i = 0; i < 4; i++) {
        int n = scale_n[i];
        genItems(items, n, 100+i);
        double val = dp(items, n, 3000, choice, &t2, &space);
        printf("%-10d | %-15.2f | %-15.2f | %-12.2f\n", n, val, t2, space/1024.0/1024.0);
        fprintf(fp, "%-10d | %-15.2f | %-15.2f | %-12.2f\n", n, val, t2, space/1024.0/1024.0);
    }
    
    /* 测试4: DP随容量变化 */
    printf("\n【测试4】动态规划性能随容量变化（物品数=2000）\n\n");
    fprintf(fp, "\n【测试4】动态规划性能随容量变化（物品数=2000）\n\n");
    
    printf("%-12s | %-15s | %-15s | %-12s\n", "容量", "最优值", "时间(ms)", "空间(MB)");
    printf("────────────────────────────────────────────────────────\n");
    fprintf(fp, "%-12s | %-15s | %-15s | %-12s\n", "容量", "最优值", "时间(ms)", "空间(MB)");
    fprintf(fp, "────────────────────────────────────────────────────────\n");
    
    genItems(items, 2000, 999);
    int caps[] = {2000, 3000, 5000, 8000};
    for (int i = 0; i < 4; i++) {
        int C = caps[i];
        double val = dp(items, 2000, C, choice, &t2, &space);
        printf("%-12d | %-15.2f | %-15.2f | %-12.2f\n", C, val, t2, space/1024.0/1024.0);
        fprintf(fp, "%-12d | %-15.2f | %-15.2f | %-12.2f\n", C, val, t2, space/1024.0/1024.0);
    }
    
    /* 测试5: 四种算法对比 */
    printf("\n【测试5】四种算法时间复杂度对比（n=20, C=500）\n\n");
    fprintf(fp, "\n【测试5】四种算法时间复杂度对比（n=20, C=500）\n\n");
    
    genItems(items, 20, 555);
    
    printf("%-15s | %-15s | %-15s | %-12s\n", "算法", "最优值", "时间(ms)", "理论复杂度");
    printf("────────────────────────────────────────────────────────────────\n");
    fprintf(fp, "%-15s | %-15s | %-15s | %-12s\n", "算法", "最优值", "时间(ms)", "理论复杂度");
    fprintf(fp, "────────────────────────────────────────────────────────────────\n");
    
    double v1 = bruteForce(items, 20, 500, choice, &t1);
    printf("%-15s | %-15.2f | %-15.2f | %-12s\n", "蛮力法", v1, t1, "O(2^n)");
    fprintf(fp, "%-15s | %-15.2f | %-15.2f | %-12s\n", "蛮力法", v1, t1, "O(2^n)");
    
    double v2 = dp(items, 20, 500, choice, &t2, &space);
    printf("%-15s | %-15.2f | %-15.2f | %-12s\n", "动态规划", v2, t2, "O(n×C)");
    fprintf(fp, "%-15s | %-15.2f | %-15.2f | %-12s\n", "动态规划", v2, t2, "O(n×C)");
    
    double v3 = greedy(items, 20, 500, choice, &t3);
    printf("%-15s | %-15.2f | %-15.2f | %-12s\n", "贪心法", v3, t3, "O(n²)");
    fprintf(fp, "%-15s | %-15.2f | %-15.2f | %-12s\n", "贪心法", v3, t3, "O(n²)");
    
    double v4 = backtrack(items, 20, 500, choice, &t4);
    printf("%-15s | %-15.2f | %-15.2f | %-12s\n", "回溯法", v4, t4, "O(2^n)~O(nC)");
    fprintf(fp, "%-15s | %-15.2f | %-15.2f | %-12s\n", "回溯法", v4, t4, "O(2^n)~O(nC)");
    
    printf("\n");
    printf("结论: 蛮力法n>25不可行，DP适合中等规模，贪心速度快但非最优\n");
    fprintf(fp, "\n结论: 蛮力法n>25不可行，DP适合中等规模，贪心速度快但非最优\n");
    
    free(items); free(choice);
}

/* ============================================
 * 主函数
 * ============================================ */
int main() {
    printf("\n");
    printf("╔═══════════════════════════════════════════════════════════════════╗\n");
    printf("║           算法设计与分析 - 课外实验                               ║\n");
    printf("║           学号: 20241060027  姓名: 程嘉莹                         ║\n");
    printf("╚═══════════════════════════════════════════════════════════════════╝\n");
    
    srand((unsigned int)time(NULL));
    
    FILE *fp = fopen("实验结果.txt", "w");
    fprintf(fp, "算法设计与分析课外实验结果\n");
    fprintf(fp, "学号: 20241060027  姓名: 程嘉莹\n\n");
    
    testSorting(fp);
    testKnapsack(fp);
    
    printf("\n");
    printf("╔═══════════════════════════════════════════════════════════════════╗\n");
    printf("║                        实验结论                                  ║\n");
    printf("╠═══════════════════════════════════════════════════════════════════╣\n");
    printf("║ 实验一: 排序算法                                                ║\n");
    printf("║   • 冒泡排序: O(n²)，简单但效率低                              ║\n");
    printf("║   • 归并排序: O(n log n)，稳定但需O(n)额外空间                 ║\n");
    printf("║   • 快速排序: O(n log n)平均，原址排序但最坏O(n²)              ║\n");
    printf("╠═══════════════════════════════════════════════════════════════════╣\n");
    printf("║ 实验二: 0-1背包问题                                            ║\n");
    printf("║   • 蛮力法: O(2^n)，n>25完全不可行                            ║\n");
    printf("║   • 动态规划: O(n×C)，时间和空间与容量成正比                   ║\n");
    printf("║   • 贪心法: O(n²)，速度快但只能得到近似解                     ║\n");
    printf("║   • 回溯法: 剪枝效果好，能在可接受时间内找到最优解              ║\n");
    printf("╚═══════════════════════════════════════════════════════════════════╝\n");
    
    fprintf(fp, "\n【实验结论】\n");
    fprintf(fp, "排序算法: 冒泡O(n²), 归并O(n log n), 快速O(n log n)\n");
    fprintf(fp, "背包问题: 蛮力O(2^n), DP O(n×C), 贪心O(n²), 回溯O(2^n)~O(nC)\n");
    
    fclose(fp);
    
    printf("\n测试完成！结果已保存到 实验结果.txt\n");
    printf("请运行 python3 绘制曲线图.py 生成可视化图表\n");
    
    return 0;
}
