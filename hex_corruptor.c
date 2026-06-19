#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

#pragma comment(lib, "kernel32.lib")

static void set_utf8_console(void) {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
}

static void print_chinese(const char *msg) {
    printf("%s", msg);
}

static size_t get_file_size(const char *input_path) {
    FILE *fin = fopen(input_path, "rb");
    size_t file_size = 0;
    if (fin) {
        fseek(fin, 0, SEEK_END);
        file_size = ftell(fin);
        fclose(fin);
    }
    return file_size;
}

static void print_usage(void) {
    print_chinese("\n用法: hex_corruptor [选项]\n");
    print_chinese("选项:\n");
    print_chinese("  -i <输入文件>   指定要损坏的文件路径 (支持相对路径和绝对路径)\n");
    print_chinese("  -o <输出文件>   指定输出文件路径 (默认为原文件名_corrupted)\n");
    print_chinese("  -n <数量>       每多少个十六进制字节损坏一个\n");
    print_chinese("  -p <百分比>     损坏百分比 (自动计算间隔,例: -p 10 表示损坏10%%)\n");
    print_chinese("  -s <种子>       随机种子 (默认使用时间戳)\n");
    print_chinese("  -h              显示帮助信息\n");
    print_chinese("\n注意: -n 和 -p 不能同时使用\n");
    print_chinese("\n示例:\n");
    print_chinese("  hex_corruptor -i test.bin -n 100\n");
    print_chinese("  hex_corruptor -i test.bin -p 10\n");
    print_chinese("  hex_corruptor -i C:\\path\\to\\file.bin -p 5 -s 12345\n");
}

static void print_banner(void) {
    print_chinese("\n");
    print_chinese("╔══════════════════════════════════════════════╗\n");
    print_chinese("║           十六进制文件损坏器 v1.0              ║\n");
    print_chinese("║              Hex File Corruptor                ║\n");
    print_chinese("╚══════════════════════════════════════════════╝\n");
    print_chinese("\n");
}

static unsigned char generate_random_byte(unsigned int *seed) {
    *seed = (*seed * 1103515245U + 12345U) & 0x7fffffffU;
    return (unsigned char)(*seed % 256);
}

static int corrupt_file(const char *input_path, const char *output_path, int interval, unsigned int seed) {
    FILE *fin = NULL;
    FILE *fout = NULL;
    unsigned char *buffer = NULL;
    size_t file_size = 0;
    size_t read_size;
    size_t i;
    int corrupted_count = 0;
    unsigned int current_seed = seed;

    print_chinese("\n[信息] 正在打开文件: ");
    print_chinese(input_path);
    print_chinese("\n");

    fin = fopen(input_path, "rb");
    if (!fin) {
        print_chinese("\n[错误] 无法打开输入文件！\n");
        return -1;
    }

    fseek(fin, 0, SEEK_END);
    file_size = ftell(fin);
    fseek(fin, 0, SEEK_SET);

    if (file_size == 0) {
        print_chinese("\n[警告] 文件为空！\n");
        fclose(fin);
        return -1;
    }

    buffer = (unsigned char *)malloc(file_size);
    if (!buffer) {
        print_chinese("\n[错误] 内存分配失败！\n");
        fclose(fin);
        return -1;
    }

    read_size = fread(buffer, 1, file_size, fin);
    fclose(fin);

    if (read_size != file_size) {
        print_chinese("\n[错误] 读取文件失败！\n");
        free(buffer);
        return -1;
    }

    print_chinese("[信息] 文件大小: ");
    printf("%zu 字节\n", file_size);
    print_chinese("[信息] 损坏间隔: 每 ");
    printf("%d", interval);
    print_chinese(" 个字节损坏一个\n");
    print_chinese("[信息] 随机种子: ");
    printf("%u\n", seed);

    for (i = interval - 1; i < file_size; i += interval) {
        buffer[i] = generate_random_byte(&current_seed);
        corrupted_count++;
    }

    print_chinese("\n[信息] 正在写入损坏后的文件...\n");

    fout = fopen(output_path, "wb");
    if (!fout) {
        print_chinese("\n[错误] 无法创建输出文件！\n");
        free(buffer);
        return -1;
    }

    if (fwrite(buffer, 1, file_size, fout) != file_size) {
        print_chinese("\n[错误] 写入文件失败！\n");
        fclose(fout);
        free(buffer);
        return -1;
    }

    fclose(fout);
    free(buffer);

    print_chinese("\n");
    print_chinese("╔══════════════════════════════════════════════╗\n");
    print_chinese("║              损坏完成!                        ║\n");
    print_chinese("╠══════════════════════════════════════════════╣\n");
    print_chinese("║  输出文件: ");
    print_chinese(output_path);
    print_chinese("\n");
    print_chinese("║  损坏字节数: ");
    printf("%d", corrupted_count);
    print_chinese("\n");
    print_chinese("║  总字节数: ");
    printf("%zu", file_size);
    print_chinese("\n");
    print_chinese("║  损坏率: ");
    printf("%.2f%%", (double)corrupted_count * 100.0 / file_size);
    print_chinese("\n");
    print_chinese("╚══════════════════════════════════════════════╝\n");

    return 0;
}

