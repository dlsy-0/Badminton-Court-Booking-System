#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include <string.h>

typedef struct User {
    long long int id;
    char name[20];
    long long int phone;
} ;

typedef struct court_state {
    int court;
    int hour;
    int left_tickets;
} ;

typedef struct stu_ID_struct
{
    char stu_ID_str[10];
};

typedef struct{
	int court_num;
	int book_cur_time;
	int ticket;
}book_info;

int Max(int num1, int num2) {
    if (num1 > num2) {
    return num1;
    }
    else {
    return num2;
    }
}

int main_table(){                                 //主桌面，返回选择的数值                                     *******************
    int choice=-1;
    printf("--------------------------------------------------------\n");
    printf("欢迎使用上海理工大学1100号羽毛球馆预约系统^v^\n");
    printf("请选择登陆类型：\n");
    printf("（1）师生登陆\n");
    printf("（2）体育部管理\n");
    printf("（0）退出\n");
    while (choice>3 || choice<0)
    {
        scanf("%d",&choice);
        if (choice>=0 && choice<=3)
            break;
        else
            printf("非法输入，请重新选择：\n");
    }
    return choice;
}

int stu_table(){                                                       //教师界面，返回选择的数值
    int choice=-1;
    printf("--------------------------------------------------------\n");
    printf("同学/老师，你好^v^\n");
    printf("请选择服务类型：\n");
    printf("（1）预约场地\n");
    printf("（2）取消预约\n");
    printf("（0）退出\n");
    while (choice>2 || choice<0)
    {
        scanf("%d",&choice);
        if (choice>=0 && choice<=2)
            break;
        else
            printf("非法输入，请重新选择：\n");
    }
    return choice;
}

int get_weekday() {                               //获取星期
    time_t t = time(NULL);
    struct tm tm = *localtime(&t);
    return (tm.tm_wday + 6) % 7;
}

long long int stu_login(){                        //登录系统，包括查找与验证，返回学号
    int i;
    int chance=3;
    int flag=-1;
    long long int fp_stu_ID,fp_stu_phone,input_stu_ID;
    char fp_stu_code[20];
    char fp_stu_name[20];
    char input_stu_code[20];
    printf("请输入学号：");
    FILE*fp;
    while (flag!=0)
    {
        scanf("%lld",&input_stu_ID);
        fp=fopen("stu_inf.txt","r");
        while (fscanf(fp,"%lld %s %lld %s",&fp_stu_ID,&fp_stu_name,&fp_stu_phone,&fp_stu_code)!=-1)
        {
            if(input_stu_ID==fp_stu_ID)
            {
                flag=0;
                break;
            }
        }

        if(flag==0)
            {
                fclose(fp);
                break;
            }
        else
        {
            printf("未查找到该学号，请重新输入：");
            fclose(fp);
        }
    }
    printf("请输入密码：（还剩3次机会）");
    while (chance>0)
    {
        int flag=1;
        scanf("%s",&input_stu_code);
        for (i=0;i<Max(strlen(input_stu_code),strlen(fp_stu_code));i++)
        {
            if(input_stu_code[i]!=fp_stu_code[i])
            {
                chance--;
                flag=0;
                printf("密码错误，还剩%d次机会:",chance);
                break;
            }
        }
        if(flag==1)
            {
                printf("密码正确\n");
                chance=-1;
            }


    if (chance==0)
    {
        exit(0);

    }
    }
    return input_stu_ID;
}

struct User stu_inf(long long int stu_ID){        //返回学生具体信息
    struct User p0;
    long long int fp_stu_ID,fp_stu_phone;
    char fp_stu_code[20];
    char fp_stu_name[20];
    p0.id=stu_ID;
    FILE*fp;
    fp=fopen("stu_inf.txt","r");
    while (fscanf(fp,"%lld %s %lld %s",&fp_stu_ID,&fp_stu_name,&fp_stu_phone,&fp_stu_code)!=-1)
    {
        if (stu_ID==fp_stu_ID)
        {
            int i;
            for (i=0;i<20;i++)
                p0.name[i]=fp_stu_name[i];
            p0.phone=fp_stu_phone;
        }
    }
    fclose(fp);
    return p0;
}

