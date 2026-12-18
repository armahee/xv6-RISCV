#include "kernel/types.h"
#include "user/user.h"

int main(int argc, char *argv[]){
    if(argc != 2){
        printf("Usage: psinfo <pid>\n");
        return -1;
    }
    for(int i=0;argv[1][i]!='\0';i++){
        if(argv[1][i]>'9'||argv[1][i]<'0'){
            printf("Error: Invalid PID.\n");
            return -1;
        }
    }
    int n = atoi(argv[1]);
    if(n <= 0){
        printf("Error: Invalid PID.\n");
        return -1;
    }
    return psinfo(n);
}