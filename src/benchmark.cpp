
#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>
#include <iomanip>
#include <omp.h>

using namespace std;

using ll = long long;

// Generate base primes up to sqrt(N)
vector<ll> generateBasePrimes(ll N)
{
    ll limit = sqrtl(N);

    vector<bool> isPrime(limit + 1, true);

    isPrime[0] = false;

    if (limit >= 1)
        isPrime[1] = false;

    for (ll p = 2; p <= limit / p; p++)
    {
        if (isPrime[p])
        {
            for (ll j = p * p; j <= limit; j += p)
                isPrime[j] = false;
        }
    }

    vector<ll> primes;

    for (ll i = 2; i <= limit; i++)
        if (isPrime[i])
            primes.push_back(i);

    return primes;
}

// Sequential segmented sieve
ll sequentialSegmented(
    ll N,
    ll segmentSize,
    const vector<ll> &basePrimes)
{
    ll count = 0;

    for (ll low = 2; low <= N; low += segmentSize)
    {
        ll high = min(low + segmentSize - 1, N);

        vector<bool> isPrime(high - low + 1, true);

        for (ll p : basePrimes)
        {
            if (p > high / p)
                break;

            ll start = max(
                p * p,
                ((low + p - 1) / p) * p);

            for (ll j = start; j <= high; j += p)
                isPrime[j - low] = false;
        }

        for (bool prime : isPrime)
            if (prime)
                count++;
    }

    return count;
}

// Parallel segmented sieve
ll parallelSegmented(
    ll N,
    ll segmentSize,
    const vector<ll> &basePrimes,
    int threads)
{
    ll count = 0;

    ll totalNumbers = N - 1;

    ll totalSegments =
        totalNumbers / segmentSize +
        (totalNumbers % segmentSize != 0);

// #pragma omp parallel for schedule(dynamic) \

#pragma omp parallel for schedule(static) \
    num_threads(threads) reduction(+ : count)

    for (ll s = 0; s < totalSegments; s++)
    {
        ll low = 2 + s * segmentSize;

        ll high = min(low + segmentSize - 1, N);

        vector<bool> isPrime(high - low + 1, true);

        for (ll p : basePrimes)
        {
            if (p > high / p)
                break;

            ll start = max(
                p * p,
                ((low + p - 1) / p) * p);

            for (ll j = start; j <= high; j += p)
                isPrime[j - low] = false;
        }

        ll localCount = 0;

        for (bool prime : isPrime)
            if (prime)
                localCount++;

        count += localCount;
    }

    return count;
}

int main()
{
    ll N, segmentSize;

    cout << "Enter maximum limit: ";
    cin >> N;

    cout << "Enter segment size: ";
    cin >> segmentSize;

    if (N < 2 || segmentSize <= 0)
    {
        cout << "Invalid input.\n";
        return 1;
    }

    // Generate base primes once for a fair comparison
    vector<ll> basePrimes = generateBasePrimes(N);

    // Sequential benchmark
    const int repetitions = 3;

    double sequentialTime = 0.0;
    ll sequentialCount = 0;

    // Warm-up run
    sequentialSegmented(N, segmentSize, basePrimes);

    for (int r = 0; r < repetitions; r++)
    {
        double start = omp_get_wtime();

        sequentialCount =
            sequentialSegmented(N, segmentSize, basePrimes);

        double stop = omp_get_wtime();

        sequentialTime += (stop - start);
    }

    sequentialTime /= repetitions;

    cout << "\nSequential prime count: "
         << sequentialCount << endl;

    cout << "\n========== PERFORMANCE RESULTS ==========\n";

    cout << fixed << setprecision(6);

    cout << left
         << setw(12) << "Threads"
         << setw(20) << "Time (seconds)"
         << setw(15) << "Speedup"
         << "Efficiency (%)\n";

    cout << "-----------------------------------------------------\n";

    vector<int> threadCounts = {1, 2, 4, 6, 8, 10, 12};
    for (int threads : threadCounts)
    {
        double parallelTime = 0.0;
        ll parallelCount = 0;

        // Repeat measurements to reduce timing noise

        for (int r = 0; r < repetitions; r++)
        {
            double t1 = omp_get_wtime();

            parallelCount = parallelSegmented(
                N, segmentSize, basePrimes, threads);

            double t2 = omp_get_wtime();

            parallelTime += (t2 - t1);
        }

        parallelTime /= repetitions;

        if (parallelCount != sequentialCount)
        {
            cout << "ERROR: Prime counts do not match!\n";
            return 1;
        }

        double speedup = sequentialTime / parallelTime;

        double efficiency = speedup / threads * 100.0;

        cout << left
             << setw(12) << threads
             << setw(20) << parallelTime
             << setw(15) << speedup
             << efficiency << endl;
    }

    cout << "\nSequential time: "
         << sequentialTime << " seconds\n";

    cout << "All prime counts verified successfully.\n";

    return 0;
}
