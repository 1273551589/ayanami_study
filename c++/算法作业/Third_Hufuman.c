#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define CHAR_SET_SIZE 256
#define MAX_TREE_SIZE 512
#define MAX_CODE_LENGTH 256

typedef struct {
    unsigned char ch;
    unsigned long long freq;
    int left;
    int right;
    int parent;
} HuffmanNode;

typedef struct {
    char bits[MAX_CODE_LENGTH];
} HuffmanCode;

typedef struct {
    FILE *fp;
    unsigned char buffer;
    int count;
} BitWriter;

typedef struct {
    FILE *fp;
    unsigned char buffer;
    int count;
} BitReader;

static void init_bit_writer(BitWriter *writer, FILE *fp)
{
    writer->fp = fp;
    writer->buffer = 0;
    writer->count = 0;
}

static void write_bit(BitWriter *writer, int bit)
{
    writer->buffer <<= 1;
    if (bit == 1) {
        writer->buffer |= 1;
    }

    writer->count++;
    if (writer->count == 8) {
        fputc(writer->buffer, writer->fp);
        writer->buffer = 0;
        writer->count = 0;
    }
}

static void write_code(BitWriter *writer, const char *code)
{
    int i;

    for (i = 0; code[i] != '\0'; i++) {
        write_bit(writer, code[i] - '0');
    }
}

static void flush_bit_writer(BitWriter *writer)
{
    if (writer->count > 0) {
        writer->buffer <<= (8 - writer->count);
        fputc(writer->buffer, writer->fp);
        writer->buffer = 0;
        writer->count = 0;
    }
}

static void init_bit_reader(BitReader *reader, FILE *fp)
{
    reader->fp = fp;
    reader->buffer = 0;
    reader->count = 0;
}

static int read_bit(BitReader *reader)
{
    int bit;
    int ch;

    if (reader->count == 0) {
        ch = fgetc(reader->fp);
        if (ch == EOF) {
            return -1;
        }
        reader->buffer = (unsigned char)ch;
        reader->count = 8;
    }

    bit = (reader->buffer & 0x80) ? 1 : 0;
    reader->buffer <<= 1;
    reader->count--;
    return bit;
}

static int count_frequency(
    const char *file_name,
    unsigned long long freq[CHAR_SET_SIZE],
    unsigned long long *file_size
)
{
    FILE *fp;
    int ch;

    fp = fopen(file_name, "rb");
    if (fp == NULL) {
        printf("无法打开输入文件：%s\n", file_name);
        return 0;
    }

    memset(freq, 0, sizeof(unsigned long long) * CHAR_SET_SIZE);
    *file_size = 0;

    while ((ch = fgetc(fp)) != EOF) {
        freq[(unsigned char)ch]++;
        (*file_size)++;
    }

    fclose(fp);
    return 1;
}

static void select_two_min(
    HuffmanNode tree[],
    int node_count,
    int *first,
    int *second
)
{
    int i;

    *first = -1;
    *second = -1;

    for (i = 0; i < node_count; i++) {
        if (tree[i].parent != -1 || tree[i].freq == 0) {
            continue;
        }

        if (*first == -1 || tree[i].freq < tree[*first].freq) {
            *second = *first;
            *first = i;
        } else if (*second == -1 || tree[i].freq < tree[*second].freq) {
            *second = i;
        }
    }
}

static int build_huffman_tree(
    const unsigned long long freq[CHAR_SET_SIZE],
    HuffmanNode tree[]
)
{
    int i;
    int leaf_count = 0;
    int total_nodes;
    int first;
    int second;

    for (i = 0; i < CHAR_SET_SIZE; i++) {
        if (freq[i] > 0) {
            tree[leaf_count].ch = (unsigned char)i;
            tree[leaf_count].freq = freq[i];
            tree[leaf_count].left = -1;
            tree[leaf_count].right = -1;
            tree[leaf_count].parent = -1;
            leaf_count++;
        }
    }

    if (leaf_count == 0) {
        return -1;
    }

    if (leaf_count == 1) {
        return 0;
    }

    total_nodes = leaf_count;

    while (1) {
        select_two_min(tree, total_nodes, &first, &second);
        if (second == -1) {
            break;
        }

        tree[total_nodes].ch = 0;
        tree[total_nodes].freq = tree[first].freq + tree[second].freq;
        tree[total_nodes].left = first;
        tree[total_nodes].right = second;
        tree[total_nodes].parent = -1;

        tree[first].parent = total_nodes;
        tree[second].parent = total_nodes;
        total_nodes++;
    }

    return total_nodes - 1;
}

