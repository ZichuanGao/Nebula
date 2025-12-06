# Nebula C++ 全流程指南

Nebula 是一个使用 **CMake + C++20** 搭建的练习仓库，目标是“像刷题一样写程序”：

- `src/nebula/*.cpp` 与 `include/nebula/*.h` 会被打包成静态库 **`nebula_core`**，提供链表、二叉树、图、并查集等工具。
- 任何放在 `apps/<name>/main.cpp` 的程序都会自动成为可执行文件 `<name>` 并链接 `nebula_core`。
- Debug 构建默认启用 AddressSanitizer + UBSanitizer，方便定位越界/未定义行为。

> 当前仓库包含两个入口：`apps/app` 的命令行演示 + `ui/index.html` 的浏览器 GUI，二者都能一次体验链表、二叉树、图、并查集。

下文将覆盖环境准备、命令行 & VS Code 工作流、示例介绍、如何新增 app、数据结构 API、CMake 配置以及常见问题。如果你只想立刻跑起来，可先看下面的“一分钟上手”。

---

## 0. 一分钟上手（只需复制粘贴）

```bash
git clone <本仓库> Nebula && cd Nebula    # 若已在仓库内，可跳过
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build -j
./build/app
```

执行完将看到“欢迎来到 Nebula 数据结构体验台!”等提示，说明静态库与示例 app 均已构建完成。若想完全清空并重来，只需 `rm -rf build`。上述命令分别完成：

1. 克隆（或进入）仓库。
2. 在 `build/` 下生成 Debug 配置（自动启用 Sanitizer）。
3. 编译 `nebula_core` + `apps/app`。
4. 运行可执行文件验证环境。

---

## 1. 环境准备（逐项检查）

| 步骤 | 操作 | 验证方式 |
| --- | --- | --- |
| 1 | 安装 CMake ≥ 3.16 | `cmake --version` 输出版本号 |
| 2 | 准备 C++20 编译器 | macOS：`xcode-select --install`<br>Linux：`sudo apt install build-essential clang`<br>Windows：安装 Visual Studio / Build Tools 并在 VS Code 里选择对应 kit |
| 3 | （可选）安装 VS Code + `ms-vscode.cmake-tools` 插件 | VS Code 左下角出现 CMake 状态栏，命令面板可执行 “CMake: Configure” |
| 4 | （可选）设置代理或显式指定编译器 | 若 configure 下载缓慢，可先配置 `http_proxy`/`https_proxy`；或在命令前设置 `CC`/`CXX`（例：`CC=clang CXX=clang++`） |

> 首次 `cmake -S . -B build` 会自动探测可用编译器；若需要切换，在 VS Code 使用 “CMake: Select Kit” 或在命令行重新设置 `CC/CXX`。

---

## 2. 目录结构

```
Nebula/
├── CMakeLists.txt          # 顶层 CMake
├── include/nebula/         # 头文件：list.h / tree.h / graph.h / disjoint_set.h / nebula.h
├── src/nebula/             # 上述头文件的实现 (.cpp)
├── apps/                   # 每个子目录对应一个可执行程序
│   └── app/main.cpp        # 当前示例（命令行 Playground）
├── ui/                     # 浏览器 GUI（三个静态文件即可打开）
└── build/                  # CMake 生成目录，可删
```

- **复用逻辑**：`include/nebula` + `src/nebula` 会被编译进 `nebula_core` 供所有 app 链接；`include/nebula/nebula.h` 是一个聚合头，会 `#include` 这四个具体头文件，省得逐个手动引用。
- **单题实验**：在 `apps/<name>/` 放置 `main.cpp` 就会生成 target `<name>`。
- **构建产物**：全部位于 `build/`，删除即可彻底清缓存。

---

## 3. 命令行工作流

所有命令均在仓库根目录运行，执行顺序如下（每一步都有明确目的，可单独重复）：

```bash
# 1) 生成 Debug 构建目录（含 Sanitizer）
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug

# 2) 编译全部目标（nebula_core + apps 内的可执行文件）
cmake --build build -j

# 3) 运行示例 app（apps/app -> target app）
./build/app

# 4) 查看所有 target
cmake --build build --target help

# 5) 仅重新编译 nebula_core
cmake --build build --target nebula_core

# 6) 切换 Release
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j

# 7) 完整清理
rm -rf build
```

> 如果 `cmake --build build --target help` 中仍显示 `ds_demo` 之类的旧目标，执行第 7 步清理即可。

