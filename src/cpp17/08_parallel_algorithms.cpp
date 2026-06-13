/*
理论摘要：
- seq、par、par_unseq 描述实现被允许采用的执行方式，不保证实际线程数量。
- 并行回调必须独立、无数据竞争，并且不能依赖调用顺序。
- par_unseq 还允许交错和向量化，对同步与副作用限制更强。
- 并行有调度和内存开销，是否更快必须使用相同输入进行基准测量。
- 归约优先使用 reduce/transform_reduce，避免在回调中写共享累加器。
详细理论：docs/theory/cpp17.md - 25. 并行算法与执行策略
*/
#include <iostream>
#include <vector>
#include <algorithm>
#include <execution>
#include <chrono>
#include <random>
#include <numeric>

using namespace std;
using namespace std::chrono;

vector<int> generateLargeVector(size_t size) {
    vector<int> vec(size);
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> dis(1, 1000);

    for (size_t i = 0; i < size; ++i) {
        vec[i] = dis(gen);
    }
    return vec;
}


template<typename Policy>
void benchmarkSort(const string& name, Policy policy, vector<int> vec) {
    auto start = high_resolution_clock::now();
    sort(policy, vec.begin(), vec.end());
    auto end = high_resolution_clock::now();
    auto duration = duration_cast<milliseconds>(end - start);
    cout << name << ": " << duration.count() << " ms" << endl;
}

template<typename Policy>
void benchmarkForEach(const string& name, Policy policy, vector<int> vec) {
    auto start = high_resolution_clock::now();
    for_each(policy, vec.begin(), vec.end(), [](int& x) { x *= 2; });
    auto end = high_resolution_clock::now();
    auto duration = duration_cast<milliseconds>(end - start);
    cout << name << ": " << duration.count() << " ms" << endl;
}

template<typename Policy>
void benchmarkTransform(const string& name, Policy policy, vector<int> input) {
    vector<long long> output(input.size());
    auto start = high_resolution_clock::now();
    transform(policy, input.begin(), input.end(), output.begin(),
              [](int x) { return static_cast<long long>(x) * x; });
    auto end = high_resolution_clock::now();
    auto duration = duration_cast<milliseconds>(end - start);
    cout << name << ": " << duration.count() << " ms" << endl;
}

template<typename Policy>
void benchmarkReduce(const string& name, Policy policy, vector<int> vec) {
    auto start = high_resolution_clock::now();
    const auto sum = reduce(policy, vec.begin(), vec.end(), 0LL);
    auto end = high_resolution_clock::now();
    auto duration = duration_cast<milliseconds>(end - start);
    cout << name << ": " << duration.count() << " ms (sum = " << sum << ")" << endl;
}

template<typename Policy>
void benchmarkFind(const string& name, Policy policy, vector<int> vec, int target) {
    auto start = high_resolution_clock::now();
    auto it = find(policy, vec.begin(), vec.end(), target);
    auto end = high_resolution_clock::now();
    auto duration = duration_cast<milliseconds>(end - start);
    cout << name << ": " << duration.count() << " ms";
    if (it != vec.end()) {
        cout << " (found at index " << (it - vec.begin()) << ")";
    } else {
        cout << " (not found)";
    }
    cout << endl;
}

