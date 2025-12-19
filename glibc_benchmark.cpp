#include <iostream>
#include <vector>
#include <chrono>

int main() {
    const int ITERATIONS = 10000000; // 10 milioni di allocazioni
    auto start = std::chrono::high_resolution_clock::now();

    for (int i = 0; i < ITERATIONS; ++i) {
        // Alloca e dealloca subito (Small Object - 8 bytes)
        volatile int* p = new int; 
        delete p;
    }

    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start).count();

    std::cout << "GLIBC System Allocator Results:" << std::endl;
    std::cout << "Total Time: " << duration << " ns" << std::endl;
    std::cout << "Average Latency per Op: " << (double)duration / ITERATIONS << " ns" << std::endl;

    return 0;
}