static void interactive_mode(void) {
    char input_path[1024] = {0};
    char output_path[1024] = {0};
    int interval = 1;
    int percentage = 0;
    int use_percentage = 0;
    unsigned int seed;
    char confirm;
    char temp_str[256];
    size_t file_size;

    print_banner();

    print_chinese("欢迎使用十六进制文件损坏器！\n\n");

    while (1) {
        print_chinese("┌──────────────────────────────────────────────┐\n");
        print_chinese("│            请选择操作:                        │\n");
        print_chinese("│  1. 开始损坏文件                              │\n");
        print_chinese("│  2. 显示帮助信息                              │\n");
        print_chinese("│  3. 退出程序                                  │\n");
        print_chinese("└──────────────────────────────────────────────┘\n");
        print_chinese("\n请输入选项 (1-3): ");

        if (scanf("%s", temp_str) != 1) {
            print_chinese("\n[错误] 输入无效！\n");
            continue;
        }

        if (strcmp(temp_str, "1") == 0) {
            print_chinese("\n═══ 文件损坏设置 ═══\n\n");

            print_chinese("请输入要损坏的文件路径 (支持相对路径或绝对路径):\n");
            print_chinese("> ");
            scanf("%s", input_path);

            file_size = get_file_size(input_path);
            if (file_size == 0) {
                print_chinese("\n[错误] 无法读取文件或文件为空！\n");
                continue;
            }
            print_chinese("[信息] 文件大小: ");
            printf("%zu 字节\n", file_size);

            print_chinese("\n请输入输出文件路径 (直接回车则使用默认: 原文件名_corrupted):\n");
            print_chinese("> ");
            fgets(temp_str, sizeof(temp_str), stdin);
            fgets(temp_str, sizeof(temp_str), stdin);
            temp_str[strcspn(temp_str, "\n")] = 0;

            if (strlen(temp_str) == 0) {
                strcpy(output_path, input_path);
                strcat(output_path, "_corrupted");
            } else {
                strcpy(output_path, temp_str);
            }

            print_chinese("\n请选择输入方式:\n");
            print_chinese("  1. 输入间隔数 (每多少个字节损坏一个)\n");
            print_chinese("  2. 输入百分比 (损坏总文件的百分之几)\n");
            print_chinese("请输入选项 (1-2): ");
            scanf("%s", temp_str);

            if (strcmp(temp_str, "2") == 0) {
                use_percentage = 1;
                print_chinese("\n请输入损坏百分比 (1-100):\n");
                print_chinese("> ");
                scanf("%s", temp_str);
                percentage = atoi(temp_str);
                if (percentage <= 0) percentage = 1;
                if (percentage > 100) percentage = 100;
                interval = 100 / percentage;
                if (interval < 1) interval = 1;
                print_chinese("[信息] 已转换为: 每 ");
                printf("%d", interval);
                print_chinese(" 个字节损坏一个\n");
            } else {
                use_percentage = 0;
                print_chinese("\n请输入每多少个十六进制字节损坏一个 (默认1):\n");
                print_chinese("> ");
                scanf("%s", temp_str);
                if (strlen(temp_str) > 0) {
                    interval = atoi(temp_str);
                    if (interval <= 0) {
                        interval = 1;
                    }
                }
            }

            print_chinese("\n请输入随机种子 (直接回车则使用时间戳):\n");
            print_chinese("> ");
            fgets(temp_str, sizeof(temp_str), stdin);
            fgets(temp_str, sizeof(temp_str), stdin);
            temp_str[strcspn(temp_str, "\n")] = 0;

            if (strlen(temp_str) == 0) {
                seed = (unsigned int)time(NULL);
            } else {
                seed = (unsigned int)atoi(temp_str);
            }

            print_chinese("\n═══ 确认设置 ═══\n");
            print_chinese("输入文件: ");
            print_chinese(input_path);
            print_chinese("\n输出文件: ");
            print_chinese(output_path);
            print_chinese("\n损坏模式: ");
            if (use_percentage) {
                printf("百分比模式 (%d%%)", percentage);
            } else {
                print_chinese("间隔模式");
            }
            print_chinese("\n损坏间隔: ");
            printf("%d\n", interval);
            print_chinese("随机种子: ");
            printf("%u\n", seed);

            print_chinese("\n确认开始损坏? (y/n): ");
            scanf("%s", temp_str);
            confirm = temp_str[0];

            if (confirm == 'y' || confirm == 'Y') {
                corrupt_file(input_path, output_path, interval, seed);
            } else {
                print_chinese("\n[信息] 已取消操作。\n");
            }

        } else if (strcmp(temp_str, "2") == 0) {
            print_usage();
        } else if (strcmp(temp_str, "3") == 0) {
            print_chinese("\n感谢使用！再见！\n\n");
            break;
        } else {
            print_chinese("\n[错误] 无效选项，请重新输入！\n");
        }
    }
}

