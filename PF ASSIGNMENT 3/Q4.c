/*ASSINGMENT 3 QUESTION 4
* Name:    Ibraheem Riaz
* Roll No: 26K-0009
* Class:   BAI 1A

Mathematical Specifications:
- Input (n): Must be an odd integer.
- Total Rows: (N * 2) - 1
- Total Columns: (4 * N) - 3
- Center Position (mid): cols / 2
*/


#include <stdio.h>
#include <stdlib.h>
int main(){
    int n;
    printf("Enter value of N: ");
    scanf("%d",&n);
    if(n%2 == 0 || n<0){
        printf("Invaid input ! Please enter a positive odd number");
        return 0;
    }
    int rows,cols;
    rows = (n*2)-1;
    cols = (n*4)-3;
    char **array = (char **)malloc(rows * sizeof(char *));      //Declaration of array
    for (int i = 0; i < rows; i++) {
        array[i] = (char *)malloc(cols * sizeof(char));
    }
    for(int i = 0; i<rows;i++){
        for(int j =0; j<cols;j++){
            array[i][j] =' ';              //Initialisation
        }
    }

    int mid = cols/2;
    int add = 2;                         // used for creating pattern
    for(int i =1; i<rows/2; i++){        //stores * from start to midd point 
        array[i][mid+add] = '*';
        array[i][mid-add] = '*';
        add = add + 2;
    }

    for(int i =rows/2; i<rows; i++){     //stores * from mid to end point
        array[i][mid+add] = '*';
        array[i][mid-add] = '*';
        add--;
    }
    add--;
    while(add>0){                        //this stores * for the last line to complete the pentagon
        array[rows-1][mid-add] = '*';
        array[rows-1][mid+add] = '*';
        add=add-2;
    }
    array[rows-1][mid] = '*';           //stores * in last line's midpoint
    array[0][mid] = '*';
    for(int i = 0; i<rows;i++){         //prints whole array
        for(int j =0; j<cols;j++){
            printf("%c",array[i][j]);
        }
        printf("\n");
    }
    free(array);
}
