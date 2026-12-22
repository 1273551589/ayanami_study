#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int **create_matrix(int n)
{
    int **matrix;
    int i;

    matrix = (int **)malloc(sizeof(int *) * n);
    if (matrix == NULL) {
        printf("失败。\n");
        exit(1);
    }

    for (i = 0; i < n; i++) {
        matrix[i] = (int *)calloc(n, sizeof(int));
        if (matrix[i] == NULL) {
            printf("失败。\n");
            exit(1);
        }
    }

    return matrix;
}

static void free_matrix(int **matrix, int n)
{
    int i;

    for (i = 0; i < n; i++) {
        free(matrix[i]);
    }
    free(matrix);
}

static void build_palindrome_table(const char *str, int len, int **is_pal)
{
    int length;
    int start;
    int end;

    for (length = 1; length <= len; length++) {
        for (start = 0; start + length - 1 < len; start++) {
            end = start + length - 1;

            if (length == 1) {
                is_pal[start][end] = 1;
            } else if (length == 2) {
                is_pal[start][end] = (str[start] == str[end]);
            } else {
                is_pal[start][end] =
                    (str[start] == str[end]) && is_pal[start + 1][end - 1];
            }
        }
    }
}

static int get_min_cuts(const char *str, int last_cut[])
{
    int len = (int)strlen(str);
    int **is_pal;
    int *dp;
    int i;
    int j;
    int answer;

    if (len <= 1) {
        if (len == 1) {
            last_cut[0] = -1;
        }
        return 0;
    }

    is_pal = create_matrix(len);
    dp = (int *)malloc(sizeof(int) * len);
    if (dp == NULL) {
        printf("失败。\n");
        exit(1);
    }

    build_palindrome_table(str, len, is_pal);

    for (i = 0; i < len; i++) {
        if (is_pal[0][i]) {
            dp[i] = 0;
            last_cut[i] = -1;
        } else {
            dp[i] = i;
            last_cut[i] = i - 1;
            for (j = 0; j < i; j++) {
                if (is_pal[j + 1][i] && dp[j] + 1 < dp[i]) {
                    dp[i] = dp[j] + 1;
                    last_cut[i] = j;
                }
            }
        }
    }

    answer = dp[len - 1];
    free(dp);
    free_matrix(is_pal, len);
    return answer;
}

static void print_partition(const char *str, const int last_cut[])
{
    int len = (int)strlen(str);
    int start_index[200];
    int end_index[200];
    int count = 0;
    int end = len - 1;
    int i;
    int k;

    while (end >= 0) {
        start_index[count] = last_cut[end] + 1;
        end_index[count] = end;
        count++;
        end = last_cut[end];
    }

    for (k = count - 1; k >= 0; k--) {
        for (i = start_index[k]; i <= end_index[k]; i++) {
            putchar(str[i]);
        }
        if (k != 0) {
            printf(" | ");
        }
    }
    printf("\n");
}

static void run_case(const char *str)
{
    int len = (int)strlen(str);
    int *last_cut;
    int answer;

    last_cut = (int *)malloc(sizeof(int) * (len == 0 ? 1 : len));
    if (last_cut == NULL) {
        printf("失败。\n");
        exit(1);
    }

    answer = get_min_cuts(str, last_cut);

    printf("字符串：%s\n", str);
    printf("次数：%d\n", answer);
    printf("一种最优分割方案：");
    if (len == 0) {
        printf("（空字符串）\n");
    } else {
        print_partition(str, last_cut);
    }
    printf("\n");

    free(last_cut);
}

int main(void)
{
    const char *tests[] = {
        "ababbbabbababa",
        "aab",
        "a",
        "abcde",
        "racecar",
        "noonabbad"
    };
    int count = (int)(sizeof(tests) / sizeof(tests[0]));
    int i;

    printf("回文串最少分割问题\n");

    for (i = 0; i < count; i++) {
        run_case(tests[i]);
    }

    return 0;
}
