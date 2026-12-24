#ifndef MAP_H
#define MAP_H

#include <iostream>
#include <string>
using namespace std;

const int MAX_AREA = 20;

// ===== Graph (adjacency list) =====
typedef struct elmNeighbor *adrNeighbor;
struct elmNeighbor {
    int id;             // indeks area tujuan
    adrNeighbor next;
};

struct Area {
    string name;
    adrNeighbor first;  // daftar jalur keluar dari area ini
};

struct Graph {
    Area V[MAX_AREA];
    int n;              // jumlah area
};

// ===== Queue, dipakai BFS =====
typedef struct elmQueue *adrQueue;
struct elmQueue {
    int id;
    adrQueue next;
};
struct Queue {
    adrQueue head;
    adrQueue tail;
};

// ===== Stack, dipakai riwayat posisi dan penyusunan rute =====
typedef struct elmStack *adrStack;
struct elmStack {
    int id;
    adrStack next;
};
struct Stack {
    adrStack top;
};

void createGraph(Graph &G);
int addArea(Graph &G, string name);
int findArea(const Graph &G, string name);
bool isConnected(const Graph &G, int from, int to);
bool addPath(Graph &G, int from, int to);
bool removePath(Graph &G, int from, int to);
void showMap(const Graph &G);
void showNeighbors(const Graph &G, int id);

void createQueue(Queue &Q);
bool isEmptyQueue(Queue Q);
void enqueue(Queue &Q, int id);
int dequeue(Queue &Q);

void createStack(Stack &S);
bool isEmptyStack(Stack S);
void push(Stack &S, int id);
int pop(Stack &S);

// fitur utama mekanik
bool findRoute(const Graph &G, int start, int target);
bool movePlayer(const Graph &G, int &pos, Stack &history, int target);
bool goBack(const Graph &G, int &pos, Stack &history);
void showHistory(const Graph &G, Stack history, int pos);

#endif
