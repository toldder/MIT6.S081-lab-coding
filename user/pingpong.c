#include "kernel/types.h"
#include "user/user.h"
#include "kernel/stat.h"

int main(int argv,char** argc)
{
  int pp1[2],pp2[2]; 
  pipe(pp1); //父进程-》子进程的pipe管道
  pipe(pp2); //子进程-》父进程的Pipe管道
  if(fork()==0)
  {
    // 子进程
    char c;
    read(pp1[0],&c,1);
    printf("%d: received ping\n",getpid()); //接受到父进程的消息
    write(pp2[1],"!",1); //向父进程发送消息
    close(pp1[0]);
    close(pp2[1]);
  }
  else
  {
    // 父进程
    write(pp1[1],"1",1); //发送消息
    char c;
    read(pp2[0],&c,1);    
    printf("%d: received pong\n",getpid());
    wait(0); //等待子进程退出
    close(pp1[1]);
    close(pp2[0]);
  }
  exit(0);
}