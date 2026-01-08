#include <iostream>
#include <chrono>

long long fibonacci(long long n) {
    if (n == 0) return 0;
    if (n == 1) return 1;
    return fibonacci(n - 1) + fibonacci(n - 2);
}
long long fib_fast(int n) {
    long long a = 0, b = 1;
    for (int i = 0; i < n; ++i) {
        long long tmp = a;
        a = b;
        b += tmp;
    }
    return a;
}

int main() {
    auto t1 = std::chrono::high_resolution_clock::now();
    long long n = fibonacci(45);

    auto t2 = std::chrono::high_resolution_clock::now();
    auto elapsed =  std::chrono::duration_cast<std::chrono::milliseconds>(t2 - t1);

    std::cout << "Fibonacci(45) = " << n << "\n";
    std::cout << "Elapsed time: " << elapsed.count() << " s\n";

    auto t3 = std::chrono::high_resolution_clock::now();
    n = fib_fast(45);

    auto t4 = std::chrono::high_resolution_clock::now();
    elapsed =  std::chrono::duration_cast<std::chrono::milliseconds>(t4 - t3);

    std::cout << "Fibonacci Fast (45) = " << n << "\n";
    std::cout << "Elapsed time: " << elapsed.count() << " s\n";

    return 0;
}
