#include "nebula/nebula.h"

#include <algorithm>
#include <cctype>
#include <iostream>
#include <limits>
#include <optional>
#include <queue>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace {

std::optional<std::string> read_line(const std::string& prompt) {
    std::cout << prompt;
    std::cout.flush();
    std::string line;
    if (!std::getline(std::cin, line))
        return std::nullopt;
    if (!line.empty() && line.back() == '\r')
        line.pop_back();
    return line;
}

std::optional<long long> parse_long_long(const std::string& text) {
    if (text.empty())
        return std::nullopt;
    std::istringstream iss(text);
    long long value;
    char leftover;
    if (!(iss >> value))
        return std::nullopt;
    if (iss >> leftover)
        return std::nullopt;
    return value;
}

std::optional<int> parse_int_value(const std::string& text) {
    auto parsed = parse_long_long(text);
    if (!parsed)
        return std::nullopt;
    if (*parsed < std::numeric_limits<int>::min() || *parsed > std::numeric_limits<int>::max())
        return std::nullopt;
    return static_cast<int>(*parsed);
}

std::optional<std::size_t> parse_index(const std::string& text) {
    auto parsed = parse_long_long(text);
    if (!parsed || *parsed < 0)
        return std::nullopt;
    return static_cast<std::size_t>(*parsed);
}

void sanitize_common_delimiters(std::string& text) {
    for (char& ch : text) {
        switch (ch) {
            case ',':
            case ';':
            case '[':
            case ']':
            case '{':
            case '}':
            case '(':
            case ')':
                ch = ' ';
                break;
            default:
                break;
        }
    }
}

std::vector<int> parse_int_list(std::string text) {
    sanitize_common_delimiters(text);
    std::vector<int> values;
    std::istringstream iss(text);
    int value;
    while (iss >> value)
        values.push_back(value);
    return values;
}

std::vector<std::optional<int>> parse_optional_ints(std::string text) {
    sanitize_common_delimiters(text);
    std::vector<std::optional<int>> values;
    std::istringstream iss(text);
    std::string token;
    while (iss >> token) {
        std::string lowered;
        lowered.reserve(token.size());
        for (char ch : token)
            lowered.push_back(static_cast<char>(std::tolower(static_cast<unsigned char>(ch))));
        if (lowered == "null" || lowered == "none" || lowered == "." || lowered == "x") {
            values.push_back(std::nullopt);
            continue;
        }
        std::istringstream value_stream(token);
        int val;
        if (value_stream >> val)
            values.push_back(val);
    }
    return values;
}

std::vector<nebula::Edge> parse_edge_list(std::string text, std::size_t nodes) {
    for (char& ch : text) {
        if (ch == '-' || ch == '>' || ch == ':' || ch == '/' || ch == ',')
            ch = ' ';
    }
    std::istringstream iss(text);
    std::vector<nebula::Edge> edges;
    long long u;
    long long v;
    while (iss >> u >> v) {
        if (u < 0 || v < 0)
            continue;
        auto su = static_cast<std::size_t>(u);
        auto sv = static_cast<std::size_t>(v);
        if (su >= nodes || sv >= nodes)
            continue;
        edges.push_back({su, sv, 1});
    }
    return edges;
}

std::vector<nebula::Edge> default_edges(std::size_t nodes) {
    std::vector<nebula::Edge> edges;
    if (nodes == 0)
        return edges;
    for (std::size_t i = 0; i + 1 < nodes; ++i)
        edges.push_back({i, i + 1, 1});
    if (nodes >= 4)
        edges.push_back({0, nodes - 1, 1});
    if (nodes >= 5)
        edges.push_back({1, nodes - 2, 1});
    return edges;
}

template <typename T>
std::string format_sequence(const std::vector<T>& seq) {
    std::ostringstream oss;
    oss << '[';
    for (std::size_t i = 0; i < seq.size(); ++i) {
        if (i)
            oss << ", ";
        oss << seq[i];
    }
    oss << ']';
    return oss.str();
}

std::string format_optional_sequence(const std::vector<std::optional<int>>& seq) {
    std::ostringstream oss;
    oss << '[';
    for (std::size_t i = 0; i < seq.size(); ++i) {
        if (i)
            oss << ", ";
        if (seq[i])
            oss << *seq[i];
        else
            oss << "null";
    }
    oss << ']';
    return oss.str();
}

bool wait_for_menu() {
    auto line = read_line("\n按回车返回主菜单...");
    return line.has_value();
}

