#include <stdio.h>
#include <pthread.h>

pthread_mutex_t m;

struct v{
    int num;
    pthread_cond_t c,c_1;
};

void* print(struct v* b){
    struct v a = *b;
    while(1){
        pthread_mutex_lock(&m);
        pthread_cond_wait(&a.c,&m);
        printf("%d\n",a.num);
        //usleep(20000);
        pthread_cond_broadcast(&a.c_1);
        pthread_mutex_unlock(&m);
    }
    printf("hi");
    return NULL;
}

int main(int argc, char* argv[]){
    int n = atoi(argv[1]);
    pthread_t p[n];
    pthread_cond_t c[n];
    struct v a;
    for(int i=0;i<n;i++){
        //usleep(100000);
        // printf("%d\n",i);
        a.num = i;
        a.c = c[i];
        if(i==n-1){a.c_1 = c[0];}
        else {a.c_1 = c[i+1];}
        pthread_create(&p[i],NULL,print,&a);
    }
    pthread_cond_broadcast(&c[0]);
    for(int i=0;i<n;i++){
        pthread_join(&p[i],NULL);
    }
}































//no need for locks in print since x is incremented only after print

// int x=1;

// void* print(int i){
//     // sleep(1);
//     printf("%d\n",i);
//     while(1){
//     while(x%10 != i){
//     // usleep(100);
//     }
//     printf("I an thread %d\n",i+1);
//     x = x+1;}
// }
//
// void* increment(void* a){
//     pthread_t p1[10];
//     for(int i=0;i<10;i++){pthread_create(&p1[i],NULL,print,i);
//         }
//     for(int i=0;i<10;i++){pthread_join(p1[i],NULL);}
//     printf("I am the main thread");
// }

// int main(int argc, char* argv[]){
//     pthread_t p;
//     pthread_create(&p,NULL,increment,NULL);
//     pthread_join(p,NULL);
// }