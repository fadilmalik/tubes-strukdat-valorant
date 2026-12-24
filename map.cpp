#include "map.h"

void createGraph(Graph &G) {
    G.n = 0;
}

int addArea(Graph &G, string name) {
    if (G.n >= MAX_AREA || name.empty() || findArea(G, name) != -1) return -1;
    G.V[G.n].name = name;
    G.V[G.n].first = NULL;
    G.n++;
    return G.n - 1;
}

static string lower(string s) {
    for (size_t i = 0; i < s.length(); i++) s[i] = tolower((unsigned char)s[i]);
    return s;
}

// linear search berdasarkan nama (tidak peka huruf besar/kecil)
int findArea(const Graph &G, string name) {
    for (int i = 0; i < G.n; i++) {
        if (lower(G.V[i].name) == lower(name)) return i;
    }
    return -1;
}

bool isConnected(const Graph &G, int from, int to) {
    adrNeighbor p = G.V[from].first;
    while (p != NULL && p->id != to) p = p->next;
    return p != NULL;
}

// insert last pada daftar tetangga
bool addPath(Graph &G, int from, int to) {
    if (from == to || isConnected(G, from, to)) return false;
    adrNeighbor p = new elmNeighbor;
    p->id = to;
    p->next = NULL;
    if (G.V[from].first == NULL) {
        G.V[from].first = p;
    } else {
        adrNeighbor q = G.V[from].first;
        while (q->next != NULL) q = q->next;
        q->next = p;
    }
    return true;
}

bool removePath(Graph &G, int from, int to) {
    adrNeighbor p = G.V[from].first;
    adrNeighbor prev = NULL;
    while (p != NULL && p->id != to) {
        prev = p;
        p = p->next;
    }
    if (p == NULL) return false;
    if (prev == NULL) G.V[from].first = p->next;
    else prev->next = p->next;
    delete p;
    return true;
}

void showNeighbors(const Graph &G, int id) {
    cout << G.V[id].name << " -> ";
    adrNeighbor p = G.V[id].first;
    if (p == NULL) cout << "(tidak ada jalur)";
    while (p != NULL) {
        cout << G.V[p->id].name;
        if (p->next != NULL) cout << ", ";
        p = p->next;
    }
    cout << endl;
}

void showMap(const Graph &G) {
    for (int i = 0; i < G.n; i++) {
        cout << i + 1 << ". ";
        showNeighbors(G, i);
    }
}

void createQueue(Queue &Q) {
    Q.head = NULL;
    Q.tail = NULL;
}

bool isEmptyQueue(Queue Q) {
    return Q.head == NULL;
}

void enqueue(Queue &Q, int id) {
    adrQueue p = new elmQueue;
    p->id = id;
    p->next = NULL;
    if (isEmptyQueue(Q)) {
        Q.head = p;
    } else {
        Q.tail->next = p;
    }
    Q.tail = p;
}

// prekondisi: Q tidak kosong
int dequeue(Queue &Q) {
    adrQueue p = Q.head;
    int id = p->id;
    Q.head = p->next;
    if (Q.head == NULL) Q.tail = NULL;
    delete p;
    return id;
}

void createStack(Stack &S) {
    S.top = NULL;
}

bool isEmptyStack(Stack S) {
    return S.top == NULL;
}

void push(Stack &S, int id) {
    adrStack p = new elmStack;
    p->id = id;
    p->next = S.top;
    S.top = p;
}

// prekondisi: S tidak kosong
int pop(Stack &S) {
    adrStack p = S.top;
    int id = p->id;
    S.top = p->next;
    delete p;
    return id;
}

// BFS: rute dengan jumlah langkah paling sedikit
bool findRoute(const Graph &G, int start, int target) {
    bool visited[MAX_AREA] = {false};
    int pred[MAX_AREA];
    for (int i = 0; i < G.n; i++) pred[i] = -1;

    Queue Q;
    createQueue(Q);
    enqueue(Q, start);
    visited[start] = true;

    while (!isEmptyQueue(Q)) {
        int u = dequeue(Q);
        adrNeighbor p = G.V[u].first;
        while (p != NULL) {
            if (!visited[p->id]) {
                visited[p->id] = true;
                pred[p->id] = u;        // datang dari u
                enqueue(Q, p->id);
            }
            p = p->next;
        }
    }

    if (!visited[target]) {
        cout << "Tidak ada rute ke " << G.V[target].name << "." << endl;
        return false;
    }

    // telusuri balik dari tujuan, stack membalik urutannya
    Stack route;
    createStack(route);
    for (int v = target; v != -1; v = pred[v]) push(route, v);

    int steps = -1;
    cout << "Rute tercepat: ";
    while (!isEmptyStack(route)) {
        cout << G.V[pop(route)].name;
        if (!isEmptyStack(route)) cout << " -> ";
        steps++;
    }
    cout << " (" << steps << " langkah)" << endl;
    return true;
}

bool movePlayer(const Graph &G, int &pos, Stack &history, int target) {
    if (!isConnected(G, pos, target)) return false;
    push(history, pos);
    pos = target;
    return true;
}

// mundur ke area sebelumnya, ditolak jika jalurnya satu arah atau ditutup
bool goBack(const Graph &G, int &pos, Stack &history) {
    if (isEmptyStack(history)) {
        cout << "Belum ada riwayat posisi." << endl;
        return false;
    }
    int prev = history.top->id;
    if (!isConnected(G, pos, prev)) {
        cout << "Tidak bisa mundur ke " << G.V[prev].name
             << ", jalurnya satu arah atau sedang ditutup." << endl;
        return false;
    }
    pos = pop(history);
    cout << "Mundur ke " << G.V[pos].name << "." << endl;
    return true;
}

// traversal stack dari posisi terbaru ke terlama
void showHistory(const Graph &G, Stack history, int pos) {
    cout << "Posisi sekarang: " << G.V[pos].name << endl;
    cout << "Riwayat (terbaru dulu): ";
    adrStack p = history.top;
    if (p == NULL) cout << "(kosong)";
    while (p != NULL) {
        cout << G.V[p->id].name;
        if (p->next != NULL) cout << ", ";
        p = p->next;
    }
    cout << endl;
}
