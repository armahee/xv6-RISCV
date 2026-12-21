#include "kernel/types.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  if (argc != 1) {
    printf("Usage: psstat\n");
    return -1;
  }

  psstat();
  return 0;
}