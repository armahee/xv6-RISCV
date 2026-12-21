#include "kernel/types.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  if (argc != 2) {
    printf("Usage: pstest <n>\n");
    return -1;
  }

  if (argv[1][0] == '\0') {
    printf("Error: Number of children must be between 1 and 5.\n");
    return -1;
  }

  int n = 0;
  for (int i = 0; argv[1][i] != '\0'; i++) {
    if (argv[1][i] < '0' || argv[1][i] > '9') {
      printf("Error: Number of children must be between 1 and 5.\n");
      return -1;
    }
    int d = argv[1][i] - '0';
    if (n > (2147483647 - d) / 10) {
      printf("Error: Number of children must be between 1 and 5.\n");
      return -1;
    }
    n = n * 10 + d;
  }

  if (n < 1 || n > 5) {
    printf("Error: Number of children must be between 1 and 5.\n");
    return -1;
  }

  printf("Creating %d child processes...\n", n);

  int created = 0;
  for (int i = 0; i < n; i++) {
    int pid = fork();
    if (pid < 0) {
      printf("Error: fork failed.\n");
      break;
    }
    if (pid == 0) {
      printf("Child created. PID: %d\n", getpid());
      sleep(200);
      exit(0);
    }
    created++;
  }

  for (int i = 0; i < created; i++) {
    wait(0);
  }

  printf("All child processes have terminated.\n");
  return 0;
}