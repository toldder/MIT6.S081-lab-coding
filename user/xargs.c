#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

// 子进程执行某个程序
void run(char* program,char** args)
{
    if(fork()==0)
    {
        // 子进程
        exec(program,args);
        exit(0); 
    }
    return; //父进程返回
}

int main(int argc,char** argv)
{
    if(argc<=1) exit(0); // 不需要进行任何操作
    char buf[2048]; //读入的内存池
    char* p=buf,*last_p=buf;
    char* argsbuf[128]; //全部的参数列表，包括argv传入的和标准输入读入的
    char** args=argsbuf;
    //读取argb中的参数
    for(int i=1;i<argc;++i)
    {
        *args=argv[i];
        args++;
    }

    // 读入标准输入中的参数
    char** pa=args; 
    while(read(0,p,1)!=0) // 读入1字节数据
    {
        if(*p==' '||*p=='\n')
        {
            
            if(*p==' ') *p='\0'; //用空格分割各个参数,是字符串的结束标志

            *(pa++)=last_p;  //重新在之前的基础上拼接标准输入中的内容
            last_p=p+1; // 指向下一个数据

            if(*p=='\n')
            {
                //读入一行完成
                *pa=0;// 参数列表末尾用Null表示列表结束
                run(argv[1],argsbuf);
            }
        }
        p++; //指向下一个数据
    }
    if(pa!=args)
    {
        //最后一行不是空行
        *p='\0';
        *(pa++)=last_p;
        *pa=0;
        run(argv[1],argsbuf);
    }
    while(wait(0)!=-1){}; //循环等待所有的子进程结束
    exit(0);
}