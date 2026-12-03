#include <benchmark/benchmark.h>
#include "AVLTree.hpp"
#include "DoublyList.hpp"
#include "ForwardList.hpp"
#include "MyArray.hpp"
#include "MyQueue.hpp"
#include "MyStack.hpp"
#include "MyHashTable.hpp"
#include "Huffman.hpp"
#include <string>

static void BM_AVL_Insert(benchmark::State& state) {
    AVLTree t; int i = 0;
    for (auto _ : state) { (void)_; t.insert(i++); }
}
BENCHMARK(BM_AVL_Insert);

static void BM_AVL_Find(benchmark::State& state) {
    AVLTree t;
    for (int i = 0; i < 1000; ++i) t.insert(i);
    int i = 0;
    for (auto _ : state) { (void)_; benchmark::DoNotOptimize(t.find(i++ % 1000)); }
}
BENCHMARK(BM_AVL_Find);

static void BM_AVL_InsertRemove(benchmark::State& state) {
    AVLTree t; int i = 0;
    for (auto _ : state) { (void)_; t.insert(i); t.remove(i); ++i; }
}
BENCHMARK(BM_AVL_InsertRemove);

static void BM_Doubly_PushBack(benchmark::State& state) {
    DoublyList l;
    for (auto _ : state) { (void)_; l.push_back("test"); }
}
BENCHMARK(BM_Doubly_PushBack);

static void BM_Doubly_PushFront(benchmark::State& state) {
    DoublyList l;
    for (auto _ : state) { (void)_; l.push_front("test"); }
}
BENCHMARK(BM_Doubly_PushFront);

static void BM_Forward_PushFront(benchmark::State& state) {
    ForwardList l;
    for (auto _ : state) { (void)_; l.push_front("test"); }
}
BENCHMARK(BM_Forward_PushFront);

static void BM_Forward_PushBack(benchmark::State& state) {
    ForwardList l;
    for (auto _ : state) { (void)_; l.push_back("test"); }
}
BENCHMARK(BM_Forward_PushBack);

static void BM_Array_PushBack(benchmark::State& state) {
    MyArray a;
    for (auto _ : state) { (void)_; a.push_back("test"); }
}
BENCHMARK(BM_Array_PushBack);

static void BM_Queue_PushPop(benchmark::State& state) {
    MyQueue q;
    for (auto _ : state) { (void)_; q.push("x"); q.pop(); }
}
BENCHMARK(BM_Queue_PushPop);

static void BM_Stack_PushPop(benchmark::State& state) {
    MyStack s;
    for (auto _ : state) { (void)_; s.push("x"); s.pop(); }
}
BENCHMARK(BM_Stack_PushPop);

static void BM_Hash_Insert(benchmark::State& state) {
    MyHashTable h(1000, LINEAR_PROBING);
    int i = 0;
    for (auto _ : state) { (void)_; h.insert("key" + std::to_string(i++), "v"); }
}
BENCHMARK(BM_Hash_Insert);

static void BM_Hash_Get(benchmark::State& state) {
    MyHashTable h(1000, LINEAR_PROBING);
    for (int i = 0; i < 500; ++i) h.insert("key" + std::to_string(i), "v");
    int i = 0;
    for (auto _ : state) { (void)_; benchmark::DoNotOptimize(h.get("key" + std::to_string(i++ % 500))); }
}
BENCHMARK(BM_Hash_Get);

static void BM_Huffman_RoundTrip(benchmark::State& state) {
    std::string text = "the quick brown fox jumps over the lazy dog";
    for (auto _ : state) {
        (void)_;
        Huffman h;
        h.buildTree(text);
        benchmark::DoNotOptimize(h.decode(h.encode(text)));
    }
}
BENCHMARK(BM_Huffman_RoundTrip);

BENCHMARK_MAIN();
