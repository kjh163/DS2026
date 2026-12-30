# 算法与数据结构课程实验（DS2026）

- 姓名：马浩然　学号：2400305211　班级：智能2班
- 四个实验均使用 C++17 完成，核心数据结构与算法由自编 `mystl/` 提供；标准库仅用于文件读写、字符串、计时与测试核对。

## 目录结构

```
DS2026/
├── README.md
├── mystl/                  自编数据结构与算法库（头文件 + selfcheck.cpp）
│   └── README.md           已实现结构清单与验证入口
└── exp/
    ├── exp1/ main.cpp      report.pdf   表达式计算器
    ├── exp2/ main.cpp      report.pdf   Huffman 文本编解码
    ├── exp3/ main.cpp      report.pdf   中国计量大学校园导航
    └── exp4/ main.cpp      report.pdf   百万条计量检测记录排序
```

演示用的小样本数据位于 `exp/expN/data/`（随仓库提交）；`exp/exp4/data/benchmark/`、`exp/exp4/data/external/` 的大规模基准数据仅放在本地，不进入 Git。程序生成的排序清单与临时文件位于 `exp/exp4/output/`、`_local/`（均忽略）。

## 编译环境

- Windows 11 x64（10.0.26100），Intel Core i9-14900HX，16 GB 内存
- Visual Studio 2022 Build Tools，MSVC 19.44（`cl`），选项 `/std:c++17 /utf-8 /EHsc /O2`
- Git 2.56

## 构建

在仓库根目录打开命令提示符，先加载编译环境，再编译各入口与自检（输出统一放在 `_local/`）：

```bat
call D:\VS\BuildTools\VC\Auxiliary\Build\vcvars64.bat
cl /nologo /std:c++17 /utf-8 /EHsc /O2 /I mystl /Fe:_local\exp1.exe /Fo:_local\ exp\exp1\main.cpp
cl /nologo /std:c++17 /utf-8 /EHsc /O2 /I mystl /Fe:_local\exp2.exe /Fo:_local\ exp\exp2\main.cpp
cl /nologo /std:c++17 /utf-8 /EHsc /O2 /I mystl /Fe:_local\exp3.exe /Fo:_local\ exp\exp3\main.cpp
cl /nologo /std:c++17 /utf-8 /EHsc /O2 /I mystl /Fe:_local\exp4.exe /Fo:_local\ exp\exp4\main.cpp
cl /nologo /std:c++17 /utf-8 /EHsc /O2 /I mystl /Fe:_local\selfcheck.exe /Fo:_local\ mystl\selfcheck.cpp
```

## 运行（均从仓库根目录运行）

| 入口 | 默认命令 | 数据 / 说明 |
|---|---|---|
| 实验一 表达式计算器 | `_local\exp1.exe` | 读取 `exp/exp1/data/expressions.txt`，逐行输出数值或错误；`_local\exp1.exe -` 从标准输入逐行读取，`_local\exp1.exe <文件>` 读取指定文件 |
| 实验二 Huffman 文本编解码 | `_local\exp2.exe` | 依次运行 `exp/exp2/data/tiny_aaabbc.txt`（自建自编）、`exp/exp2/data/avalon_frequencies.txt` + `@Dream!`、`exp/exp2/data/training_letters.txt`；自定义用法 `_local\exp2.exe <语料/频数表> <文本文件\|@字面文本>` |
| 实验三 校园导航 | `_local\exp3.exe` | 默认演示 `exp/exp3/data/campus_map.txt` 并自动载入 `exp/exp3/data/campus_map_unreachable.txt` 验证不可达；交互用法 `_local\exp3.exe exp\exp3\data\campus_map.txt --stdin`，命令 `bfs/distance [经停]/close/open` |
| 实验四 计量记录排序 | `_local\exp4.exe` | 默认演示 `exp/exp4/data/readings_demo.txt` 的逐趟结果与 `exp/exp4/data/benchmark/random_1000000.txt` 的百万条汇总；`_local\exp4.exe --bench` 运行九份基准（1 万/10 万/100 万 × 乱序/近乎有序/按工位分段，各算法 3 次取中位数，含 1 万条直接插入对照），结果写入 `exp/exp4/output/`；`_local\exp4.exe <输入> [输出]` 处理自定义输入 |
| 库自检 | `_local\selfcheck.exe` | 期望输出 `mystl selfcheck: ALL PASSED` |

## 实验报告

每份报告使用课程提供的 `人工智能系-实验报告模板.docx` 排版，已导出 PDF：

- `exp/exp1/report.pdf`
- `exp/exp2/report.pdf`
- `exp/exp3/report.pdf`
- `exp/exp4/report.pdf`

## 数据说明

- 解压 `DS2026_学生示例数据.zip` 后，`exp/` 已合并到本仓库目录；说明见 `README_数据说明.txt`。
- Git 仓库保留演示小样本、源码和报告；`exp/exp4/data/benchmark/`、`exp/exp4/data/external/`（大规模基准与外排数据）以及 `exp/exp4/output/`、`_local/` 只保存在本地（见 `.gitignore`）。
- 实验四的分位数位置采用 `ceil(p×n)`（1 基），超差判定为 `|误差| > 100 μm`；导出的排序清单保留编号、工位和带符号误差，格式与输入一致。
