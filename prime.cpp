#include <iostream>
#include <vector>
#include <chrono>
#include <cmath>

using namespace std;

vector<int> findPrimes(int n) {
    if (n < 2) return {};

    vector<bool> sieve(n+1, true);
    vector<int> primes;

    sieve[0] = sieve[1] = false;

    for(int i=2; i <= n; ++i) {
        if (sieve[i]) {
            primes.push_back(i);

            for(long long j = (long long)i * i; j <= n; j += i) {
                sieve[j] = false;
            }
        }
    }

    return primes;
}

// Export function for WASM (when compiled with Emscripten)
extern "C" {
    int countPrimes(int n) {
        auto primes = findPrimes(n);
        return primes.size();
    }
}

int main() {
    const int N = 100000000; // 100 million
    
    std::cout << "Finding primes from 1 to " << N << std::endl;
    
    auto start = std::chrono::high_resolution_clock::now();
    
    auto primes = findPrimes(N);
    
    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    
    std::cout << "Found " << primes.size() << " primes" << std::endl;
    std::cout << "Time taken: " << duration.count() << " ms" << std::endl;
    
    // Display first 10 primes for verification
    std::cout << "First 10 primes: ";
    for (int i = 0; i < std::min(10, (int)primes.size()); ++i) {
        std::cout << primes[i] << " ";
    }
    std::cout << std::endl;
    
    return 0;
}