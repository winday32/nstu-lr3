#include <benchmark/benchmark.h>
#include "Array.h"
#include "ForwardList.h"
#include "DoubleList.h"
#include "Stack.h"
#include "Queue.h"
#include "FullBinaryTree.h"
#include <random>
#include <string>
#include <vector>

// ==================== ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ ====================

std::string generateRandomString(size_t length = 10) {
    static const char alphanum[] =
        "0123456789"
        "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
        "abcdefghijklmnopqrstuvwxyz";
    static std::mt19937 rng(std::random_device{}());
    static std::uniform_int_distribution<> dist(0, sizeof(alphanum) - 2);
    
    std::string result;
    result.reserve(length);
    for (size_t i = 0; i < length; ++i) {
        result += alphanum[dist(rng)];
    }
    return result;
}

int generateRandomInt(int min, int max) {
    static std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<int> dist(min, max);
    return dist(rng);
}

// ==================== BENCHMARK ДЛЯ Array ====================

static void BM_Array_MPUSH(benchmark::State& state) {
    for (auto _ : state) {
        state.PauseTiming();
        Array arr;
        state.ResumeTiming();
        
        for (int i = 0; i < state.range(0); ++i) {
            arr.MPUSH(generateRandomString());
        }
    }
    state.SetComplexityN(state.range(0));
}
BENCHMARK(BM_Array_MPUSH)->Range(8, 8<<10)->Complexity();

static void BM_Array_MGET(benchmark::State& state) {
    Array arr;
    for (int i = 0; i < state.range(0); ++i) {
        arr.MPUSH(generateRandomString());
    }
    
    std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<size_t> dist(0, arr.getLength() - 1);
    
    for (auto _ : state) {
        size_t index = dist(rng);
        benchmark::DoNotOptimize(arr.MGET(index));
    }
}
BENCHMARK(BM_Array_MGET)->Range(8, 8<<10);

static void BM_Array_MINSERT_Random(benchmark::State& state) {
    for (auto _ : state) {
        state.PauseTiming();
        Array arr;
        for (int i = 0; i < state.range(0) / 2; ++i) {
            arr.MPUSH(generateRandomString());
        }
        state.ResumeTiming();
        
        std::mt19937 rng(std::random_device{}());
        std::uniform_int_distribution<size_t> dist(0, arr.getLength());
        
        for (int i = 0; i < 100; ++i) {
            size_t index = dist(rng);
            arr.MINSERT(generateRandomString(), index);
        }
    }
}
BENCHMARK(BM_Array_MINSERT_Random)->Range(8, 8<<10);

static void BM_Array_MDEL_Random(benchmark::State& state) {
    for (auto _ : state) {
        state.PauseTiming();
        Array arr;
        for (int i = 0; i < state.range(0); ++i) {
            arr.MPUSH(generateRandomString());
        }
        state.ResumeTiming();
        
        std::mt19937 rng(std::random_device{}());
        std::uniform_int_distribution<size_t> dist(0, arr.getLength() - 1);
        
        for (int i = 0; i < 100; ++i) {
            size_t index = dist(rng);
            arr.MDEL(index);
        }
    }
}
BENCHMARK(BM_Array_MDEL_Random)->Range(8, 8<<10);

static void BM_Array_Find(benchmark::State& state) {
    Array arr;
    for (int i = 0; i < state.range(0); ++i) {
        arr.MPUSH("element_" + std::to_string(i));
    }
    
    std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<int> dist(0, state.range(0) - 1);
    
    for (auto _ : state) {
        int index = dist(rng);
        std::string value = "element_" + std::to_string(index);
        benchmark::DoNotOptimize(arr.find(value));
    }
}
BENCHMARK(BM_Array_Find)->Range(8, 8<<10);

static void BM_Array_Serialization(benchmark::State& state) {
    Array arr;
    for (int i = 0; i < state.range(0); ++i) {
        arr.MPUSH(generateRandomString());
    }
    
    for (auto _ : state) {
        arr.serialize("benchmark_array.bin");
        benchmark::ClobberMemory();
    }
    
    std::remove("benchmark_array.bin");
}
BENCHMARK(BM_Array_Serialization)->Range(8, 8<<10);

