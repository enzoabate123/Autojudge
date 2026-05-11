#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <stdio.h>

int main()
{
   int n = 1;
   pid_t pidFilho = fork();
   
   if (pidFilho < 0){
       printf("fork filho falhou");
   }
   // processo filho
   if(pidFilho == 0){
     
   
        pid_t pidNeto = fork();
        if(pidNeto < 0){
              printf("fork neto falhou");
        }
       
        //proceso neto
        if(pidNeto == 0){
           for( int i = 0; i<1000; i++){
           n = n + 100;
                printf("\n processo neto, pid=%d, n=%d \n", getpid(), n);
           }
          
           
           exit(0);
       } else{
           //processo pai(que é o filho)
       
            for( int i = 0; i<1000; i++){
                n = n + 10;
                 printf("\n processo filho, pid=%d, n=%d \n", getpid(), n);
            }
         
          waitpid(pidNeto, NULL, 0);
       }
   } else {
     
    // processo pai
       for( int i = 0; i<1000; i++){
           n++;
            printf("\n processo pai, pid=%d, n=%d \n", getpid(), n);
       }
       
       
        waitpid(pidFilho, NULL, 0);

   }
   
   return 0;
}