- **步骤 1**：`cmake -S . -B build ...` 会创建/更新 `build/`，并根据 `CMakeLists.txt` 生成 Ninja/Makefile 等编译脚本。
- **步骤 2**：`cmake --build build` 读取刚生成的脚本，把 `nebula_core` 和所有自动发现的 app 都编译出来。
- **步骤 3**：执行 `./build/app`，会进入一个中文交互界面，依次体验链表/二叉树/图/并查集，确认示例已正确运行。
- **浏览器 GUI**：若想图形化体验，可直接打开 `ui/index.html`（不依赖编译结果，只要浏览器即可）。
- **步骤 4**：`--target help` 会列出当前 `build/` 中已有的目标名称；如果你新建了 `apps/foo` 就能在这里看到 `foo`。
- **步骤 5/6**：可单独复用——只需要更新库或切换 Release 的时候，不必重跑全部命令。
- **步骤 7**：彻底清缓存，适用于切换编译器、移除旧 app 或解决莫名构建错误。

运行 `./build/app` 时可见如下欢迎界面，方便你确认程序确实编译成功：

```
$ ./build/app
欢迎来到 Nebula 数据结构体验台 (人性化版)!
你可以随时 Ctrl+D 退出。

请选择需要体验的模块：
  1) 链表 List
  2) 二叉树 BinaryTree
  3) 图 Graph
  4) 并查集 DisjointSet
  0) 退出
```

**常用小技巧**

- `cmake --build build --target <name> -j8`：只编译指定 app，`-j` 数值按 CPU 调整。
- `cmake -S . -B build -DCMAKE_BUILD_TYPE=RelWithDebInfo`：想兼顾优化与调试信息时，可切到 `RelWithDebInfo`。
- `ln -sf build/compile_commands.json .`：若使用 clangd/ccls，可软链接编译数据库到仓库根目录。

---

## 4. VS Code 工作流

1. **打开仓库**（`File -> Open Folder...`），CMake Tools 会自动提示选择 kit/构建类型。
2. **Configure**：命令面板 `⇧⌘P / Ctrl+Shift+P` 输入 “CMake: Configure”（首次会自动执行）。
3. **选择 Debug/Release**：状态栏左侧选择构建类型。
4. **构建**：点击状态栏的 “Build” 或命令面板 “CMake: Build”。
5. **运行/调试**：状态栏 target 列表选择 `app`，点击 ▶️ 或使用 “CMake: Debug/Run Without Debugging”。
6. **传参/环境变量**：在 `.vscode/settings.json` 添加：
   ```json
   {
     "cmake.debugConfig": {
       "args": ["--level", "hard"],
       "env":  { "MY_FLAG": "1" }
     }
   }
   ```
7. **清理缓存**：命令面板 “CMake: Delete Cache and Reconfigure” 或手动删除 `build/`。

---

## 5. 现有示例：Nebula Playground

同一套示例同时提供命令行与浏览器 GUI，两边的业务逻辑保持一致，可按需选择。

### 5.1 命令行版（`apps/app/main.cpp`）

- **运行**：
  ```bash
  cmake --build build --target app
  ./build/app
  ```
- **亮点**：
  - 菜单式导航 + 输入校验，适合在终端里演示或和刷题代码一起调试。
  - 会输出链表序列、树的逐层遍历、图的邻接表/BFS/DFS/最短步数、并查集的代表元分布。

复制 `apps/app` 目录即可快速创建自己的题目目录，把 `main.cpp` 改成需要的逻辑。

### 5.2 浏览器 GUI（`ui/index.html`）

- **打开方式**：双击 `ui/index.html`（或 `python -m http.server` 后访问 http://localhost:8000/ui/ ）。
- **技术栈**：纯静态 HTML + CSS + 原生 JS，不依赖任何构建工具，直接放到浏览器就能跑。
- **交互**：支持输入链表/层序/边列表/合并对，实时渲染 chip、树层级、图可视化（Canvas）以及并查集分组。
- **使用场景**：想展示给同学 / 非开发者时可直接分享这个页面，也可结合投影/录屏做讲解。

如果想自己定制 GUI，可把 `ui/` 复制出去改动即可，不会影响 C++ 构建。

---

## 6. 新增 / 维护 app

### 6.1 创建 `apps/foo`