int get_date(){                                   //返回今日的日期
    time_t time_seconds = time(0);
    struct tm* ptm = localtime(&time_seconds);
    return ptm->tm_mday;
}

void build_file(){                                 //创建2天后的预约情况登记表，并赋予初始值
int date,weekday;
date=get_date()+2;
weekday=(get_weekday()+3)%7;
FILE *MyFile;
char CharsSaveFileName[255];
strcpy(CharsSaveFileName, "Date-");
char VaryNum[10];
sprintf(VaryNum, "%d",date);
strcat(CharsSaveFileName, VaryNum);
strcat(CharsSaveFileName, ".txt");
MyFile = fopen(CharsSaveFileName, "r");
if (MyFile==NULL)
{
MyFile = fopen(CharsSaveFileName, "w");
int i,j,k;
if (weekday==6 || weekday==7)
{
    for (i=1;i<=8;i++)
    {
        for (j=9;j<21;j++)
        {
            fprintf (MyFile,"%d\t",i);
            fprintf(MyFile,"%d\t 4\n",j);
        }
    }
}
else if (weekday==2 || weekday==4 )
{
    for (i=1;i<=8;i++)
    {
        for (j=9;j<15;j++)
        {
            fprintf (MyFile,"%d\t",i);
            fprintf(MyFile,"%d\t 0\n",j);
        }
        for (j=15;j<21;j++)
        {
            fprintf (MyFile,"%d\t",i);
            fprintf(MyFile,"%d\t 4\n",j);
        }
    }
}
else if (weekday==1 || weekday==3 || weekday==5 )
{
    for (i=1;i<=8;i++)
    {
        for (j=9;j<15;j++)
        {
            fprintf (MyFile,"%d\t",i);
            fprintf(MyFile,"%d\t 0\n",j);
        }
        for (j=15;j<17;j++)
        {
            fprintf (MyFile,"%d\t",i);
            fprintf(MyFile,"%d\t 4\n",j);
        }
        for (j=17;j<20;j++)
        {
            fprintf (MyFile,"%d\t",i);
            fprintf(MyFile,"%d\t 0\n",j);
        }
        fprintf (MyFile,"%d\t",i);
        fprintf(MyFile,"%d\t 4\n",j);
    }
}
}
fclose(MyFile);
}

void manual_court_modify(){                        //管理员修改场地信息                                         *********************
    int month,date,operation;

    time_t time_seconds = time(0);
    struct tm* ptm = localtime(&time_seconds);
    month=ptm->tm_mon;
    date=ptm->tm_mday;
    int target_date=32;
    while (target_date!=0)
    {
    printf("请输入要修改的日期(输入0则退出)：");
    int flag=-1;
    while (flag==-1)
    {
        scanf("%d",&target_date);
        if (target_date==0)
            exit(0);
        else if (((month==1 ||month==3 || month==5 || month==7 || month==8 || month==10 || month==12) && (target_date<=0 || target_date>=32)) || ((month==4 ||month==6 || month==9 || month==11) && (target_date<=0 || target_date>=31)) ||  ((month==2) && (target_date<=0 || target_date>=29)))
            {
                printf("非法日期，请重新输入：");
            }
        else if(target_date<=date)
            printf("日期已过，请重新输入：");
        else
            flag=0;
    }
    printf("需要进行的操作：(1)场馆关闭 (2)开放场馆\n");
    scanf("%d",&operation);
    FILE *MyFile;
    char CharsSaveFileName[255];
    strcpy(CharsSaveFileName, "Date-");
    char VaryNum[10];
    sprintf(VaryNum, "%d",target_date);
    strcat(CharsSaveFileName, VaryNum);
    strcat(CharsSaveFileName, ".txt");
    MyFile = fopen(CharsSaveFileName, "w");
    int i,j,k;
    for (i=1;i<=8;i++)
    {
        for (j=9;j<21;j++)
        {
            fprintf (MyFile,"%d\t",i);
            if (operation==1)
                fprintf(MyFile,"%d\t 0\n",j);
            else
                fprintf(MyFile,"%d\t 4\n",j);
        }
    }
    fclose(MyFile);
    }
}