void run_list_demo() {
    std::cout << "\n=== 链表体验 ===\n";
    std::cout << "提示：输入空格分隔的整数，直接回车将使用默认 [1, 2, 3, 4]." << std::endl;
    auto input = read_line("节点序列> ");
    if (!input)
        return;
    auto values = parse_int_list(*input);
    if (values.empty())
        values = {1, 2, 3, 4};
    nebula::List list(values);
    std::cout << "链表长度：" << list.size() << "\n当前内容：" << format_sequence(list.values()) << '\n';

    auto front = read_line("想在头部插入一个数字吗？(直接回车跳过) ");
    if (!front)
        return;
    if (!front->empty()) {
        if (auto val = parse_int_value(*front)) {
            list.push_front(*val);
            std::cout << "已在头部插入 " << *val << '\n';
        } else {
            std::cout << "抱歉，未能识别该数值，已跳过。\n";
        }
    }

    auto back = read_line("想在尾部追加一个数字吗？(直接回车跳过) ");
    if (!back)
        return;
    if (!back->empty()) {
        if (auto val = parse_int_value(*back)) {
            list.push_back(*val);
            std::cout << "已在尾部追加 " << *val << '\n';
        } else {
            std::cout << "抱歉，未能识别该数值，已跳过。\n";
        }
    }

    auto snapshot = list.values();
    std::cout << "更新后的链表：" << format_sequence(snapshot) << '\n';
    wait_for_menu();
}

void run_tree_demo() {
    std::cout << "\n=== 二叉树体验 ===\n";
    std::cout << "提示：使用层序输入，null 或 . 表示空节点，示例：1 2 3 null 5" << std::endl;
    auto input = read_line("层序序列> ");
    if (!input)
        return;
    auto options = parse_optional_ints(*input);
    if (options.empty())
        options = {1, 2, 3, std::nullopt, 5, std::nullopt, 4};
    nebula::BinaryTree tree(options);
    if (!tree.root()) {
        std::cout << "生成了一棵空树。" << std::endl;
        wait_for_menu();
        return;
    }

    auto serialized = tree.level_order();
    std::cout << "标准层序：" << format_optional_sequence(serialized) << '\n';

    std::queue<std::pair<const nebula::TreeNode*, std::size_t>> q;
    q.push({tree.root(), 0});
    std::vector<std::vector<int>> per_level;
    while (!q.empty()) {
        auto [node, depth] = q.front();
        q.pop();
        if (!node)
            continue;
        if (depth == per_level.size())
            per_level.emplace_back();
        per_level[depth].push_back(node->val);
        if (node->left)
            q.push({node->left, depth + 1});
        if (node->right)
            q.push({node->right, depth + 1});
    }

    std::cout << "逐层展开：\n";
    for (std::size_t depth = 0; depth < per_level.size(); ++depth)
        std::cout << "  第 " << depth << " 层：" << format_sequence(per_level[depth]) << '\n';

    wait_for_menu();
}

void print_adj_list(const nebula::Graph& graph) {
    std::cout << "邻接表：\n";
    for (std::size_t node = 0; node < graph.size(); ++node) {
        std::cout << "  " << node << " -> ";
        const auto& neigh = graph.neighbors(node);
        if (neigh.empty()) {
            std::cout << "(无)\n";
            continue;
        }
        for (std::size_t i = 0; i < neigh.size(); ++i) {
            std::cout << neigh[i].first;
            if (neigh[i].second != 1)
                std::cout << "(w=" << neigh[i].second << ')';
            if (i + 1 < neigh.size())
                std::cout << ", ";
        }
        std::cout << '\n';
    }
}

