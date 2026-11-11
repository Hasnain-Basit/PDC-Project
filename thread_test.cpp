#include <iostream>
#include <omp.h>

using namespace std;

int main()
{
    #pragma omp parallel num_threads(4)
    {
        int id = omp_get_thread_num();

        #pragma omp critical
        {
            cout << "Executing on Thread: "
                 << id << endl;
        }
    }

    return 0;
}