```bash
mkdir -p apps/foo
cat <<'CPP' > apps/foo/main.cpp
#include <iostream>
#include "nebula/nebula.h"

int main() {
    nebula::List nums = nebula::make_list({1, 2, 3});
    for (int v : nums.values()) std::cout << v << ' ';
    std::cout << "\\n";
    return 0;
}
CPP

cmake -S . -B build          # 让 CMake 重新发现 foo
cmake --build build --target foo
./build/foo
```

- 构建完成后可通过 `cmake --build build --target help | grep foo` 验证目标已注册。

### 6.2 删除 / 重命名

1. 修改 `apps/<name>` 目录。
2. 重新 configure（`cmake -S . -B build` 或 VS Code 中 “CMake: Configure”）。
3. 若 `build/` 里仍残留旧目标，执行 `rm -rf build` 重建。

### 6.3 传参与日志

- 命令行：`./build/foo --input sample.txt --verbose`。
- VS Code：配置 `cmake.debugConfig.args`。

### 6.4 往 `nebula_core` 中添加公共代码

如果你写出了可复用的工具函数/数据结构，照以下步骤即可把它们放进公共库，供所有 app 使用：

1. 在 `include/nebula/` 下新增头文件，例如 `matrix.h`，并在 `nebula/nebula.h` 中 `#include "nebula/matrix.h"`。
2. 在 `src/nebula/` 下新增对应 `matrix.cpp` 并实现函数/类逻辑。
3. 无需修改 CMake，顶层脚本会自动把 `src/nebula/*.cpp` 全部编译进 `nebula_core`。
4. 在任意 app 中 `#include "nebula/matrix.h"` 即可使用。

---

## 7. 数据结构工具包（`#include "nebula/nebula.h"`）

`include/nebula/` 目录下的 `list.h / tree.h / graph.h / disjoint_set.h` 分别定义了四种数据结构，`nebula.h` 只是一个聚合头，等价于一次性 `#include` 四个文件。平时只需要 `#include "nebula/nebula.h"` 并 `using namespace nebula;` 即可使用所有类型。

| 模块 | 核心结构 | 常用辅助函数 |
| --- | --- | --- |
| List | `nebula::List` / `nebula::ListNode` | `make_list`, `clone_list`, `List::values()` |
| Tree | `nebula::BinaryTree` / `nebula::TreeNode` | 构造函数（层序）、`level_order`, `clone_tree` |
| Graph | `nebula::Graph` / `nebula::Edge` | `add_edge`, `bfs`, `dfs`, `shortest_unweighted`, `make_graph` |
| Disjoint Set | `nebula::DisjointSet` | `make_set`, `find`, `unite`, `components` |

### 7.1 Singly Linked List

- `struct ListNode { int val; ListNode* next; };`
- `class List`：
  - 构造：`List(const std::vector<int>&)`, `List(std::initializer_list<int>)`, `explicit List(ListNode*)`。
  - 操作：`push_front`, `push_back`, `head`, `size`, `values`。
  - 资源：`release()` 转交原始链表；析构负责清理托管节点。
- 辅助函数：`List make_list(const std::vector<int>&)`、`ListNode* clone_list(const ListNode*)`。

```cpp
List nums = make_list({1, 2, 3});
nums.push_back(4);
for (int v : nums.values()) std::cout << v << ' ';
auto raw = nums.release();   // raw 需要调用者 delete
// 终端输出：1 2 3 4 
```

### 7.2 Binary Tree

- `struct TreeNode { int val; TreeNode* left; TreeNode* right; };`
- `class BinaryTree`：
  - 支持用 `std::vector<std::optional<int>>` 构造（层序，`nullopt` 表示空）。
  - `root()`, `release()`, `level_order()`。
  - 移动构造/赋值 + 显式栈析构，避免深度过大导致栈溢出。
- 工具：`TreeNode* clone_tree(const TreeNode* root)`。

```cpp
BinaryTree tree({1, 2, 3, std::nullopt, 4});
auto repr = tree.level_order();
TreeNode* raw = tree.release();
BinaryTree copy(raw); // 重新托管
// repr == {1,2,3,nullopt,4}
```

### 7.3 Graph

- `struct Edge { std::size_t u, v; int weight = 1; };`
- `class Graph`：
  - `Graph(std::size_t nodes, bool directed = false)`, `resize`, `add_edge`, `neighbors`。
  - `bfs`, `dfs`, `shortest_unweighted`（均进行越界检查，内部用显式栈/队列）。
- 工具：`Graph make_graph(std::size_t nodes, const std::vector<Edge>& edges, bool directed = false)`。

