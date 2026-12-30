# mystl — 自编数据结构与算法库

所有容器/算法均为头文件实现（C++17），只依赖标准库的内存管理与类型工具；各实验的求解与核心算法均调用本库。

## 已实现结构与头文件

| 章节 | 结构 / 算法 | 头文件 |
|---|---|---|
| 线性表 | 向量（动态数组） | `vector.h` |
| 线性表 | 双向链表 | `list.h` |
| 线性表 | 双端队列 | `deque.h` |
| 栈与队列 | 栈（适配器） | `stack.h` |
| 栈与队列 | 队列（适配器） | `queue.h` |
| 位图 | 位集合 | `bitset.h` |
| 树 | 一般二叉树（顺序节点池 + 遍历） | `binary_tree.h` |
| 图 | 邻接矩阵（BFS、Dijkstra） | `graph_matrix.h` |
| 图 | 邻接表（BFS、Dijkstra） | `graph_list.h` |
| 搜索树 | 二叉搜索树 BST | `bst.h` |
| 搜索树 | AVL 树 | `avl_tree.h` |
| 搜索树 | 伸展树 | `splay_tree.h` |
| 搜索树 | 红黑树 | `rb_tree.h` |
| 搜索树 | B 树 | `b_tree.h` |
| 字典 | 散列表（链地址） | `hash_table.h` |
| 字典 | 跳表 | `skip_list.h` |
| 优先级队列 | 完全二叉堆 | `heap.h`（`priority_queue`） |
| 优先级队列 | 左式堆 | `leftist_heap.h` |
| 排序 | 插入、希尔、快速、归并、堆排序（带比较/搬移统计） | `sort.h` |
| 工具 | `less`、`swap` 等 | `util.h` |

## 验证入口

```bat
call D:\VS\BuildTools\VC\Auxiliary\Build\vcvars64.bat
cl /nologo /std:c++17 /utf-8 /EHsc /O2 /I mystl /Fe:_local\selfcheck.exe /Fo:_local\ mystl\selfcheck.cpp
_local\selfcheck.exe
```

`selfcheck.cpp` 覆盖向量、链表、双端队列、栈、队列、位图、二叉树遍历、优先队列、左式堆、邻接矩阵/邻接表最短路、BST/AVL/伸展树/红黑树/B 树/散列表/跳表以及排序算法，期望输出：

```
mystl selfcheck: ALL PASSED
```

四个实验的验收运行分别见仓库根目录 `README.md` 与各 `exp/expN/main.cpp` 顶部注释。
