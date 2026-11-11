#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>
#include <chrono>
#include <omp.h>

using namespace std;
using namespace chrono;

using ll = long long;

// Generate base primes up to sqrt(N)
vector<ll> generateBasePrimes(ll N)
{
    ll limit = sqrtl(N);

    vector<bool> isPrime(limit + 1, true);

    if (limit >= 0)
        isPrime[0] = false;

    if (limit >= 1)
        isPrime[1] = false;

    for (ll p = 2; p <= limit / p; p++)
    {
        if (isPrime[p])
        {
            for (ll j = p * p; j <= limit; j += p)
            {
                isPrime[j] = false;
            }
        }
    }

    vector<ll> primes;

    for (ll i = 2; i <= limit; i++)
    {
        if (isPrime[i])
        {
            primes.push_back(i);
        }
    }

    return primes;
}

// Parallel Segmented Sieve using OpenMP
ll parallelSegmentedSieve(ll N, ll segmentSize, int numThreads)
{
    // Generate base primes before parallel processing
    vector<ll> basePrimes = generateBasePrimes(N);

    ll primeCount = 0;

    // Number of segments covering the range 2 to N
    ll totalNumbers = N - 1;

    ll totalSegments =
        totalNumbers / segmentSize +
        (totalNumbers % segmentSize != 0);

// Distribute segments among OpenMP threads
#pragma omp parallel for schedule(dynamic) \
    num_threads(numThreads) reduction(+ : primeCount)

    for (ll s = 0; s < totalSegments; s++)
    {
        // Calculate current segment boundaries
        ll low = 2 + s * segmentSize;

        ll high = min(low + segmentSize - 1, N);

        // Each iteration has its own segment array
        vector<bool> isPrime(high - low + 1, true);

        // Mark composite numbers using base primes
        for (ll p : basePrimes)
        {
            if (p > high / p)
                break;

            ll start = max(
                p * p,
                ((low + p - 1) / p) * p);

            for (ll j = start; j <= high; j += p)
            {
                isPrime[j - low] = false;
            }
        }

        // Count primes in the current segment
        ll localCount = 0;

        for (ll i = 0; i < (ll)isPrime.size(); i++)
        {
            if (isPrime[i])
            {
                localCount++;
            }
        }

        // Each iteration contributes to the reduction
        primeCount += localCount;
    }

    return primeCount;
}

int main()
{
    ll N;
    ll segmentSize;
    int numThreads;

    cout << "Enter maximum limit: ";
    cin >> N;

    cout << "Enter segment size: ";
    cin >> segmentSize;

    cout << "Enter number of threads: ";
    cin >> numThreads;

    // Validate input
    if (N < 2)
    {
        cout << "Maximum limit must be at least 2.\n";
        return 0;
    }

    if (segmentSize <= 0 || numThreads <= 0)
    {
        cout << "Segment size and thread count must be positive.\n";
        return 0;
    }

    // Measure complete execution time
    auto start = high_resolution_clock::now();

    ll primeCount =
        parallelSegmentedSieve(N, segmentSize, numThreads);

    auto stop = high_resolution_clock::now();

    double executionTime =
        duration<double>(stop - start).count();

    // Display results
    cout << "\n========== RESULTS ==========\n";

    cout << "Algorithm: OpenMP Parallel Segmented Sieve\n";
    cout << "Maximum Limit: " << N << endl;
    cout << "Segment Size: " << segmentSize << endl;
    cout << "Number of Threads: " << numThreads << endl;

    cout << "Total Prime Numbers: " << primeCount << endl;

    cout << "Execution Time: "
         << executionTime << " seconds\n";

    cout << "=============================\n";

    return 0;
}
