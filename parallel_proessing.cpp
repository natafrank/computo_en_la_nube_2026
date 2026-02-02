#include <iostream>
#include <omp.h>

#define N 1000
#define chunk 20
#define mostrar 10

void printArray(float *d);

int main(){
    // std::cout<<"Test";

    // #ifdef _OPENMP
    //     std::cout<<"OMP Working." <<std::endl;
    // #endif 

    std::cout<<"Parallel sum of arrays.";

    float a[N], b[N], c[N];
    int i;

    for (i = 0; i < N; i++){
        a[i] = i * 10;
        b[i] = (i + 3) * 3.7;
    }

    int slice = chunk;

    #pragma omp parallel for \
    shared(a, b, c, slice) private (i) \
    schedule (static, slice)

     for (i = 0; i < N; i++){
        c[i] = a[i] + b[i];
        std::cout<<"Printing next " << mostrar << " values from array a: " << std::endl;
        printArray(a);

        std::cout<<"Printing next " << mostrar << " values from array b: " << std::endl;
        printArray(b);

        std::cout<<"Printing next " << mostrar << " values from array c: " << std::endl;
        printArray(c);
    }
}

void printArray(float *d){
    for (int x = 0; x < mostrar; x ++){
        std::cout<< d[x] << " - ";
    }
    std::cout << std::endl;
}