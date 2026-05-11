//Repeat the program now using  Threads  instead of processes.
//Automatically check   if all positions in the resulting vector have equal values
//Check the execution time, but do not count the creation and completion times of the tasks.


#include <signal.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/time.h>
#include <sys/wait.h>
#include <pthread.h>
#include <stdio.h>


#define NUM_THREADS 10
#define VECTOR_SIZE 10000


int vector[VECTOR_SIZE];

//function to check equality of each element in the array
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

//maninuplates the elements in the array
void* worker_function(void *threadid){
    //main thread function
    for(int i=0; i<VECTOR_SIZE; i++){
        vector[i] = vector[i] *2 + 2;
    }

    return NULL;


}

int main(){
    pthread_t thread[NUM_THREADS];

    for(int i=0; i<VECTOR_SIZE; i++){
        vector[i] = 5;
    }

    struct timeval start, end;
    gettimeofday(&start, NULL);

    for(int i = 0; i<NUM_THREADS; i++){
        printf("creating thread %d \n", i+1);
        pthread_create(&thread[i], NULL, worker_function, NULL);
    }

    for(int i=0; i< NUM_THREADS; i++){
        pthread_join(thread[i], NULL);
    }

    gettimeofday(&end, NULL);

    //check if the elements in the array are equal
    if(check_equal(vector) == 1){
        printf("all values are equal \n");
    }else{
        printf("all values are NOT equal \n");
    }

    long time_taken = (end.tv_sec - start.tv_sec) * 1000000L +
                      (end.tv_usec - start.tv_usec);

    printf("Execution time (microseconds): %ld\n", time_taken);
}