'use strict';

const DEFAULT_LIST = [1, 2, 3, 4];
const DEFAULT_TREE = [1, 2, 3, null, 5, null, 4];

function sanitizeDelimiters(text) {
    return text
        .replace(/[\[\]\{\}\(\),;\|]/g, ' ')
        .replace(/\s+/g, ' ')
        .trim();
}

function parseNumberList(text) {
    if (!text || !text.trim())
        return [];
    const raw = sanitizeDelimiters(text).split(' ');
    const values = [];
    raw.forEach((token) => {
        if (!token)
            return;
        const num = Number(token);
        if (Number.isFinite(num))
            values.push(Math.trunc(num));
    });
    return values;
}

function parseSingleInt(value) {
    if (!value || !value.trim())
        return null;
    const num = Number(value.trim());
    if (!Number.isFinite(num))
        return null;
    return Math.trunc(num);
}

function formatSequence(arr) {
    return `[${arr.join(', ')}]`;
}

function renderList(values) {
    const summaryEl = document.getElementById('listSummary');
    const chipsEl = document.getElementById('listChips');
    summaryEl.textContent = `链表长度：${values.length} | 序列：${formatSequence(values)}`;
    chipsEl.innerHTML = '';
    values.forEach((value) => {
        const chip = document.createElement('span');
        chip.className = 'chip';
        chip.textContent = value;
        chipsEl.appendChild(chip);
    });
}

function parseOptionalList(text) {
    if (!text || !text.trim())
        return [];
    const raw = sanitizeDelimiters(text).split(' ');
    const values = [];
    raw.forEach((token) => {
        if (!token)
            return;
        const lower = token.toLowerCase();
        if (lower === 'null' || lower === '.' || lower === 'x') {
            values.push(null);
            return;
        }
        const num = Number(token);
        if (Number.isFinite(num))
            values.push(Math.trunc(num));
    });
    return values;
}

function buildTree(values) {
    if (!values.length || values[0] == null)
        return null;
    const root = { val: values[0], left: null, right: null };
    const queue = [root];
    let index = 1;
    while (queue.length && index < values.length) {
        const node = queue.shift();
        if (!node)
            continue;
        if (index < values.length && values[index] != null) {
            node.left = { val: values[index], left: null, right: null };
            queue.push(node.left);
        }
        index += 1;
        if (index < values.length && values[index] != null) {
            node.right = { val: values[index], left: null, right: null };
            queue.push(node.right);
        }
        index += 1;
    }
    return root;
}

function levelOrder(root) {
    const result = [];
    if (!root)
        return result;
    const queue = [root];
    while (queue.length) {
        const node = queue.shift();
        if (!node) {
            result.push(null);
            continue;
        }
        result.push(node.val);
        queue.push(node.left);
        queue.push(node.right);
    }
    while (result.length && result[result.length - 1] == null)
        result.pop();
    return result;
}

function collectTreeLevels(root) {
    if (!root)
        return [];
    const levels = [];
    const queue = [{ node: root, depth: 0 }];
    while (queue.length) {
        const { node, depth } = queue.shift();
        if (!node)
            continue;
        if (!levels[depth])
            levels[depth] = [];
        levels[depth].push({ value: node.val, isNull: false });
        if (node.left)
            queue.push({ node: node.left, depth: depth + 1 });
        if (node.right)
            queue.push({ node: node.right, depth: depth + 1 });
    }
    return levels;
}

function renderTree(values) {
    const treeSummary = document.getElementById('treeSummary');
    const treeLevels = document.getElementById('treeLevels');
    const root = buildTree(values);
    if (!root) {
        treeSummary.textContent = '生成了一棵空树。';
        treeLevels.innerHTML = '';
        return;
    }
    const serialized = levelOrder(root);
    treeSummary.textContent = `标准层序：${formatSequence(serialized.map((v) => (v == null ? 'null' : v)))}`;
    const levels = collectTreeLevels(root);
    treeLevels.innerHTML = '';
    levels.forEach((level, depth) => {
        const levelRow = document.createElement('div');
        levelRow.className = 'tree-level';
        const title = document.createElement('span');
        title.textContent = `第 ${depth} 层`;
        title.style.minWidth = '80px';
        title.style.textAlign = 'right';
        levelRow.appendChild(title);
        level.forEach((node) => {
            const nodeEl = document.createElement('span');
            nodeEl.className = 'tree-node';
            if (node.isNull)
                nodeEl.classList.add('tree-null');
            nodeEl.textContent = node.value;
            levelRow.appendChild(nodeEl);
        });
        treeLevels.appendChild(levelRow);
    });
}