static void generate_codes(
    const HuffmanNode tree[],
    int root,
    HuffmanCode codes[CHAR_SET_SIZE]
)
{
    int i;
    int j;

    for (i = 0; i < CHAR_SET_SIZE; i++) {
        codes[i].bits[0] = '\0';
    }

    if (root == -1) {
        return;
    }

    if (tree[root].left == -1 && tree[root].right == -1) {
        codes[tree[root].ch].bits[0] = '0';
        codes[tree[root].ch].bits[1] = '\0';
        return;
    }

    for (i = 0; i < CHAR_SET_SIZE; i++) {
        int leaf = -1;
        char temp[MAX_CODE_LENGTH];
        int len = 0;
        int current;
        int parent;

        for (j = 0; j <= root; j++) {
            if (tree[j].left == -1 && tree[j].right == -1 && tree[j].ch == i) {
                leaf = j;
                break;
            }
        }

        if (leaf == -1) {
            continue;
        }

        current = leaf;
        parent = tree[current].parent;

        while (parent != -1) {
            if (tree[parent].left == current) {
                temp[len++] = '0';
            } else {
                temp[len++] = '1';
            }
            current = parent;
            parent = tree[current].parent;
        }

        for (j = 0; j < len; j++) {
            codes[i].bits[j] = temp[len - 1 - j];
        }
        codes[i].bits[len] = '\0';
    }
}

static int compress_file(const char *input_file, const char *output_file)
{
    unsigned long long freq[CHAR_SET_SIZE];
    unsigned long long file_size;
    HuffmanNode tree[MAX_TREE_SIZE];
    HuffmanCode codes[CHAR_SET_SIZE];
    FILE *in;
    FILE *out;
    BitWriter writer;
    clock_t start;
    clock_t end;
    int ch;
    double seconds;
    FILE *fp1;
    FILE *fp2;
    long long size1;
    long long size2;
    int root;

    start = clock();

    if (!count_frequency(input_file, freq, &file_size)) {
        return 0;
    }

    root = build_huffman_tree(freq, tree);
    generate_codes(tree, root, codes);

    in = fopen(input_file, "rb");
    if (in == NULL) {
        printf("无法打开输入文件。\n");
        return 0;
    }

    out = fopen(output_file, "wb");
    if (out == NULL) {
        fclose(in);
        printf("无法创建输出文件。\n");
        return 0;
    }

    fwrite(&file_size, sizeof(unsigned long long), 1, out);
    fwrite(freq, sizeof(unsigned long long), CHAR_SET_SIZE, out);

    init_bit_writer(&writer, out);
    while ((ch = fgetc(in)) != EOF) {
        write_code(&writer, codes[(unsigned char)ch].bits);
    }
    flush_bit_writer(&writer);

    fclose(in);
    fclose(out);

    end = clock();
    seconds = (double)(end - start) / CLOCKS_PER_SEC;

    fp1 = fopen(input_file, "rb");
    fp2 = fopen(output_file, "rb");
    fseek(fp1, 0, SEEK_END);
    fseek(fp2, 0, SEEK_END);
    size1 = ftell(fp1);
    size2 = ftell(fp2);
    fclose(fp1);
    fclose(fp2);

    printf("压缩完成。\n");
    printf("原文件大小：%lld 字节\n", size1);
    printf("压缩后大小：%lld 字节\n", size2);
    if (size1 > 0) {
        printf("压缩率：%.2f%%\n", 100.0 * (1.0 - (double)size2 / size1));
    }
    printf("耗时：%.6f 秒\n", seconds);

    return 1;
}