int main(int argc, char* argv[]) {
    cout << "=== C++17: Parallel Algorithms ===" << endl;

    const bool performanceMode = argc > 1 && string(argv[1]) == "--performance";
    const size_t VECTOR_SIZE = performanceMode ? 1'000'000 : 10'000;
    cout << "Generating vector of size " << VECTOR_SIZE << "..." << endl;
    auto vec = generateLargeVector(VECTOR_SIZE);
    cout << "Vector generated." << endl;

    int target = vec[VECTOR_SIZE / 2];
    cout << "Target for find: " << target << endl;

    cout << "\n--- Execution Policies ---" << endl;
    cout << "std::execution::seq - Sequential execution" << endl;
    cout << "std::execution::par - Parallel execution" << endl;
    cout << "std::execution::par_unseq - Parallel and unsequenced execution" << endl;

    cout << "\n--- std::sort Benchmark ---" << endl;
    benchmarkSort("Sequential sort", execution::seq, vec);
    benchmarkSort("Parallel sort", execution::par, vec);
    benchmarkSort("Parallel unsequenced sort", execution::par_unseq, vec);

    cout << "\n--- std::for_each Benchmark ---" << endl;
    benchmarkForEach("Sequential for_each", execution::seq, vec);
    benchmarkForEach("Parallel for_each", execution::par, vec);
    benchmarkForEach("Parallel unsequenced for_each", execution::par_unseq, vec);

    cout << "\n--- std::transform Benchmark ---" << endl;
    benchmarkTransform("Sequential transform", execution::seq, vec);
    benchmarkTransform("Parallel transform", execution::par, vec);
    benchmarkTransform("Parallel unsequenced transform", execution::par_unseq, vec);

    cout << "\n--- std::reduce Benchmark ---" << endl;
    benchmarkReduce("Sequential reduce", execution::seq, vec);
    benchmarkReduce("Parallel reduce", execution::par, vec);
    benchmarkReduce("Parallel unsequenced reduce", execution::par_unseq, vec);

    cout << "\n--- std::find Benchmark ---" << endl;
    benchmarkFind("Sequential find", execution::seq, vec, target);
    benchmarkFind("Parallel find", execution::par, vec, target);
    benchmarkFind("Parallel unsequenced find", execution::par_unseq, vec, target);

    cout << "\n--- Supported Parallel Algorithms ---" << endl;
    cout << "1. sort, stable_sort" << endl;
    cout << "2. for_each, for_each_n" << endl;
    cout << "3. transform, transform_reduce" << endl;
    cout << "4. reduce, inclusive_scan, exclusive_scan" << endl;
    cout << "5. find, find_if, find_if_not" << endl;
    cout << "6. count, count_if" << endl;
    cout << "7. all_of, any_of, none_of" << endl;
    cout << "8. copy, copy_if, copy_n" << endl;
    cout << "9. fill, fill_n" << endl;
    cout << "10. generate, generate_n" << endl;
    cout << "11. remove, remove_if" << endl;
    cout << "12. replace, replace_if" << endl;
    cout << "13. reverse, rotate" << endl;
    cout << "14. unique" << endl;
    cout << "15. partition, stable_partition" << endl;
    cout << "16. merge" << endl;
    cout << "17. set_difference, set_intersection, set_union, set_symmetric_difference" << endl;
    cout << "18. min_element, max_element, minmax_element" << endl;
    cout << "19. is_partitioned, is_sorted, is_sorted_until" << endl;
    cout << "20. adjacent_find, adjacent_difference" << endl;
    cout << "21. inner_product" << endl;

    cout << "\n--- Notes ---" << endl;
    cout << "1. Parallel execution may not always be faster (overhead)" << endl;
    cout << "2. Best for large datasets" << endl;
    cout << "3. Operations must be thread-safe" << endl;
    cout << "4. No guarantee on order of execution" << endl;
    cout << "5. par_unseq allows vectorization (SIMD)" << endl;

    cout << "\n--- When to Use ---" << endl;
    cout << "- Large datasets (100k+ elements)" << endl;
    cout << "- Independent operations on elements" << endl;
    cout << "- No dependencies between iterations" << endl;
    cout << "- Performance-critical code" << endl;

    return 0;
}

/*
==================== 练习题 ====================
任务 A：使用 seq 和 par 对相同随机数据排序，验证结果一致并打印耗时。
任务 B：使用 transform_reduce 计算平方和，不在并行回调中写共享变量。
验收条件：基准输入一致，计算使用足够宽的整数类型，不预设并行一定更快。
参考答案：docs/solutions/cpp17.md - 25. 并行算法
*/