static void BM_Array_Deserialization(benchmark::State& state) {
    Array arr;
    for (int i = 0; i < state.range(0); ++i) {
        arr.MPUSH(generateRandomString());
    }
    arr.serialize("benchmark_array.bin");
    
    for (auto _ : state) {
        Array loaded = Array::deserialize("benchmark_array.bin");
        benchmark::DoNotOptimize(loaded);
    }
    
    std::remove("benchmark_array.bin");
}
BENCHMARK(BM_Array_Deserialization)->Range(8, 8<<10);

// ==================== BENCHMARK ДЛЯ ForwardList ====================

static void BM_ForwardList_FPUSH(benchmark::State& state) {
    for (auto _ : state) {
        state.PauseTiming();
        ForwardList list;
        state.ResumeTiming();
        
        for (int i = 0; i < state.range(0); ++i) {
            list.FPUSH(generateRandomString());
        }
    }
    state.SetComplexityN(state.range(0));
}
BENCHMARK(BM_ForwardList_FPUSH)->Range(8, 8<<10)->Complexity();

static void BM_ForwardList_FGET(benchmark::State& state) {
    ForwardList list;
    for (int i = 0; i < state.range(0); ++i) {
        list.FPUSH(generateRandomString());
    }
    
    std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<size_t> dist(0, list.getSize() - 1);
    
    for (auto _ : state) {
        size_t index = dist(rng);
        benchmark::DoNotOptimize(list.FGET(index));
    }
}
BENCHMARK(BM_ForwardList_FGET)->Range(8, 8<<10);

static void BM_ForwardList_Find(benchmark::State& state) {
    ForwardList list;
    for (int i = 0; i < state.range(0); ++i) {
        list.FPUSH("item_" + std::to_string(i));
    }
    
    std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<int> dist(0, state.range(0) - 1);
    
    for (auto _ : state) {
        int index = dist(rng);
        std::string value = "item_" + std::to_string(index);
        benchmark::DoNotOptimize(list.findIndexByValue(value));
    }
}
BENCHMARK(BM_ForwardList_Find)->Range(8, 8<<10);

static void BM_ForwardList_InsertAtRandom(benchmark::State& state) {
    for (auto _ : state) {
        state.PauseTiming();
        ForwardList list;
        for (int i = 0; i < state.range(0) / 2; ++i) {
            list.FPUSH(generateRandomString());
        }
        state.ResumeTiming();
        
        std::mt19937 rng(std::random_device{}());
        std::uniform_int_distribution<int> dist(0, list.getSize() - 1);
        
        for (int i = 0; i < 100; ++i) {
            int position = dist(rng);
            list.insertAfter(generateRandomString(), position);
        }
    }
}
BENCHMARK(BM_ForwardList_InsertAtRandom)->Range(8, 8<<10);

static void BM_ForwardList_RemoveAtRandom(benchmark::State& state) {
    for (auto _ : state) {
        state.PauseTiming();
        ForwardList list;
        for (int i = 0; i < state.range(0); ++i) {
            list.FPUSH(generateRandomString());
        }
        state.ResumeTiming();
        
        std::mt19937 rng(std::random_device{}());
        std::uniform_int_distribution<int> dist(0, list.getSize() - 1);
        
        for (int i = 0; i < 100 && list.getSize() > 1; ++i) {
            int position = dist(rng) % list.getSize();
            list.removeAt(position);
        }
    }
}
BENCHMARK(BM_ForwardList_RemoveAtRandom)->Range(8, 8<<10);

// ==================== BENCHMARK ДЛЯ DoubleLinkedList ====================

static void BM_DoubleList_LPUSH(benchmark::State& state) {
    for (auto _ : state) {
        state.PauseTiming();
        DoubleLinkedList list;
        state.ResumeTiming();
        
        for (int i = 0; i < state.range(0); ++i) {
            list.LPUSH(generateRandomString());
        }
    }
    state.SetComplexityN(state.range(0));
}
BENCHMARK(BM_DoubleList_LPUSH)->Range(8, 8<<10)->Complexity();

static void BM_DoubleList_LGET_Front(benchmark::State& state) {
    DoubleLinkedList list;
    for (int i = 0; i < state.range(0); ++i) {
        list.LPUSH(generateRandomString());
    }
    
    for (auto _ : state) {
        benchmark::DoNotOptimize(list.front());
    }
}
BENCHMARK(BM_DoubleList_LGET_Front)->Range(8, 8<<10);