function defaultGraphEdges(nodes) {
    const edges = [];
    for (let i = 0; i + 1 < nodes; ++i)
        edges.push({ u: i, v: i + 1, weight: 1 });
    if (nodes >= 4)
        edges.push({ u: 0, v: nodes - 1, weight: 1 });
    if (nodes >= 5)
        edges.push({ u: 1, v: nodes - 2, weight: 1 });
    return edges;
}

function parseEdges(text, nodes) {
    if (!text || !text.trim())
        return [];
    const cleaned = text.replace(/[-:,>\\/]/g, ' ');
    const tokens = cleaned.trim().split(/\s+/);
    const numbers = tokens
        .map((token) => Number(token))
        .filter((num) => Number.isFinite(num))
        .map((num) => Math.trunc(num));
    const edges = [];
    for (let i = 0; i + 1 < numbers.length; i += 2) {
        const u = numbers[i];
        const v = numbers[i + 1];
        if (u < 0 || v < 0)
            continue;
        if (u >= nodes || v >= nodes)
            continue;
        edges.push({ u, v, weight: 1 });
    }
    return edges;
}

function buildAdjacency(nodes, edges) {
    const adj = Array.from({ length: nodes }, () => []);
    edges.forEach(({ u, v, weight = 1 }) => {
        adj[u].push({ to: v, weight });
        adj[v].push({ to: u, weight });
    });
    return adj;
}

function bfs(adj, start) {
    const order = [];
    const visited = new Array(adj.length).fill(false);
    const queue = [start];
    visited[start] = true;
    while (queue.length) {
        const node = queue.shift();
        order.push(node);
        adj[node].forEach(({ to }) => {
            if (visited[to])
                continue;
            visited[to] = true;
            queue.push(to);
        });
    }
    return order;
}

function dfs(adj, start) {
    const order = [];
    const visited = new Array(adj.length).fill(false);
    const stack = [start];
    while (stack.length) {
        const node = stack.pop();
        if (visited[node])
            continue;
        visited[node] = true;
        order.push(node);
        const neighbors = [...adj[node]].reverse();
        neighbors.forEach(({ to }) => {
            if (!visited[to])
                stack.push(to);
        });
    }
    return order;
}

function shortestUnweighted(adj, start) {
    const dist = new Array(adj.length).fill(-1);
    const queue = [start];
    dist[start] = 0;
    while (queue.length) {
        const node = queue.shift();
        adj[node].forEach(({ to }) => {
            if (dist[to] !== -1)
                continue;
            dist[to] = dist[node] + 1;
            queue.push(to);
        });
    }
    return dist;
}

function adjacencyToString(adj) {
    return adj
        .map((neighbors, idx) => {
            if (!neighbors.length)
                return `${idx}: (无)`;
            const list = neighbors
                .map(({ to, weight }) => (weight === 1 ? `${to}` : `${to}(w=${weight})`))
                .join(', ');
            return `${idx}: ${list}`;
        })
        .join('\n');
}

