#include "kernel/types.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  if(argc != 2){
    printf("Usage: psinfo <pid>\n");
    return -1;
  }

  int pid = 0;

  for(int i = 0; argv[1][i] != '\0'; i++){
    if(argv[1][i] < '0' || argv[1][i] > '9'){
      printf("Error: Invalid PID.\n");
      return -1;
    }

    int digit = argv[1][i] - '0';

    if(pid > (2147483647 - digit) / 10){
      printf("Error: Invalid PID.\n");
      return -1;
    }

    pid = pid * 10 + digit;
  }

  if(pid <= 0){
    printf("Error: Invalid PID.\n");
    return -1;
  }

  return psinfo(pid);
}