static int parse_command_line(int argc, char *argv[]) {
    const char *input_path = NULL;
    const char *output_path = NULL;
    int interval = 1;
    int percentage = 0;
    int use_percentage = 0;
    unsigned int seed = 0;
    int i;
    int have_seed = 0;
    int have_interval = 0;
    size_t file_size;

    for (i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-i") == 0 && i + 1 < argc) {
            input_path = argv[++i];
        } else if (strcmp(argv[i], "-o") == 0 && i + 1 < argc) {
            output_path = argv[++i];
        } else if (strcmp(argv[i], "-n") == 0 && i + 1 < argc) {
            interval = atoi(argv[++i]);
            if (interval <= 0) interval = 1;
            have_interval = 1;
        } else if (strcmp(argv[i], "-p") == 0 && i + 1 < argc) {
            percentage = atoi(argv[++i]);
            if (percentage <= 0) percentage = 1;
            if (percentage > 100) percentage = 100;
            use_percentage = 1;
        } else if (strcmp(argv[i], "-s") == 0 && i + 1 < argc) {
            seed = (unsigned int)atoi(argv[++i]);
            have_seed = 1;
        } else if (strcmp(argv[i], "-h") == 0) {
            print_banner();
            print_usage();
            return 0;
        }
    }

    if (!input_path) {
        print_chinese("\n[错误] 必须指定输入文件！\n");
        print_usage();
        return -1;
    }

    if (have_interval && use_percentage) {
        print_chinese("\n[错误] -n 和 -p 不能同时使用！\n");
        print_usage();
        return -1;
    }

    if (use_percentage) {
        file_size = get_file_size(input_path);
        if (file_size == 0) {
            print_chinese("\n[错误] 无法读取文件或文件为空！\n");
            return -1;
        }
        interval = 100 / percentage;
        if (interval < 1) interval = 1;
        print_chinese("[信息] 文件大小: ");
        printf("%zu 字节\n", file_size);
        print_chinese("[信息] 百分比: ");
        printf("%d%%", percentage);
        print_chinese(" -> 间隔: ");
        printf("%d\n", interval);
    }

    if (!output_path) {
        static char default_output[1024];
        strcpy(default_output, input_path);
        strcat(default_output, "_corrupted");
        output_path = default_output;
    }

    if (!have_seed) {
        seed = (unsigned int)time(NULL);
    }

    return corrupt_file(input_path, output_path, interval, seed);
}

int main(int argc, char *argv[]) {
    set_utf8_console();

    if (argc > 1) {
        return parse_command_line(argc, argv);
    } else {
        interactive_mode();
        return 0;
    }
}