void run_graph_demo() {
    std::cout << "\n=== 图体验 ===\n";
    auto node_line = read_line("节点数量(默认 5)> ");
    if (!node_line)
        return;
    std::size_t nodes = 5;
    if (!node_line->empty())
        nodes = parse_index(*node_line).value_or(nodes);
    if (nodes == 0) {
        std::cout << "至少需要 1 个节点，自动改为 1。\n";
        nodes = 1;
    }

    auto edge_line = read_line("输入边(示例 0-1 1-2，回车使用默认)： ");
    if (!edge_line)
        return;
    auto edges = edge_line->empty() ? default_edges(nodes) : parse_edge_list(*edge_line, nodes);
    if (edges.empty()) {
        std::cout << "未解析到任何有效边，使用默认连接。\n";
        edges = default_edges(nodes);
    }

    nebula::Graph graph(nodes);
    for (const auto& edge : edges)
        graph.add_edge(edge.u, edge.v, edge.weight);
    print_adj_list(graph);

    auto start_line = read_line("选择遍历起点(默认 0)> ");
    if (!start_line)
        return;
    std::size_t start = 0;
    if (!start_line->empty())
        start = std::min(graph.size() - 1, parse_index(*start_line).value_or(0));

    auto bfs = graph.bfs(start);
    auto dfs = graph.dfs(start);
    auto dist = graph.shortest_unweighted(start);

    std::cout << "BFS 顺序：" << format_sequence(bfs) << '\n';
    std::cout << "DFS 顺序：" << format_sequence(dfs) << '\n';
    std::cout << "最短步数 (不可达以 -1 表示)：\n";
    for (std::size_t i = 0; i < dist.size(); ++i)
        std::cout << "  " << i << ": " << dist[i] << '\n';

    wait_for_menu();
}

void run_disjoint_set_demo() {
    std::cout << "\n=== 并查集体验 ===\n";
    auto size_line = read_line("初始元素数量(默认 6)> ");
    if (!size_line)
        return;
    std::size_t size = 6;
    if (!size_line->empty())
        size = std::max<std::size_t>(1, parse_index(*size_line).value_or(size));
    nebula::DisjointSet dsu(size);

    auto extra_line = read_line("需要额外创建多少个单独节点？(回车跳过) ");
    if (!extra_line)
        return;
    if (!extra_line->empty()) {
        auto extra = parse_index(*extra_line).value_or(0);
        for (std::size_t i = 0; i < extra; ++i)
            dsu.make_set();
    }

    std::cout << "输入想合并的下标对，例如：0 3。直接回车结束。\n";
    while (true) {
        auto pair_line = read_line("合并> ");
        if (!pair_line)
            return;
        if (pair_line->empty())
            break;
        auto tokens = parse_int_list(*pair_line);
        if (tokens.size() < 2) {
            std::cout << "至少需要两个数字。\n";
            continue;
        }
        if (tokens[0] < 0 || tokens[1] < 0) {
            std::cout << "索引必须 >= 0。\n";
            continue;
        }
        std::size_t a = static_cast<std::size_t>(tokens[0]);
        std::size_t b = static_cast<std::size_t>(tokens[1]);
        if (a >= dsu.size() || b >= dsu.size()) {
            std::cout << "有效范围为 [0, " << dsu.size() - 1 << "]。\n";
            continue;
        }
        bool merged = dsu.unite(a, b);
        if (merged)
            std::cout << "成功合并节点 " << a << " 与 " << b << "。\n";
        else
            std::cout << "节点 " << a << " 和 " << b << " 已经在同一集合中。\n";
    }

    std::cout << "当前连通块数量：" << dsu.components() << '\n';
    std::cout << "代表元情况：\n";
    for (std::size_t i = 0; i < dsu.size(); ++i)
        std::cout << "  " << i << " -> " << dsu.find(i) << '\n';

    wait_for_menu();
}

} // namespace

int main() {
    std::cout << "欢迎来到 Nebula 数据结构体验台 (人性化版)!\n";
    std::cout << "你可以随时 Ctrl+D 退出。\n";
    while (true) {
        std::cout << "\n请选择需要体验的模块：\n";
        std::cout << "  1) 链表 List\n";
        std::cout << "  2) 二叉树 BinaryTree\n";
        std::cout << "  3) 图 Graph\n";
        std::cout << "  4) 并查集 DisjointSet\n";
        std::cout << "  0) 退出\n";
        auto choice_line = read_line("输入编号> ");
        if (!choice_line)
            break;
        if (choice_line->empty())
            continue;
        auto choice = parse_long_long(*choice_line);
        if (!choice) {
            std::cout << "请输入有效的数字。\n";
            continue;
        }
        switch (*choice) {
            case 1:
                run_list_demo();
                break;
            case 2:
                run_tree_demo();
                break;
            case 3:
                run_graph_demo();
                break;
            case 4:
                run_disjoint_set_demo();
                break;
            case 0:
                std::cout << "期待下次再见！\n";
                return 0;
            default:
                std::cout << "选项 " << *choice << " 暂未提供，请重新输入。\n";
                break;
        }
    }
    std::cout << "输入流已结束，程序退出。\n";
    return 0;
}
