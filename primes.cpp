#include <iostream>
#include <vector>

// Checks a single number using trial division up to sqrt(n).
// After handling 2 and 3, only numbers of the form 6k +/- 1 can be prime.
bool isPrime(long long n) {
    if (n < 2) return false;
    if (n < 4) return true;              // 2 and 3
    if (n % 2 == 0 || n % 3 == 0) return false;
    for (long long i = 5; i * i <= n; i += 6) {
        if (n % i == 0 || n % (i + 2) == 0) return false;
    }
    return true;
}

// Finds all primes up to limit using the Sieve of Eratosthenes.
std::vector<int> sieve(int limit) {
    std::vector<bool> composite(limit + 1, false);
    std::vector<int> primes;
    for (int i = 2; i <= limit; ++i) {
        if (!composite[i]) {
            primes.push_back(i);
            for (long long j = (long long)i * i; j <= limit; j += i)
                composite[j] = true;
        }
    }
    return primes;
}

int main() {
    int choice;
    std::cout << "1) Check if a number is prime\n"
              << "2) List all primes up to N\n"
              << "Choose: ";
    std::cin >> choice;

    if (choice == 1) {
        long long n;
        std::cout << "Enter a number: ";
        std::cin >> n;
        std::cout << n << (isPrime(n) ? " is prime.\n" : " is not prime.\n");
    } else if (choice == 2) {
        int limit;
        std::cout << "Enter N: ";
        std::cin >> limit;
        if (limit < 2) {
            std::cout << "No primes in that range.\n";
            return 0;
        }
        std::vector<int> primes = sieve(limit);
        std::cout << "Primes up to " << limit << " (" << primes.size() << " found):\n";
        for (int p : primes) std::cout << p << ' ';
        std::cout << '\n';
    } else {
        std::cout << "Invalid choice.\n";
    }
    return 0;
}