```cpp
Graph g(4);
g.add_edge(0, 1);
g.add_edge(1, 2);
g.add_edge(0, 3);
auto order = g.dfs(0);
auto dist  = g.shortest_unweighted(0);
// order 可能是 {0,3,1,2}；dist == {0,1,2,1}
```

### 7.4 Disjoint Set (Union-Find)

- `class DisjointSet`：
  - `explicit DisjointSet(std::size_t size = 0);`
  - `std::size_t make_set();`
  - `std::size_t find(std::size_t x);`（迭代式路径压缩，越界抛出 `std::out_of_range`）
  - `bool unite(std::size_t a, std::size_t b);`（按秩合并）
  - `size()`, `components()`

```cpp
DisjointSet dsu(5);
dsu.unite(0, 1);
dsu.unite(3, 4);
std::cout << dsu.components() << "\\n";
auto extra = dsu.make_set();
dsu.unite(extra, 2);
// 输出的 components: 3，然后 make_set 后变成 4
```

---

## 8. CMake 细节（了解即可）

```cmake
add_library(nebula_options INTERFACE)
target_compile_options(nebula_options INTERFACE -Wall -Wextra -Wpedantic)

add_library(nebula_sanitizers INTERFACE)
target_compile_options(nebula_sanitizers INTERFACE
  "$<$<CONFIG:Debug>:-fsanitize=address,undefined>")
target_link_options(nebula_sanitizers INTERFACE
  "$<$<CONFIG:Debug>:-fsanitize=address,undefined>")
```

- `nebula_core` 与所有 app 都链接 `nebula_options` + `nebula_sanitizers`。
- 如果暂时不想开 Sanitizer，可切换 Release 构建，或删去 `nebula_sanitizers` 依赖。
- `build/compile_commands.json` 会随着 build 自动生成，可直接供 clangd/ccls/VS Code 使用。
- 想对特定 app 关闭 Sanitizer，可在该 target 上移除依赖，例如在 CMake 中添加 `target_link_libraries(foo PRIVATE -undefine-sanitizers)`（或单独建一个 `no_san` 接口库）。

构建完成后 `build/` 目录中常见文件说明：

| 路径 | 说明 |
| --- | --- |
| `build/app` | 当前示例可执行文件（其它 app 以同名方式生成） |
| `build/libnebula_core.a` | 静态库，包含 `src/nebula/*.cpp` 的实现 |
| `build/compile_commands.json` | LSP/clangd 可读的编译数据库 |
| `build/CMakeCache.txt` | CMake 配置缓存，删除 `build/` 会自动清理 |

---

## 9. 常用命令速查

| 操作 | 命令 |
| --- | --- |
| Debug 构建 | `cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug && cmake --build build -j` |
| Release 构建 | `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release && cmake --build build -j` |
| 运行 app | `cmake --build build --target app && ./build/app` |
| 查看 target | `cmake --build build --target help` |
| 只构建库 | `cmake --build build --target nebula_core` |
| 清理缓存 | `rm -rf build` |

---

## 10. 常见问题 & 排错

1. **target 列表里出现 `ds_demo` 这类旧目标** → 删除 `build/` 后重新 `cmake -S . -B build`。
2. **链接报 “multiple definition of `main`”** → 确保 `main.cpp` 只存在 `apps/<name>/`。
3. **Sanitizer 报错** → 按提示修复内存/UB 问题；若只想临时关闭，切到 Release 或移除 `nebula_sanitizers`。
4. **CMake 找不到编译器** → 在 VS Code 选择正确 kit，或在命令前设置 `CC`/`CXX`（例：`CC=clang CXX=clang++ cmake -S . -B build`）。
5. **构建速度慢** → 使用 `cmake --build build -j$(sysctl -n hw.logicalcpu)`（macOS）或 `-j$(nproc)`（Linux）提高并行度。

---

## 11. 下一步可以做什么？

- 在 `src/nebula/` 中不断累积你的工具函数、常用数据结构或解题模板。
- 在 `apps/` 下创建多个目录，把不同题目拆成独立 target，互不影响。
- 如需单元测试，可在 `apps/<name>/` 中引入 Catch2/GoogleTest，或额外 `add_executable(tests ...)`。
- 搭建 CI（GitHub Actions 等）：
  ```yaml
  - run: cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
  - run: cmake --build build -j
  - run: ctest --test-dir build --output-on-failure
  ```

祝你刷题顺利、玩得开心！
