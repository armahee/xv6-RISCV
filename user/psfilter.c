#include "kernel/types.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  if(argc != 2){
    printf("Usage: psfilter <state>\n");
    printf("1 - USED\n");
    printf("2 - SLEEPING\n");
    printf("3 - RUNNABLE\n");
    printf("4 - RUNNING\n");
    printf("5 - ZOMBIE\n");
    return -1;
  }

  int state = 0;

  for(int i = 0; argv[1][i] != '\0'; i++){
    if(argv[1][i] < '0' || argv[1][i] > '9'){
      printf("Error: Invalid process state.\n");
      return -1;
    }

    int digit = argv[1][i] - '0';

    if(state > (2147483647 - digit) / 10){
      printf("Error: Invalid process state.\n");
      return -1;
    }

    state = state * 10 + digit;
  }

  if(state < 1 || state > 5){
    printf("Error: Invalid process state.\n");
    return -1;
  }

  int count = psfilter(state);

  if(count < 0)
    return -1;

  if(count == 0)
    printf("No matching processes found.\n");

  printf("Total matching processes: %d\n", count);

  return 0;
}
