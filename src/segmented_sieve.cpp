#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>
#include <chrono>
#include <cstdint>

using namespace std;
using namespace chrono;

using ll = long long;

// Generate all prime numbers up to sqrt(N)
vector<ll> generateBasePrimes(ll N)
{
    ll limit = sqrtl(N);

    vector<bool> isPrime(limit + 1, true);

    isPrime[0] = false;

    if (limit >= 1)
        isPrime[1] = false;

    for (ll p = 2; p * p <= limit; p++)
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

// Process the complete range using segments
ll segmentedSieve(ll N, ll segmentSize)
{
    // Generate base primes
    vector<ll> basePrimes = generateBasePrimes(N);

    ll primeCount = 0;

    // Process one segment at a time
    for (ll low = 2; low <= N; low += segmentSize)
    {
        ll high = min(low + segmentSize - 1, N);

        // Initially assume every number in this segment is prime
        vector<bool> isPrime(high - low + 1, true);

        // Mark multiples of base primes as composite
        for (ll p : basePrimes)
        {
            if (p * p > high)
                break;

            ll start = max(p * p,
                           ((low + p - 1) / p) * p);

            for (ll j = start; j <= high; j += p)
            {
                isPrime[j - low] = false;
            }
        }

        // Count remaining prime numbers
        for (ll i = 0; i <= high - low; i++)
        {
            if (isPrime[i])
            {
                primeCount++;
            }
        }
    }

    return primeCount;
}

int main()
{
    ll N;
    ll segmentSize;

    cout << "Enter maximum limit: ";
    cin >> N;

    cout << "Enter segment size: ";
    cin >> segmentSize;

    if (N < 2)
    {
        cout << "No prime numbers exist below 2.\n";
        return 0;
    }

    if (segmentSize <= 0)
    {
        cout << "Segment size must be positive.\n";
        return 0;
    }

    // Start execution timer
    auto start = high_resolution_clock::now();

    // Execute segmented sieve
    ll primeCount = segmentedSieve(N, segmentSize);

    // Stop execution timer
    auto stop = high_resolution_clock::now();

    double executionTime =
        duration<double>(stop - start).count();

    // Display results
    cout << "\n========== RESULTS ==========\n";

    cout << "Algorithm: Sequential Segmented Sieve\n";
    cout << "Maximum Limit: " << N << endl;
    cout << "Segment Size: " << segmentSize << endl;
    cout << "Total Prime Numbers: " << primeCount << endl;

    cout << "Execution Time: "
         << executionTime << " seconds\n";

    cout << "=============================\n";

    return 0;
}