void stu_book(long long int stu_ID){                //输入预约信息，保存至文件
    int later_date,court,hour,tickets,stu_left_tickets,fp_court,fp_hour,fp_tickets,court_flag;
    long long int fp_stu_ID,fp_stu_phone;
    struct User stu_info;
    char fp_stu_name[20];
    int date=(get_date()+later_date);;
    stu_info=stu_inf(stu_ID);

        stu_left_tickets=2;

    while (stu_left_tickets!=0)
    {
    int check_flag=0;
    while (check_flag==0)
    {
    printf("剩余%d\n",stu_left_tickets);                                     ///////checkpoint
    printf("请输入您想预约的日期：(0)今天 (1)明天 (2)后天");
    scanf("%d",&later_date);
    court_flag=print_court_info(later_date);
    if (court_flag==0)
    {
        printf("无空场(T_T)");
        break;
    }
    date=(get_date()+later_date);
    printf("请输入您想预约的场地：");
    scanf("%d",&court);
    printf("请输入您想预约的时间段(输入开始时间，如 15 代表 15:00~16:00)：");
    scanf("%d",&hour);
    printf("请输入您想使用的票数：");
    scanf("%d",&tickets);
    if(stu_left_tickets>=tickets)
        {
            stu_left_tickets=stu_left_tickets-tickets;
            check_flag=check_book(later_date,court,hour,tickets,stu_left_tickets);
        }
    else
    {
        printf("票数不足，");
    }
    if (check_flag==0)
        printf("请重新输入:\n");
    }
    int date;
    date=(get_date()+later_date);
    FILE *MyFile;
    char CharsSaveFileName[255];
    strcpy(CharsSaveFileName, "book-history-");
    char VaryNum[10];
    sprintf(VaryNum, "%d",date);
    strcat(CharsSaveFileName, VaryNum);
    strcat(CharsSaveFileName, ".txt");
    MyFile = fopen(CharsSaveFileName, "r");
    if (court_flag==1)
    {
    if (MyFile==NULL)
    {
    MyFile = fopen(CharsSaveFileName, "w");
    fprintf(MyFile,"%lld %s %lld \t %d %d %d\n",stu_info.id,stu_info.name,stu_info.phone,court,hour,tickets);
    }
    else
    {
    MyFile = fopen(CharsSaveFileName, "a");
    fprintf(MyFile,"%lld %s %lld \t %d %d %d\n",stu_info.id,stu_info.name,stu_info.phone,court,hour,tickets);
    }
    ;
    fclose(MyFile);
    rewrite_book_fp(later_date,court,hour,tickets);
    }
    }
}

int check_book(int later_date,int court,int hour,int tickets,int stu_left_tickets){     //检查输入的预约信息是否合法，“是”返回1，“否”返回0         *******************
    int fp_court,fp_hour,fp_left_tickets;
    int check_flag=1;
    int book_weekday=(get_weekday()+later_date)%7;
    if (later_date<0 || later_date>2)
        {
            check_flag=0;
            printf("【日期】");
        }
    if(court<0 || court>8)
        {
            check_flag=0;
            printf("【场地】");
        }
    if(hour<9 || hour>20)
        {
            check_flag=0;
            printf("【时间段】");
        }
    if(tickets<0 || tickets>2)
        {
            check_flag=0;
            printf("【预定次数】");
        }
    if(check_flag==0)
    {
        printf("有误，");
        stu_left_tickets=stu_left_tickets+tickets;
    }
    else
    {

        int date;
        date=(get_date()+later_date);
        FILE *MyFile;
        char CharsSaveFileName[255];
        strcpy(CharsSaveFileName, "Date-");
        char VaryNum[10];
        sprintf(VaryNum, "%d",date);
        strcat(CharsSaveFileName, VaryNum);
        strcat(CharsSaveFileName, ".txt");
        MyFile = fopen(CharsSaveFileName, "r");
        while (fscanf(MyFile,"%d %d %d",&fp_court,&fp_hour,&fp_left_tickets)!=-1)
            if (court=fp_court && hour==fp_hour)
                {
                    if(fp_left_tickets<tickets)
                {
                     check_flag=0;
                     printf("场地剩余票数不足，");
                     stu_left_tickets=stu_left_tickets+tickets;
                     break;
                }
                }

    }
    return check_flag;
}