static void BM_DoubleList_LGET_Back(benchmark::State& state) {
    DoubleLinkedList list;
    for (int i = 0; i < state.range(0); ++i) {
        list.LPUSH(generateRandomString());
    }
    
    for (auto _ : state) {
        benchmark::DoNotOptimize(list.back());
    }
}
BENCHMARK(BM_DoubleList_LGET_Back)->Range(8, 8<<10);

static void BM_DoubleList_LGET_Random(benchmark::State& state) {
    DoubleLinkedList list;
    for (int i = 0; i < state.range(0); ++i) {
        list.LPUSH(generateRandomString());
    }
    
    std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<int> dist(0, list.getLength() - 1);
    
    for (auto _ : state) {
        int index = dist(rng);
        benchmark::DoNotOptimize(list.LGET(index));
    }
}
BENCHMARK(BM_DoubleList_LGET_Random)->Range(8, 8<<10);

static void BM_DoubleList_Find(benchmark::State& state) {
    DoubleLinkedList list;
    for (int i = 0; i < state.range(0); ++i) {
        list.LPUSH("node_" + std::to_string(i));
    }
    
    std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<int> dist(0, state.range(0) - 1);
    
    for (auto _ : state) {
        int index = dist(rng);
        std::string value = "node_" + std::to_string(index);
        benchmark::DoNotOptimize(list.findIndexByValue(value));
    }
}
BENCHMARK(BM_DoubleList_Find)->Range(8, 8<<10);

// ==================== BENCHMARK ДЛЯ Stack ====================

static void BM_Stack_SPUSH(benchmark::State& state) {
    for (auto _ : state) {
        state.PauseTiming();
        Stack stack;
        state.ResumeTiming();
        
        for (int i = 0; i < state.range(0); ++i) {
            stack.SPUSH(generateRandomString());
        }
    }
    state.SetComplexityN(state.range(0));
}
BENCHMARK(BM_Stack_SPUSH)->Range(8, 8<<10)->Complexity();

static void BM_Stack_SPOP(benchmark::State& state) {
    for (auto _ : state) {
        state.PauseTiming();
        Stack stack;
        for (int i = 0; i < state.range(0); ++i) {
            stack.SPUSH(generateRandomString());
        }
        state.ResumeTiming();
        
        while (!stack.isEmpty()) {
            benchmark::DoNotOptimize(stack.SPOP());
        }
    }
}
BENCHMARK(BM_Stack_SPOP)->Range(8, 8<<10);

static void BM_Stack_Peek(benchmark::State& state) {
    Stack stack;
    for (int i = 0; i < state.range(0); ++i) {
        stack.SPUSH(generateRandomString());
    }
    
    for (auto _ : state) {
        benchmark::DoNotOptimize(stack.peek());
    }
}
BENCHMARK(BM_Stack_Peek)->Range(8, 8<<10);

// ==================== BENCHMARK ДЛЯ Queue ====================

static void BM_Queue_QPUSH(benchmark::State& state) {
    for (auto _ : state) {
        state.PauseTiming();
        Queue queue;
        state.ResumeTiming();
        
        for (int i = 0; i < state.range(0); ++i) {
            queue.QPUSH(generateRandomString());
        }
    }
    state.SetComplexityN(state.range(0));
}
BENCHMARK(BM_Queue_QPUSH)->Range(8, 8<<10)->Complexity();

static void BM_Queue_QPOP(benchmark::State& state) {
    for (auto _ : state) {
        state.PauseTiming();
        Queue queue;
        for (int i = 0; i < state.range(0); ++i) {
            queue.QPUSH(generateRandomString());
        }
        state.ResumeTiming();
        
        while (!queue.isEmpty()) {
            benchmark::DoNotOptimize(queue.QPOP());
        }
    }
}
BENCHMARK(BM_Queue_QPOP)->Range(8, 8<<10);

static void BM_Queue_Front(benchmark::State& state) {
    Queue queue;
    for (int i = 0; i < state.range(0); ++i) {
        queue.QPUSH(generateRandomString());
    }
    
    for (auto _ : state) {
        benchmark::DoNotOptimize(queue.front());
    }
}
BENCHMARK(BM_Queue_Front)->Range(8, 8<<10);

// ==================== BENCHMARK ДЛЯ FullBinaryTree ====================

