/*ASSINGMENT 3 QUESTION 5
* Name:    Ibraheem Riaz
* Roll No: 26K-0009
* Class:   BAI 1A
*/

#include  <stdio.h>
#include <stdlib.h>
int main(){
    int n;
    printf("Enter value of N: ");
    scanf("%d",&n);
    if(n%2 == 0){
        printf("Invaid input ! Please enter odd number");
        return 0;
    }
    int o = n-3;
    int rows,cols;
    rows = (n*3)-2;
    cols = (4*n)-3;
    char **array = (char **)malloc(rows * sizeof(char *));      //Declaration of array
    for (int i = 0; i < rows; i++) {
        array[i] = (char *)malloc(cols * sizeof(char));
    }
    for(int i = 0; i<rows;i++){
        for(int j =0; j<cols;j++){
            array[i][j] =' ';              //Initialisation
        }
    }
    int temp,help;
    int mid = cols/2;
    array[0][mid] = '*';
    int add = 1;
    for(int i=1; i<n;i++){
        array[i][mid+add] = '*';
        array[i][mid-add] = '*';
        add++;
        if(i==(n-1)){
            for(int j=0;j<n-1;j++){
                array[i][mid+add] = '*';
                array[i][mid-add] = '*';
                add++;
            }
            temp = i+1;
            add--;
            for(int l=0;l<n-1;l++){
                add--;
                array[temp][mid+add]='*';
                array[temp][mid-add]='*';
                temp++;
            }
            printf("temp is %d\n",temp);
            help=1;
            for(int y=0;y<n-1;y++){
                add++;
                array[temp][mid-add] = '*';
                array[temp][mid+add] = '*';
                if(help<n+o){
                    array[temp][mid+help] = '*';
                    array[temp][mid-help] = '*';
                    temp++;help=help+2;
                }
            }
        }
    }






    for(int i = 0; i<rows;i++){         //prints whole array
        for(int j =0; j<cols;j++){
            printf("%c",array[i][j]);
        }
        printf("\n");
    }
}
