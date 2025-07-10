#include "kernel/types.h"
#include "user/user.h"
#include "kernel/stat.h"

void sieve(int pLeft[2])
{
    int firstNum;
    read(pLeft[0],&firstNum,sizeof(firstNum));
    if(firstNum==-1) exit(0); //结束标志
    printf("prime %d\n",firstNum);
 
    int pright[2]; //创建右侧管道
    pipe(pright);

    if(fork()==0)
    {
        // 子进程
        close(pLeft[0]);
        close(pright[1]);
        sieve(pright);
    }else
    {
        close(pright[0]);
        //读取数据
        int buf;
        while(read(pLeft[0],&buf,sizeof(buf))&&buf!=-1)
        {
            if(buf%firstNum!=0)
            {
                write(pright[1],&buf,sizeof(buf));
            }
        }
        buf=-1;
        write(pright[1],&buf,sizeof(buf));
        close(pright[1]);
        close(pLeft[0]);
        wait(0);
        exit(0);
    }
    exit(0);
}

int main(int argv,char** argc)
{
    int pright[2];
    pipe(pright);
    if(fork()==0)
    {
        // 子进程
        close(pright[1]);
        sieve(pright);
        exit(0);
    }else
    {
        close(pright[0]);
        //生成[2,35]输入到右侧管道
        for(int i=2;i<=35;++i)
        {
            write(pright[1],&i,sizeof(i));
        }
        int buf=-1;
        write(pright[1],&buf,sizeof(buf));
        close(pright[1]);
        wait(0);
    }
    exit(0);
}