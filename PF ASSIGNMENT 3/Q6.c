/*ASSIGNMENT 3 QUESTION 6
 * Name:    Ibraheem Riaz
 * Roll No: 26K-0009
 * Class:   BAI 1A */


#include <stdio.h>
#include <stdlib.h>



int compare(const void *x, const void *y)
{
    unsigned long long p = *(const unsigned long long *)x;
    unsigned long long q = *(const unsigned long long *)y;

    if (p < q) return -1;
    if (p > q) return 1;
    return 0;
}



int main(int argc, char *argv[]){
    int n = atoi(argv[1]);

     /*Aurguments validation */
    if (argc != 2 || n<1)
    {
        printf("Error: usage is\n%s <filename>\n", argv[0]);
        return 1;
    }

    int limit = 20;
    unsigned long long total = (unsigned long long)limit * (limit + 1) / 2;
    unsigned long long *sum = (unsigned long long *)malloc(total * sizeof(unsigned long long));

    int k=0;
    for(int i =1; i<limit; i++){
        for(int j=i; j<limit; j++){
            sum[k] = (unsigned long long)i*i*i + (unsigned long long)j*j*j;
            k++;
        }
    }
    qsort(sum,total,sizeof(sum[0]),compare);
    for(int i=0; i<total; i++){
        printf("%d) %llu ",i,sum[i]);
    }

}