int admin_login(){                                  //输入管理员密码，返回0或1                                  ********************
    long long int key=1234567;
    long long int input_key;
    printf("请输入密钥：");
    scanf("%lld",&input_key);
    if (input_key==key)
        return 1;
    else
        return 0;
}

int print_court_info(int later_date){               //打印球场信息，返回是否有空场
    int date=get_date()+later_date;
    int i=1;
    int flag=0;
    int court,hour,left_tickets;
    FILE *MyFile;
    char CharsSaveFileName[255];
    strcpy(CharsSaveFileName, "Date-");
    char VaryNum[10];
    sprintf(VaryNum, "%d",date);
    strcat(CharsSaveFileName, VaryNum);
    strcat(CharsSaveFileName, ".txt");
    MyFile = fopen(CharsSaveFileName, "r");
    printf("----------------------------------------------------------------------------------------------------------------\n");
    while((fscanf(MyFile,("%d %d %d"),&court,&hour,&left_tickets))!=-1)
    {
        if (left_tickets!=0)
            flag=1;
        if (((i+11)%12)==0)
        {
            printf("%d号场:",court);
            printf("%d:00：",hour);
            printf("已约%d | ",left_tickets);
        }
        else if(((i)%12)==0)
        {
            printf("%d:00：",hour);
            printf("已约%d\n",left_tickets);
        }
        else
        {
            printf("%d:00：",hour);
            printf("已约%d | ",left_tickets);
        }
        i++;
    }
    return flag;
}

void rewrite_book_fp(int later_date,int court,int hour,int tickets){             //改写场地信息文件
	int court1[100],hour1[100],tickets1[100];
	int date=get_date()+later_date;
	FILE *fp;
    char CharsSaveFileName[255];
    strcpy(CharsSaveFileName, "Date-");
    char VaryNum[10];
    sprintf(VaryNum, "%d",date);
    strcat(CharsSaveFileName, VaryNum);
    strcat(CharsSaveFileName, ".txt");
    fp = fopen(CharsSaveFileName, "r");
	int i=0;
	int n;
	while(!feof(fp))
	{
		fscanf(fp,"%d\t%d\t%d",&court1[i],&hour1[i],&tickets1[i]);
		if(court==court1[i]&&hour==hour1[i])
		{
			tickets1[i]-=tickets;
		}
		i++;
	}
	n=i-1;
	fclose(fp);
	FILE*fp0;
    char CharSaveFileName[255];
    strcpy(CharSaveFileName, "Date-");
    char varyNum[10];
    sprintf(varyNum, "%d",date);
    strcat(CharSaveFileName, varyNum);
    strcat(CharSaveFileName, ".txt");
    fp0 = fopen(CharSaveFileName, "w");
	for(i=0;i<n;i++)
	{
		fprintf(fp0,"%d\t%d\t%d\n",court1[i],hour1[i],tickets1[i]);
	}
	fclose(fp0);
}