static void BM_Tree_TINSERT_Random(benchmark::State& state) {
    for (auto _ : state) {
        state.PauseTiming();
        FullBinaryTree tree;
        state.ResumeTiming();
        
        for (int i = 0; i < state.range(0); ++i) {
            tree.TINSERT(generateRandomInt(1, 10000));
        }
    }
    state.SetComplexityN(state.range(0));
}
BENCHMARK(BM_Tree_TINSERT_Random)->Range(8, 8<<10)->Complexity();

static void BM_Tree_TINSERT_Ascending(benchmark::State& state) {
    for (auto _ : state) {
        state.PauseTiming();
        FullBinaryTree tree;
        state.ResumeTiming();
        
        for (int i = 0; i < state.range(0); ++i) {
            tree.TINSERT(i);  // Вставка по возрастанию (худший случай для BST)
        }
    }
}
BENCHMARK(BM_Tree_TINSERT_Ascending)->Range(8, 8<<10);

static void BM_Tree_Contains_Random(benchmark::State& state) {
    FullBinaryTree tree;
    std::vector<int> values;
    for (int i = 0; i < state.range(0); ++i) {
        int val = generateRandomInt(1, 10000);
        try {
            tree.TINSERT(val);
            values.push_back(val);
        } catch (...) {
            // Игнорируем дубликаты
        }
    }
    
    std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<size_t> dist(0, values.size() - 1);
    
    for (auto _ : state) {
        size_t index = dist(rng);
        benchmark::DoNotOptimize(tree.contains(values[index]));
    }
}
BENCHMARK(BM_Tree_Contains_Random)->Range(8, 8<<10);

static void BM_Tree_TGET_Random(benchmark::State& state) {
    FullBinaryTree tree;
    std::vector<int> values;
    for (int i = 0; i < state.range(0); ++i) {
        int val = generateRandomInt(1, 10000);
        try {
            tree.TINSERT(val);
            values.push_back(val);
        } catch (...) {
            // Игнорируем дубликаты
        }
    }
    
    std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<size_t> dist(0, values.size() - 1);
    
    for (auto _ : state) {
        size_t index = dist(rng);
        benchmark::DoNotOptimize(tree.TGET(values[index]));
    }
}
BENCHMARK(BM_Tree_TGET_Random)->Range(8, 8<<10);

static void BM_Tree_Remove_Random(benchmark::State& state) {
    for (auto _ : state) {
        state.PauseTiming();
        FullBinaryTree tree;
        std::vector<int> values;
        for (int i = 0; i < state.range(0); ++i) {
            int val = generateRandomInt(1, 10000);
            try {
                tree.TINSERT(val);
                values.push_back(val);
            } catch (...) {
                // Игнорируем дубликаты
            }
        }
        
        std::shuffle(values.begin(), values.end(), std::mt19937(std::random_device{}()));
        state.ResumeTiming();
        
        for (int i = 0; i < std::min(100, (int)values.size()); ++i) {
            tree.remove(values[i]);
        }
    }
}
BENCHMARK(BM_Tree_Remove_Random)->Range(8, 8<<10);

static void BM_Tree_InorderTraversal(benchmark::State& state) {
    FullBinaryTree tree;
    for (int i = 0; i < state.range(0); ++i) {
        tree.TINSERT(generateRandomInt(1, 10000));
    }
    
    for (auto _ : state) {
        int count = 0;
        tree.inorderTraversal([&](int key) {
            benchmark::DoNotOptimize(key);
            count++;
        });
        benchmark::DoNotOptimize(count);
    }
}
BENCHMARK(BM_Tree_InorderTraversal)->Range(8, 8<<10);

// ==================== СРАВНИТЕЛЬНЫЕ BENCHMARK ====================

static void BM_Comparison_Push_1000(benchmark::State& state) {
    for (auto _ : state) {
        state.PauseTiming();
        Array arr;
        ForwardList flist;
        DoubleLinkedList dlist;
        Stack stack;
        Queue queue;
        state.ResumeTiming();
        
        // Массив
        for (int i = 0; i < 1000; ++i) {
            arr.MPUSH("test");
        }
        
        // Односвязный список
        for (int i = 0; i < 1000; ++i) {
            flist.FPUSH("test");
        }
        
        // Двусвязный список
        for (int i = 0; i < 1000; ++i) {
            dlist.LPUSH("test");
        }
        
        // Стек
        for (int i = 0; i < 1000; ++i) {
            stack.SPUSH("test");
        }
        
        // Очередь
        for (int i = 0; i < 1000; ++i) {
            queue.QPUSH("test");
        }
    }
}
BENCHMARK(BM_Comparison_Push_1000);