function drawGraphCanvas(canvas, adj) {
    const ctx = canvas.getContext('2d');
    const ratio = window.devicePixelRatio || 1;
    const width = canvas.clientWidth * ratio;
    const height = canvas.clientHeight * ratio;
    if (canvas.width !== width || canvas.height !== height) {
        canvas.width = width;
        canvas.height = height;
    }
    ctx.save();
    ctx.scale(ratio, ratio);
    const w = canvas.clientWidth;
    const h = canvas.clientHeight;
    ctx.clearRect(0, 0, w, h);
    const centerX = w / 2;
    const centerY = h / 2;
    const radius = Math.min(w, h) / 2 - 40;
    const nodes = adj.length;
    const positions = adj.map((_, idx) => {
        if (nodes === 1)
            return { x: centerX, y: centerY };
        const angle = (Math.PI * 2 * idx) / nodes - Math.PI / 2;
        return { x: centerX + radius * Math.cos(angle), y: centerY + radius * Math.sin(angle) };
    });
    ctx.strokeStyle = 'rgba(148, 163, 184, 0.6)';
    ctx.lineWidth = 1.5;
    const rendered = new Set();
    adj.forEach((neighbors, u) => {
        neighbors.forEach(({ to: v }) => {
            const key = u <= v ? `${u}-${v}` : `${v}-${u}`;
            if (rendered.has(key))
                return;
            rendered.add(key);
            const from = positions[u];
            const to = positions[v];
            ctx.beginPath();
            ctx.moveTo(from.x, from.y);
            ctx.lineTo(to.x, to.y);
            ctx.stroke();
        });
    });
    positions.forEach((pos, idx) => {
        ctx.beginPath();
        ctx.fillStyle = '#6366f1';
        ctx.strokeStyle = '#a5b4fc';
        ctx.lineWidth = 2;
        ctx.arc(pos.x, pos.y, 16, 0, Math.PI * 2);
        ctx.fill();
        ctx.stroke();
        ctx.fillStyle = '#0f172a';
        ctx.font = 'bold 14px Inter, sans-serif';
        ctx.textAlign = 'center';
        ctx.textBaseline = 'middle';
        ctx.fillText(String(idx), pos.x, pos.y);
    });
    ctx.restore();
}

function renderGraph(nodes, edges, start) {
    const adj = buildAdjacency(nodes, edges);
    const startClamped = Math.min(Math.max(0, start), nodes - 1);
    const bfsOrder = bfs(adj, startClamped);
    const dfsOrder = dfs(adj, startClamped);
    const dist = shortestUnweighted(adj, startClamped);
    document.getElementById('graphBfs').textContent = `BFS：${formatSequence(bfsOrder)}`;
    document.getElementById('graphDfs').textContent = `DFS：${formatSequence(dfsOrder)}`;
    document.getElementById('graphDist').textContent = dist
        .map((d, idx) => `${idx}: ${d}`)
        .join('\n');
    document.getElementById('graphAdj').textContent = adjacencyToString(adj);
    const canvas = document.getElementById('graphCanvas');
    drawGraphCanvas(canvas, adj);
}

class DisjointSet {
    constructor(size) {
        this.parent = Array.from({ length: size }, (_, idx) => idx);
        this.rank = new Array(size).fill(0);
        this.components = size;
    }
    makeSet() {
        const id = this.parent.length;
        this.parent.push(id);
        this.rank.push(0);
        this.components += 1;
        return id;
    }
    find(x) {
        if (this.parent[x] !== x)
            this.parent[x] = this.find(this.parent[x]);
        return this.parent[x];
    }
    unite(a, b) {
        let rootA = this.find(a);
        let rootB = this.find(b);
        if (rootA === rootB)
            return false;
        if (this.rank[rootA] < this.rank[rootB])
            [rootA, rootB] = [rootB, rootA];
        this.parent[rootB] = rootA;
        if (this.rank[rootA] === this.rank[rootB])
            this.rank[rootA] += 1;
        this.components -= 1;
        return true;
    }
    size() {
        return this.parent.length;
    }
}

function parsePairs(text) {
    if (!text || !text.trim())
        return [];
    const cleaned = text.replace(/[-:,>/]/g, ' ');
    const tokens = cleaned.trim().split(/\s+/);
    const numbers = tokens
        .map((token) => Number(token))
        .filter((num) => Number.isFinite(num))
        .map((num) => Math.trunc(num));
    const pairs = [];
    for (let i = 0; i + 1 < numbers.length; i += 2)
        pairs.push([numbers[i], numbers[i + 1]]);
    return pairs;
}