void rewrite_cancel_fp(int later_date,int court,int hour,int tickets){             //改写场地信息文件
	int court1[100],hour1[100],tickets1[100];
	int date=get_date()+later_date;
	FILE *fp;
    char CharsSaveFileName[255];
    strcpy(CharsSaveFileName, "Date-");
    char VaryNum[10];
    sprintf(VaryNum, "%d",date);
    strcat(CharsSaveFileName, VaryNum);
    strcat(CharsSaveFileName, ".txt");
    fp = fopen(CharsSaveFileName, "r");
	int i=0;
	int n;
	while(!feof(fp))
	{
		fscanf(fp,"%d\t%d\t%d",&court1[i],&hour1[i],&tickets1[i]);
		if(court==court1[i]&&hour==hour1[i])
		{
			tickets1[i]+=tickets;
		}
		i++;
	}
	n=i-1;
	fclose(fp);
	FILE*fp0;
    char CharSaveFileName[255];
    strcpy(CharSaveFileName, "Date-");
    char varyNum[10];
    sprintf(varyNum, "%d",date);
    strcat(CharSaveFileName, varyNum);
    strcat(CharSaveFileName, ".txt");
    fp0 = fopen(CharSaveFileName, "w");
	for(i=0;i<n;i++)
	{
		fprintf(fp0,"%d\t%d\t%d\n",court1[i],hour1[i],tickets1[i]);
	}
	fclose(fp0);
}

struct stu_ID_struct lld_trans_str(long long int a)
{
        struct stu_ID_struct stu_ID_output;
        int num[10];                                              //num代表每一位上的数字
        int i=9;
        char Num[10];
        for (i=9;i>=0;i--)                                       //收集每一位数字，存入num[i]
        {
            num[i]=a%10;
            a=a-num[i];
            a=a/10;
            Num[i]=num[i]+'0';
            stu_ID_output.stu_ID_str[i]=Num[i];
        }

        return stu_ID_output;
}

book_info cancel_appointment(long long int stu_info)
{
	char stu_id[10];
	snprintf(stu_id, sizeof(stu_id), "%lld", stu_info);
	int later_date;
	printf("请输入取消预约的日期：(0)今天(1)明天(2)后天");
	scanf("%d",&later_date);
	int date=get_date()+later_date;
	int x;
	int i=0,j=0,k=0;
	int n;
	int temp[100];
	book_info stu_book_info1;
	char str[100][100];
	FILE *fp;
    char CharSaveFileName[255];
    strcpy(CharSaveFileName, "book-history-");
    char varyNum[10];
    sprintf(varyNum, "%d",date);
    strcat(CharSaveFileName, varyNum);
    strcat(CharSaveFileName, ".txt");
    fp = fopen(CharSaveFileName, "r");

	if(fp==NULL)
	printf("错误");
	else
	printf("正确");

	while(!feof(fp))
	{

		fgets(str[i],sizeof(str[i]),fp);
		for(j=0;j<10;j++)
		{
			if(str[i][j]!=stu_id[j])
			break;
		}
		if(j==10)
		{
			temp[k]=i;
			k++;
		}
		i++;
	}
	n=i-1;
	fclose(fp);
	for(i=0;i<k;i++)
	{
		printf("(%d):%s\n",i+1,str[temp[i]]);
	}
	printf("取消预约：");
	scanf("%d",&x);
	fp=fopen("book-history-12.txt","w");
	for(i=0;i<=n;i++)
	{
		if(i+1==x)
		continue;
		fputs(str[i],fp);
	}
	sscanf(str[x-1],"%*s %*s %*lld   %d %d %d",&stu_book_info1.court_num,&stu_book_info1.book_cur_time,&stu_book_info1.ticket);
	fclose(fp);
	rewrite_cancel_fp(later_date,stu_book_info1.court_num,stu_book_info1.book_cur_time,stu_book_info1.ticket);
}


int main(){
    build_file();
    int choice;
    long long int stu_ID;
    choice=main_table();
    switch(choice){
        case 1:stu_ID=stu_login();
        int flag=1;
        while (flag!=0)
        {
        switch(stu_table()){
            case 1:
            {
                stu_book(stu_ID);
                break;
            }
            case 2:
            {
                cancel_appointment(stu_ID);
                break;
            }
            case 0:flag=0;break;
        }
        }break;
        case 2:if(admin_login()==1)
        {
            manual_court_modify();break;
        }
        case 0:break;
    }

    return 0;
}