static int decompress_file(const char *input_file, const char *output_file)
{
    unsigned long long file_size;
    unsigned long long freq[CHAR_SET_SIZE];
    HuffmanNode tree[MAX_TREE_SIZE];
    FILE *in;
    FILE *out;
    BitReader reader;
    unsigned long long written = 0;
    int root;
    int current;
    int bit;
    clock_t start;
    clock_t end;
    double seconds;

    start = clock();

    in = fopen(input_file, "rb");
    if (in == NULL) {
        printf("无法打开压缩文件。\n");
        return 0;
    }

    out = fopen(output_file, "wb");
    if (out == NULL) {
        fclose(in);
        printf("无法创建输出文件。\n");
        return 0;
    }

    if (fread(&file_size, sizeof(unsigned long long), 1, in) != 1) {
        fclose(in);
        fclose(out);
        printf("读取文件头失败。\n");
        return 0;
    }

    if (fread(freq, sizeof(unsigned long long), CHAR_SET_SIZE, in) != CHAR_SET_SIZE) {
        fclose(in);
        fclose(out);
        printf("读取频率表失败。\n");
        return 0;
    }

    root = build_huffman_tree(freq, tree);
    if (root == -1) {
        if (file_size == 0) {
            fclose(in);
            fclose(out);
            end = clock();
            seconds = (double)(end - start) / CLOCKS_PER_SEC;
            printf("解压完成。\n");
            printf("恢复字节数：0\n");
            printf("耗时：%.6f 秒\n", seconds);
            return 1;
        }
        fclose(in);
        fclose(out);
        printf("压缩数据无效。\n");
        return 0;
    }

    if (tree[root].left == -1 && tree[root].right == -1) {
        while (written < file_size) {
            fputc(tree[root].ch, out);
            written++;
        }

        fclose(in);
        fclose(out);
        end = clock();
        seconds = (double)(end - start) / CLOCKS_PER_SEC;
        printf("解压完成。\n");
        printf("恢复字节数：%llu\n", written);
        printf("耗时：%.6f 秒\n", seconds);
        return 1;
    }

    init_bit_reader(&reader, in);
    current = root;

    while (written < file_size) {
        bit = read_bit(&reader);
        if (bit == -1) {
            break;
        }

        if (bit == 0) {
            current = tree[current].left;
        } else {
            current = tree[current].right;
        }

        if (tree[current].left == -1 && tree[current].right == -1) {
            fputc(tree[current].ch, out);
            written++;
            current = root;
        }
    }

    fclose(in);
    fclose(out);

    end = clock();
    seconds = (double)(end - start) / CLOCKS_PER_SEC;
    printf("解压完成。\n");
    printf("恢复字节数：%llu\n", written);
    printf("耗时：%.6f 秒\n", seconds);

    return written == file_size;
}

static void print_menu(void)
{
    printf("      Huffman 编码压缩程序\n");
    printf("1. 压缩文件\n");
    printf("2. 解压文件\n");
    printf("0. 退出程序\n");
    printf("请输入你的选择：");
}

int main(void)
{
    int choice;
    char input_file[260];
    char output_file[260];

    while (1) {
        print_menu();
        if (scanf("%d", &choice) != 1) {
            printf("输入错误。\n");
            break;
        }

        if (choice == 0) {
            printf("程序结束。\n");
            break;
        }

        if (choice == 1) {
            printf("请输入待压缩文件名：");
            scanf("%259s", input_file);
            printf("请输入压缩后文件名：");
            scanf("%259s", output_file);

            if (!compress_file(input_file, output_file)) {
                printf("压缩失败。\n");
            }
        } else if (choice == 2) {
            printf("请输入待解压文件名：");
            scanf("%259s", input_file);
            printf("请输入解压后输出文件名：");
            scanf("%259s", output_file);

            if (!decompress_file(input_file, output_file)) {
                printf("解压失败。\n");
            }
        } else {
            printf("无效的选项，请重新输入。\n");
        }

        printf("\n");
    }

    return 0;
}