function renderSets(dsu) {
    const container = document.getElementById('dsuSets');
    const summary = document.getElementById('dsuSummary');
    const groups = new Map();
    for (let i = 0; i < dsu.size(); ++i) {
        const root = dsu.find(i);
        if (!groups.has(root))
            groups.set(root, []);
        groups.get(root).push(i);
    }
    summary.textContent = `当前组件：${groups.size} / 节点数：${dsu.size()} (通过 find 即可查看代表元)`;
    container.innerHTML = '';
    [...groups.entries()].forEach(([root, members]) => {
        const groupEl = document.createElement('div');
        groupEl.className = 'set-group';
        const title = document.createElement('div');
        title.className = 'set-title';
        title.textContent = `代表元 ${root}`;
        groupEl.appendChild(title);
        const body = document.createElement('div');
        body.textContent = members.join(', ');
        groupEl.appendChild(body);
        container.appendChild(groupEl);
    });
}

function handleListForm(event) {
    event.preventDefault();
    const base = parseNumberList(document.getElementById('listValues').value);
    const values = base.length ? base : [...DEFAULT_LIST];
    const front = parseSingleInt(document.getElementById('listFront').value);
    const back = parseSingleInt(document.getElementById('listBack').value);
    const current = [...values];
    if (front != null)
        current.unshift(front);
    if (back != null)
        current.push(back);
    renderList(current);
}

function handleTreeForm(event) {
    event.preventDefault();
    let values = parseOptionalList(document.getElementById('treeValues').value);
    if (!values.length)
        values = [...DEFAULT_TREE];
    renderTree(values);
}

function handleGraphForm(event) {
    event.preventDefault();
    let nodes = parseInt(document.getElementById('graphNodes').value, 10);
    if (!Number.isFinite(nodes) || nodes <= 0)
        nodes = 5;
    let edges = parseEdges(document.getElementById('graphEdges').value, nodes);
    if (!edges.length)
        edges = defaultGraphEdges(nodes);
    let start = parseInt(document.getElementById('graphStart').value, 10);
    if (!Number.isFinite(start))
        start = 0;
    start = Math.min(Math.max(0, start), nodes - 1);
    renderGraph(nodes, edges, start);
}

function handleDsuForm(event) {
    event.preventDefault();
    let size = parseInt(document.getElementById('dsuSize').value, 10);
    if (!Number.isFinite(size) || size <= 0)
        size = 6;
    const dsu = new DisjointSet(size);
    let extra = parseInt(document.getElementById('dsuExtra').value, 10);
    if (!Number.isFinite(extra) || extra < 0)
        extra = 0;
    for (let i = 0; i < extra; ++i)
        dsu.makeSet();
    const pairs = parsePairs(document.getElementById('dsuPairs').value);
    pairs.forEach(([a, b]) => {
        if (a < 0 || b < 0)
            return;
        if (a >= dsu.size() || b >= dsu.size())
            return;
        dsu.unite(a, b);
    });
    renderSets(dsu);
}

document.addEventListener('DOMContentLoaded', () => {
    document.getElementById('listForm').addEventListener('submit', handleListForm);
    document.getElementById('treeForm').addEventListener('submit', handleTreeForm);
    document.getElementById('graphForm').addEventListener('submit', handleGraphForm);
    document.getElementById('dsuForm').addEventListener('submit', handleDsuForm);
    document.getElementById('listValues').value = DEFAULT_LIST.join(' ');
    document.getElementById('treeValues').value = DEFAULT_TREE
        .map((v) => (v == null ? 'null' : v))
        .join(' ');
    document.getElementById('graphEdges').value = '0-1 1-2 2-3 0-4';
    document.getElementById('dsuPairs').value = '0 3, 1 2';
    renderList([...DEFAULT_LIST]);
    renderTree([...DEFAULT_TREE]);
    renderGraph(5, defaultGraphEdges(5), 0);
    const initialDsu = new DisjointSet(6);
    renderSets(initialDsu);
});
