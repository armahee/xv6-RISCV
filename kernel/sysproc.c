#include "types.h"
#include "riscv.h"
#include "defs.h"
#include "param.h"
#include "memlayout.h"
#include "spinlock.h"
#include "proc.h"
#include "vm.h"

uint64
sys_exit(void)
{
  int n;
  argint(0, &n);
  kexit(n);
  return 0; // not reached
}

uint64
sys_getpid(void)
{
  return myproc()->pid;
}

uint64
sys_fork(void)
{
  return kfork();
}

uint64
sys_wait(void)
{
  uint64 p;
  argaddr(0, &p);
  return kwait(p);
}

uint64
sys_sbrk(void)
{
  uint64 addr;
  int t;
  int n;

  argint(0, &n);
  argint(1, &t);
  addr = myproc()->sz;

  if (t == SBRK_EAGER || n < 0) {
    if (growproc(n) < 0) {
      return -1;
    }
  } else {
    // Lazily allocate memory for this process: increase its memory
    // size but don't allocate memory. If the processes uses the
    // memory, vmfault() will allocate it.
    if (addr + n < addr)
      return -1;
    if (addr + n > TRAPFRAME)
      return -1;
    myproc()->sz += n;
  }
  return addr;
}

uint64
sys_pause(void)
{
  int n;
  uint ticks0;

  argint(0, &n);
  if (n < 0)
    n = 0;
  acquire(&tickslock);
  ticks0 = ticks;
  while (ticks - ticks0 < n) {
    if (killed(myproc())) {
      release(&tickslock);
      return -1;
    }
    sleep_prepare(&ticks);
    release(&tickslock);
    sleep();
    acquire(&tickslock);
  }
  release(&tickslock);
  return 0;
}

uint64
sys_kill(void)
{
  int pid;

  argint(0, &pid);
  return kkill(pid);
}

// return how many clock tick interrupts have occurred
// since start.
uint64
sys_uptime(void)
{
  uint xticks;

  acquire(&tickslock);
  xticks = ticks;
  release(&tickslock);
  return xticks;
}

uint64
sys_ps(void)
{
  procdump(); // print the process table to the console
  return 0;
}

//sleep(int)
extern uint ticks;
extern struct spinlock tickslock;

uint64
sys_sleep(void)
{
  int n;
  uint ticks0;
  // Retrieve the number of ticks from the user.
  argint(0, &n);
  // Handle non-positive sleep duration.
  if(n <= 0){
    return 0;
  }
  // Record the current clock tick.
  acquire(&tickslock);
  ticks0 = ticks;
  release(&tickslock);
  while(1){
    // Check whether the process has been killed.
    if(killed(myproc())){
      return -1;
    }
    // Check whether the required time has elapsed.
    acquire(&tickslock);
    if(ticks - ticks0 >= (uint)n){
      release(&tickslock);
      break;
    }
    release(&tickslock);
    // Voluntarily give up the CPU.
    yield();
  }
  return 0;
}

//psinfo(int)
extern int procinfo(int);
uint64
sys_psinfo(void)
{
  int pid;
  argint(0, &pid);
  return procinfo(pid);
}

// psfilter(int state)
extern int procfilter(int);

uint64
sys_psfilter(void)
{
  int state;
  argint(0, &state);
  return procfilter(state);
}
// pscount(void)
extern int proccount(void);

uint64
sys_pscount(void)
{
  return proccount();
}

extern void procstat(void);

uint64
sys_psstat(void)
{
  procstat();
  return 0;
}