static void BM_Comparison_RandomAccess(benchmark::State& state) {
    const int SIZE = 1000;
    
    // Подготовка данных
    Array arr;
    ForwardList flist;
    DoubleLinkedList dlist;
    
    for (int i = 0; i < SIZE; ++i) {
        std::string val = "element_" + std::to_string(i);
        arr.MPUSH(val);
        flist.FPUSH(val);
        dlist.LPUSH(val);
    }
    
    std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<int> dist(0, SIZE - 1);
    
    for (auto _ : state) {
        int index = dist(rng);
        
        // Доступ к массиву
        benchmark::DoNotOptimize(arr.MGET(index));
        
        // Доступ к односвязному списку
        benchmark::DoNotOptimize(flist.FGET(index));
        
        // Доступ к двусвязному списку
        benchmark::DoNotOptimize(dlist.LGET(index));
    }
}
BENCHMARK(BM_Comparison_RandomAccess);

static void BM_Comparison_Serialization(benchmark::State& state) {
    const int SIZE = 1000;
    
    // Подготовка данных
    Array arr;
    ForwardList flist;
    DoubleLinkedList dlist;
    Stack stack;
    Queue queue;
    FullBinaryTree tree;
    
    for (int i = 0; i < SIZE; ++i) {
        std::string val = generateRandomString();
        arr.MPUSH(val);
        flist.FPUSH(val);
        dlist.LPUSH(val);
        stack.SPUSH(val);
        queue.QPUSH(val);
        tree.TINSERT(generateRandomInt(1, 10000));
    }
    
    for (auto _ : state) {
        arr.serialize("bench_arr.bin");
        flist.serialize("bench_flist.bin");
        dlist.serialize("bench_dlist.bin");
        stack.serialize("bench_stack.bin");
        queue.serialize("bench_queue.bin");
        tree.serialize("bench_tree.bin");
        
        benchmark::ClobberMemory();
    }
    
    // Очистка временных файлов
    std::remove("bench_arr.bin");
    std::remove("bench_flist.bin");
    std::remove("bench_dlist.bin");
    std::remove("bench_stack.bin");
    std::remove("bench_queue.bin");
    std::remove("bench_tree.bin");
}
BENCHMARK(BM_Comparison_Serialization);

// ==================== МНОГОПОТОЧНЫЙ BENCHMARK ====================

static void BM_Multithreaded_Array(benchmark::State& state) {
    if (state.thread_index == 0) {
        // Setup code here
    }
    
    for (auto _ : state) {
        Array arr;
        for (int i = 0; i < 100; ++i) {
            arr.MPUSH(generateRandomString());
        }
    }
}
BENCHMARK(BM_Multithreaded_Array)->Threads(2)->Threads(4)->Threads(8);

static void BM_Multithreaded_Stack(benchmark::State& state) {
    for (auto _ : state) {
        Stack stack;
        for (int i = 0; i < 100; ++i) {
            stack.SPUSH(generateRandomString());
        }
        
        while (!stack.isEmpty()) {
            stack.SPOP();
        }
    }
}
BENCHMARK(BM_Multithreaded_Stack)->Threads(2)->Threads(4)->Threads(8);

// ==================== ПАМЯТЬ И РАЗМЕРЫ ====================

static void BM_Memory_Usage_Array(benchmark::State& state) {
    for (auto _ : state) {
        Array arr;
        for (int i = 0; i < state.range(0); ++i) {
            arr.MPUSH(generateRandomString(50));
        }
        
        state.counters["Capacity"] = arr.getCapacity();
        state.counters["MemoryPerElement"] = benchmark::Counter(
            50 + sizeof(std::string),  // Примерный размер
            benchmark::Counter::kAvgThreads
        );
    }
}
BENCHMARK(BM_Memory_Usage_Array)->Range(8, 8<<12);

// ==================== ОСНОВНАЯ ФУНКЦИЯ ====================

BENCHMARK_MAIN();
[file content end]
