#include <stdio.h>
#include <signal.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/time.h>
#include <sys/wait.h>

//Create 10 sibling worker processes, all multiplying by 2 and adding 2  to all positions in the vector .
//Automatically check   if all positions in the resulting vector have equal values ​​and explain what happened.
//check the execution time, but do not count the creation and termination times of the processes.

#define VECTOR_SIZE 10000

//function to manipulate the values of the array
//also check if all the elements are equal
void mult_add(int arr[]){

    for(int i=0; i< VECTOR_SIZE; i++){
        int val = arr[i];
        val *= 2; 
        val += 2; 
        arr[i] = val; 
    }
}

int check_equal(int arr[]){
    int equal = 1;
    for(int i = 0; i< VECTOR_SIZE; i++){
        if(arr[i] != arr[0]){
            //false
            equal = 0;
            break;
        }
    }

    return equal;
}
 
int main(int argc, char *argv[]){

    int vector[VECTOR_SIZE];
    int num_workers = 10; 
    pid_t pids[num_workers];

    struct timeval start, end;
    gettimeofday(&start, NULL);

    //initialize the vector array
    for(int i=0; i< VECTOR_SIZE; i++){
        vector[i] = 5;
    }

    for(int i=0; i<num_workers; i++){
        pids[i] = fork(); 

        if(pids[i] < 0){
            //error in fork
            perror("Child process failed");
            exit(1);
        }else if(pids[i] == 0){
            //inside the child process
            printf("Child process %d: %d \n", i+1, getpid());
            //multiply and add 2 to each value in the vector array
            mult_add(vector);
            exit(0);

        }
    }

    gettimeofday(&end, NULL);

    //Parent process, wait for children
    for(int i=0; i<num_workers; i++){
        wait(NULL);
    }

    //check if the elements are equal
    if(check_equal(vector) == 1){
        printf("all values are equal \n");
    }else{
        printf("all values are NOT equal \n");
    }

    long time_taken = (end.tv_sec - start.tv_sec) * 1000000L +
                      (end.tv_usec - start.tv_usec);

    printf("Execution time (microseconds): %ld\n", time_taken);

    return 0; 
}


