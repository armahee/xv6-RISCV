#include "kernel/types.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  if(argc != 1){
    printf("Usage: pscount\n");
    return -1;
  }

  int count = pscount();

  if(count < 0){
    printf("Error: Unable to count processes.\n");
    return -1;
  }

  printf("Total allocated processes: %d\n", count);

  return 0;
}
