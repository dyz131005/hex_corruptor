# 十六进制文件损坏器

一个使用C语言编写的Windows文件损坏工具，支持交互式界面和命令行操作。

## 编译

```bash
gcc hex_corruptor.c -o hex_corruptor.exe -static -static-libgcc -O0 -g3
```

## 使用方式

### 交互式界面

直接运行程序进入中文交互式菜单：

```bash
hex_corruptor.exe
```

### 命令行模式

```bash
hex_corruptor.exe -i <输入文件> -n <间隔>
```

## 命令行参数

| 参数 | 说明 |
|------|------|
| `-i <文件>` | 指定要损坏的文件路径（支持相对路径和绝对路径） |
| `-o <文件>` | 指定输出文件路径（默认为原文件名_corrupted） |
| `-n <数量>` | 每多少个十六进制字节损坏一个（默认1） |
| `-s <种子>` | 随机种子（默认使用时间戳） |
| `-h` | 显示帮助信息 |

## 示例

```bash
# 每100个字节损坏一个
hex_corruptor.exe -i test.bin -n 100

# 指定输出文件和随机种子
hex_corruptor.exe -i C:\path\to\file.bin -n 50 -s 12345 -o output.bin
```

## 算法

使用线性同余随机数生成器（LCG）计算损坏字节：

```
seed = (seed * 1103515245 + 12345) & 0x7fffffff
byte = seed % 256
```

## 特性

- UTF-8编码支持
- 全静态链接（-static -static-libgcc）
- 支持相对路径和绝对路径
- 中文交互界面
- 中文命令行帮助
