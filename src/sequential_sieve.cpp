#include <iostream>
#include <vector>
#include <cmath>
#include <chrono>
using namespace std;
using namespace chrono;
int main()
{
    long long N;
    cout << "Enter maximum limit: ";
    cin >> N;
    if (N < 2)
    {
        cout << "No prime numbers exist below 2.\n";
        return 0;
    }
    // Initially assume all numbers are prime
    vector<bool> isPrime(N + 1, true);
    isPrime[0] = false;
    isPrime[1] = false;

    // Start measuring execution time
    auto start = high_resolution_clock::now();

    // Sieve algorithm
    for (long long p = 2; p <= sqrt(N); p++)
    {
        if (isPrime[p])
        {
            for (long long j = p * p; j <= N; j += p)
            {
                isPrime[j] = false;
            }
        }
    }

    // Count prime numbers
    long long primeCount = 0;

    for (long long i = 2; i <= N; i++)
    {
        if (isPrime[i])
        {
            primeCount++;
        }
    }

    // Stop measuring execution time
    auto stop = high_resolution_clock::now();

    double executionTime =
        duration<double>(stop - start).count();

    // Display results
    cout << "\n========== RESULTS ==========\n";

    cout << "Algorithm: Sequential Sieve\n";
    cout << "Maximum Limit: " << N << endl;
    cout << "Total Prime Numbers: " << primeCount << endl;

    cout << "Execution Time: "
         << executionTime << " seconds\n";

    cout << "=============================\n";

    return 0;
}
