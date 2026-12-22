/* Task 4 - how the OS keeps card-payment data away from another program on the ticket kiosk
   The payment program (user 2001) holds a test card number in its memory and in a file.
   The advert program runs on the same kiosk and tries five ways to read it. Two set-ups are tested:
     1. reduced kiosk OS: the advert program has its own user (2002)
     2. desktop style: both programs run as the same logged-in user (2001)
   Run with sudo: root is needed only to start the programs as different users.
   Vino Aldrin E, 192511481 */
#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <fcntl.h>
#include <signal.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/prctl.h>
#include <sys/ptrace.h>
#include <sys/stat.h>
#include <sys/uio.h>
#include <sys/wait.h>

#define CARD "4111111111111111"                     /* published test number, not a real card */
#define PLACE ((void *)0x600000000000)
#define FILE_NAME "/tmp/kiosk_card.dat"
static int blocked, tries;

static void become(int uid) { if (setgid(uid) || setuid(uid)) { perror("run with sudo"); exit(1); } }
static void result(const char *what, int ok, const char *why) {
  tries++; if (!ok) blocked++;
  printf("  %d. %-38s %s%s%s\n", tries, what, ok ? "CARD DATA READ" : "blocked", ok ? "" : ": ", ok ? "" : why);
}
static void advert(pid_t pay) {
  char buf[32] = "", path[64]; int fd, st;
  /* 1. the same address, but in the advert program's own memory */
  fflush(stdout); pid_t c = fork();
  if (c == 0) { volatile char x = *(volatile char *)PLACE; _exit(x == '4'); }
  waitpid(c, &st, 0);
  result("read the same memory address", WIFEXITED(st) && WEXITSTATUS(st), WIFSIGNALED(st) ? strsignal(WTERMSIG(st)) : "other data there");
  /* 2. the payment program's memory through /proc */
  snprintf(path, sizeof path, "/proc/%d/mem", pay);
  fd = open(path, O_RDONLY); if (fd >= 0) st = pread(fd, buf, 16, (off_t)PLACE);
  result("open /proc/<pid>/mem", memcmp(buf, CARD, 16) == 0, strerror(errno));
  /* 3. the system call that copies memory between processes */
  struct iovec l = { buf, 16 }, r = { PLACE, 16 }; memset(buf, 0, sizeof buf);
  st = process_vm_readv(pay, &l, 1, &r, 1, 0);
  result("process_vm_readv()", memcmp(buf, CARD, 16) == 0, strerror(errno));
  /* 4. attach like a debugger and read two words */
  memset(buf, 0, sizeof buf);
  if (ptrace(PTRACE_ATTACH, pay, NULL, NULL) == 0) {
    waitpid(pay, &st, 0);
    for (int i = 0; i < 2; i++) { long w = ptrace(PTRACE_PEEKDATA, pay, (char *)PLACE + 8 * i, NULL); memcpy(buf + 8 * i, &w, 8); }
    ptrace(PTRACE_DETACH, pay, NULL, NULL);
  }
  result("attach with ptrace()", memcmp(buf, CARD, 16) == 0, strerror(errno));
  /* 5. the file */
  memset(buf, 0, sizeof buf); fd = open(FILE_NAME, O_RDONLY); if (fd >= 0) st = read(fd, buf, 16);
  result("open the card file (mode 600)", memcmp(buf, CARD, 16) == 0, strerror(errno));
  printf("%d of %d attempts blocked by the operating system\n", blocked, tries);
}
static int test(int aduser) {
  int ready[2], st; char ok;
  if (pipe(ready)) return 1;
  pid_t pay = fork();
  if (pay == 0) {                                   /* payment program */
    become(2001); umask(077);
    prctl(PR_SET_DUMPABLE, 1);                      /* the normal state of a program started by a user */
    char *card = mmap(PLACE, 4096, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0);
    strcpy(card, CARD);
    int f = open(FILE_NAME, O_WRONLY | O_CREAT | O_TRUNC, 0600);
    if (f < 0 || write(f, card, 16) != 16 || write(ready[1], "k", 1) != 1) _exit(1);
    pause(); _exit(0);
  }
  if (read(ready[0], &ok, 1) != 1) return 1;
  printf("payment program: user 2001, card number at address %p\n", PLACE); fflush(stdout);
  pid_t ad = fork();
  if (ad == 0) { become(aduser); printf("advert program:  user %d, tries to read it\n", aduser); advert(pay); exit(0); }
  waitpid(ad, &st, 0);
  kill(pay, SIGKILL); waitpid(pay, NULL, 0); unlink(FILE_NAME); close(ready[0]); close(ready[1]);
  return 0;
}
int main(void) {
  printf("--- reduced kiosk OS: every program has its own user ---\n");
  if (test(2002)) return 1;
  printf("--- desktop style: both programs run as the same user ---\n");
  return test(2001);
}
