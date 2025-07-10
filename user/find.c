#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/fs.h"

void find(char* path,char* target)
{
    // 获取当前目录信息
    char buf[512],*p;
    int fd;
    struct dirent de;
    struct stat st;

    if((fd=open(path,0))<0)
    {
        fprintf(2,"find: cannot open %s\n",path); //输出到标准错误流中
        return;
    }

    if(fstat(fd,&st)<0)
    {
        fprintf(2,"find: cannot stat %s\n",path);
        close(fd); //关闭文件描述符，防止资源泄露
        return;
    }

    // 判断文件类型
    switch(st.type)
    {
        // 文件类型
        case T_FILE:
        if(strcmp(path+strlen(path)-strlen(target),target)==0)
        {
            // 匹配成功
            printf("%s\n",path);
        }
        break;
        case T_DIR: //目录类型
        {
            // 需要进行递归查找子目录
            if(strlen(path)+1+DIRSIZ+1>sizeof(buf))
            {
                // 无法进行存储
                printf("find: path too long\n");
                break;
            }
            strcpy(buf,path);
            // 对Path进行递归
            p=buf+strlen(buf);
            *p++='/';
            while(read(fd,&de,sizeof(de))==sizeof(de))
            {
                // 查找子目录的信息
                if(de.inum==0) continue; 
                memmove(p,de.name,DIRSIZ); //拼接到当前目录的下方
                p[DIRSIZ]=0; //设置字符串结束标志
                if(stat(buf,&st)<0)
                {
                    printf("find: cannot stat %s\n",buf); 
                }

                // 不进入.和..
                if(strcmp(buf+strlen(buf)-2,"/.")!=0&&strcmp(buf+strlen(buf)-3,"/..")!=0)
                {
                    find(buf,target); //递归查找
                }
            }
        }
        break;
    }
    close(fd); //关闭资源
}

int main(int argv,char** argc)
{
    if(argv<3)
    {
        exit(0); //不符合输入格式要求
    }
    char target[512];
    target[0]='/'; //预处理查找文件
    strcpy(target+1,argc[2]);
    find(argc[1],target);
    exit(0); 
}