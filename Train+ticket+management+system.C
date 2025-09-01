
				   /**************** 火 车 票 务 管 理 系 统 ****************/

                        /*************** 版 本 Beta1.0 ****************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
// #include <conio.h>

void BuytheTicket();
void FindMenu();
void Find_destination(const char *destination);
void Find_origin(const char *origin);
void Find_trainnumber(int tn);
void InitializeSchedule();
void MainMenu();
void OutputTrainTime();
void PrintHead();
void RetheTicket();
void SelectMainMenu();
void TheAdministratorMenu();
int TimeCompare(int year,int month,int day,int hour,int min);
void TrainChange(int D);
void TrainDelete(int zushu);
void TrainInput(int zushu);
int TrainTimeCompare(int year1,int month1,int day1,int hour1,int min1,int year2,int month2,int day2,int hour2,int min2);
void TrainTimeSave();

/******************************************** 两个关于车次信息的结构体 */
typedef struct Time									 /* 时间(年、月、日、小时、分钟) */
{
	int year;
	int month;
	int day;
	int hour;
	int min;
}Time;
typedef struct TrainInformation					  	 /* 具体车次信息(车次、发车时间、起点、终点、行车时间、额定量、余票) */
{
	int trainnumber;
	Time time;
	char origin[30];
	char destination[30];
	double elapsedtime;
	int fixednumber;
	int remainnumber;
}TI;
/******************************************** 初始化shcedule.dat文件 */
void InitializeSchedule()
{
	FILE *fp;
	TI tr[500]={{1001,{2015,3,9,14,00},"nanjing","beijing",8.5,800,500},{1002,{2015,3,11,23,00},"nanjing","shanghai",2,800,0},
	{1003,{2015,3,25,16,00},"chengdu","nanjing",15,800,30},{1004,{2015,3,25,23,00},"nanjing","hainan",15,800,120}};
	fp=fopen("d:\\TTMSfile\\schedule.dat","wb");
	if(fp==0)
	{
		printf("file error!\n");
		exit(1);
	}
	fwrite(tr,sizeof(tr),1,fp);
	fclose(fp);
}

/******************************************** 两车时间比较 */
int TrainTimeCompare(int year1,int month1,int day1,int hour1,int min1,int year2,int month2,int day2,int hour2,int min2)
{
	int t;
	if(year1>year2)
	{
		t=1;
	}
	else if(year1<year2)
		{
			t=0;
		}
		else
		{
			if(month1>month2)
			{
				t=1;
			}
			else if(month1<month2)
				{
					t=0;
				}
				else
				{
					if(day1>day2)
					{
						t=1;
					}
					else if(day1<day2)
						{
							t=0;
						}
						else
						{
							if(hour1>hour2)
							{
								t=1;
							}
							else if(hour1<hour2)
								{
									t=0;
								}
								else
								{
									if(min1<min2)
									{
										t=0;
									}
									else
									{
										t=1;
									}
								}
						}
				}
		}
	return t;
}
/****************************************** 获取车次次数 */
int GettheTrain()
{
	FILE *fp;
	int i,j=0,p;
	TI tr[500];
	fp=fopen("d:\\TTMSfile\\schedule.dat","rb");
	if(fp==0)
	{
		printf("file error!\n");
		exit(1);
	}
	fread(&tr,sizeof(tr),1,fp);
	fclose(fp);
	for(i=0;i<500;i++)
	{
		if(tr[i].trainnumber!=0)
		{
			j+=1;
		}
	}
	p=j;
	return p;
}
/****************************************** 发车时间表排序 */
void TrainTimeSave()
{
	int i,j=0,p,k,N;
	double M;
	char strchange[20];
	FILE *fp,*fpt;
	TI tr[500];
	fp=fopen("d:\\TTMSfile\\schedule.dat","rb");
	if(fp==0)
	{
		printf("file error!\n");
		exit(1);
	}
	fread(&tr,sizeof(tr),1,fp);
	fclose(fp);
	for(i=0;i<500;i++)
	{
		if(tr[i].trainnumber!=0)
		{
			j+=1;
		}
	}
	p=j;
	for(j=0;j<p-1;j++)
	{
		for(k=p-1;k>j;k--)
		{
			if(TrainTimeCompare(tr[k].time.year,tr[k].time.month,tr[k].time.day,tr[k].time.hour,tr[k].time.min,tr[k-1].time.year,tr[k-1].time.month,tr[k-1].time.day,tr[k-1].time.hour,tr[k-1].time.min)==0)
			{
				N=tr[k-1].trainnumber;
				tr[k-1].trainnumber=tr[k].trainnumber;
				tr[k].trainnumber=N;

				N=tr[k-1].time.year;
				tr[k-1].time.year=tr[k].time.year;
				tr[k].time.year=N;

				N=tr[k-1].time.month;
				tr[k-1].time.month=tr[k].time.month;
				tr[k].time.month=N;

				N=tr[k-1].time.day;
				tr[k-1].time.day=tr[k].time.day;
				tr[k].time.day=N;

				N=tr[k-1].time.hour;
				tr[k-1].time.hour=tr[k].time.hour;
				tr[k].time.hour=N;

				N=tr[k-1].time.min;
				tr[k-1].time.min=tr[k].time.min;
				tr[k].time.min=N;

				strcpy(strchange,tr[k-1].origin);
				strcpy(tr[k-1].origin,tr[k].origin);
				strcpy(tr[k].origin,strchange);

				strcpy(strchange,tr[k-1].destination);
				strcpy(tr[k-1].destination,tr[k].destination);
				strcpy(tr[k].destination,strchange);

				M=tr[k-1].elapsedtime;
				tr[k-1].elapsedtime=tr[k].elapsedtime;
				tr[k].elapsedtime=M;

				N=tr[k-1].fixednumber;
				tr[k-1].fixednumber=tr[k].fixednumber;
				tr[k].fixednumber=N;
			}
		}
	}
	fpt=fopen("d:\\TTMSfile\\schedule.dat","wb");
	if(fpt==0)
	{
		printf("file error!\n");
		exit(1);
	}
	fwrite(tr,sizeof(tr),1,fpt);
	fclose(fpt);
}
/******************************************** 打印时刻表 */
void OutputTrainTime()
{
	int i;
	FILE *fp;
	TI tr[500];
	TrainTimeSave();
	fp=fopen("d:\\TTMSfile\\schedule.dat","rb");
	if(fp==0)
	{
		printf("file error!\n");
		exit(1);
	}
	fread(&tr,sizeof(tr),1,fp);
	fclose(fp);
	printf("车次\t发车时间\t起点\t终点  行车时间(h) 额定量 余票\n");
	for(i=0;i<500;i++)
	{
		if(tr[i].trainnumber!=0)
		{
			if(TimeCompare(tr[i].time.year,tr[i].time.month,tr[i].time.day,tr[i].time.hour,tr[i].time.min)==1)
			{

				if(tr[i].time.min!=0)
				{
					printf("%d\t%d-%d-%d %d:%d\t%s\t%s  %.1f\t  %d    %d\n",tr[i].trainnumber,tr[i].time.year,tr[i].time.month,tr[i].time.day,tr[i].time.hour,tr[i].time.min,tr[i].origin,tr[i].destination,tr[i].elapsedtime,tr[i].fixednumber,tr[i].remainnumber);
				}
				else
				{
					printf("%d\t%d-%d-%d %d:00\t%s\t%s  %.1f\t  %d    %d\n",tr[i].trainnumber,tr[i].time.year,tr[i].time.month,tr[i].time.day,tr[i].time.hour,tr[i].origin,tr[i].destination,tr[i].elapsedtime,tr[i].fixednumber,tr[i].remainnumber);
				}
			}
			else
			{
				printf("%d\t此车已出发\t%s\t%s  %.1f\t  %d    %d\n",tr[i].trainnumber,tr[i].origin,tr[i].destination,tr[i].elapsedtime,tr[i].fixednumber,tr[i].remainnumber);
			}
		}
	}
}
/******************************************** 系统时间比较 */
int TimeCompare(int year,int month,int day,int hour,int min)
{
	int t;
	time_t rawtime;
	struct tm *timeinfo;
	time (&rawtime);
	timeinfo = localtime (&rawtime);
	if((1900+timeinfo->tm_year)>year)
	{
		t=0;
	}
	else if((1900+timeinfo->tm_year)<year)
		{
			t=1;
		}
		else
		{
			if((1+timeinfo->tm_mon)>month)
			{
				t=0;
			}
			else if((1+timeinfo->tm_mon)<month)
				{
					t=1;
				}
				else
				{
					if((timeinfo->tm_mday)>day)
					{
						t=0;
					}
					else if((timeinfo->tm_mday)<day)
						{
							t=1;
						}
						else
						{
							if((timeinfo->tm_hour)>hour)
							{
								t=0;
							}
							else if((timeinfo->tm_hour)<hour)
								{
									t=1;
								}
								else
								{
									if((timeinfo->tm_min)<min)
									{
										t=1;
									}
									else
									{
										t=0;
									}
								}
						}
				}
		}
	return t;
}
/********************************************* 打印表头 */
void PrintHead()
{
	printf("车次\t发车时间\t起点\t终点  行车时间(h) 额定量 余票\n");
}
/********************************************* 主菜单页面 */
void MainMenu()
{
	printf("\n");
	printf("		     ╔═══ 1.时 刻 表 格 ═══╗\n");
	printf("	  	     ╠═══ 2.查       询 ═══╣\n");
	printf("		     ╠═══ 3.购       票 ═══╣\n");
	printf("		     ╠═══ 4.退       票 ═══╣\n");
	printf("		     ╠═══               ═══╣\n");
	printf("		     ╠═══ 9.管理员 菜单 ═══╣\n");
	printf("		     ╠═══               ═══╣\n");
	printf("		     ╚═══ 0.退       出 ═══╝\n");
}
/********************************************* 查询页面 */
void FindMenu()
{
	printf("\n");
	printf("		     ╔═══ 1.根 据 车 次 ═══╗\n");
	printf("		     ╠═══ 2.根 据 起 点 ═══╣\n");
	printf("		     ╠═══ 3.根 据 终 点 ═══╣\n");
	printf("	   	     ╠═══               ═══╣\n");
	printf("		     ╚═══ 0.返回 上一级 ═══╝\n");
}
/********************************************* 按车次查询 */
	void Find_trainnumber(int tn)
	{

		int i,K=0;
		FILE *fp;
		TI tr;
		fp=fopen("d:\\TTMSfile\\schedule.dat","rb");
		if(fp==0)
		{
			printf("file error!\n");
			exit(1);
		}
		fread(&tr,sizeof(tr),1,fp);
		PrintHead();
			for(i=0;i<500;i++)
			{
				if(tn==tr.trainnumber)
				{
					K=1;

					if(TimeCompare(tr.time.year,tr.time.month,tr.time.day,tr.time.hour,tr.time.min)==1)
					{

						if(tr.time.min!=0)
						{
							printf("%d\t%d-%d-%d %d:%d\t%s\t%s  %.1f\t  %d    %d\n",tr.trainnumber,tr.time.year,tr.time.month,tr.time.day,tr.time.hour,tr.time.min,tr.origin,tr.destination,tr.elapsedtime,tr.fixednumber,tr.remainnumber);
						}
						else
						{
							printf("%d\t%d-%d-%d %d:00\t%s\t%s  %.1f\t  %d    %d\n",tr.trainnumber,tr.time.year,tr.time.month,tr.time.day,tr.time.hour,tr.origin,tr.destination,tr.elapsedtime,tr.fixednumber,tr.remainnumber);
						}
					}
					else
					{
						printf("%d\t此车已出发\t%s\t%s  %.1f\t  %d    %d\n",tr.trainnumber,tr.origin,tr.destination,tr.elapsedtime,tr.fixednumber,tr.remainnumber);
					}
				}
				fread(&tr,sizeof(tr),1,fp);
			}
			if(K==0)
			{
				printf("输入错误或者没有该车次!\n");
			}
			fclose(fp);
	}
/********************************************** 按起点查询 */
	void Find_origin(const char *origin)
	{
		FILE *fp;
		TI tr;
		int i,K=0;
		fp=fopen("d:\\TTMSfile\\schedule.dat","rb");
		if(fp==0)
		{
			printf("file error!\n");
			exit(1);
		}
		fread(&tr,sizeof(tr),1,fp);
		PrintHead();
			for(i=0;i<500;i++)
			{
				if(strcmp(origin,tr.origin)==0)
				{
					K=1;

			    	if(TimeCompare(tr.time.year,tr.time.month,tr.time.day,tr.time.hour,tr.time.min)==1)
					{

						if(tr.time.min!=0)
						{
							printf("%d\t%d-%d-%d %d:%d\t%s\t%s  %.1f\t  %d    %d\n",tr.trainnumber,tr.time.year,tr.time.month,tr.time.day,tr.time.hour,tr.time.min,tr.origin,tr.destination,tr.elapsedtime,tr.fixednumber,tr.remainnumber);
						}
						else
						{
							printf("%d\t%d-%d-%d %d:00\t%s\t%s  %.1f\t  %d    %d\n",tr.trainnumber,tr.time.year,tr.time.month,tr.time.day,tr.time.hour,tr.origin,tr.destination,tr.elapsedtime,tr.fixednumber,tr.remainnumber);
						}
					}
					else
					{
						printf("%d\t此车已出发\t%s\t%s  %.1f\t  %d    %d\n",tr.trainnumber,tr.origin,tr.destination,tr.elapsedtime,tr.fixednumber,tr.remainnumber);
					}
				}
				fread(&tr,sizeof(tr),1,fp);
			}
			if(K==0)
			{
				printf("输入错误或者没有该车次!\n");
			}
		fclose(fp);
	}
/************************************************* 按终点查询 */
	void Find_destination(const char *destination)
	{
		int i,K=0;
		FILE *fp;
		TI tr;
		fp=fopen("d:\\TTMSfile\\schedule.dat","rb");
		if(fp==0)
		{
			printf("file error!\n");
			exit(1);
		}
		fread(&tr,sizeof(tr),1,fp);
		PrintHead();
			for(i=0;i<500;i++)
			{
				if(strcmp(destination,tr.destination)==0)
				{
					K=1;

					if(TimeCompare(tr.time.year,tr.time.month,tr.time.day,tr.time.hour,tr.time.min)==1)
					{
						if(tr.time.min!=0)
						{
							printf("%d\t%d-%d-%d %d:%d\t%s\t%s  %.1f\t  %d    %d\n",tr.trainnumber,tr.time.year,tr.time.month,tr.time.day,tr.time.hour,tr.time.min,tr.origin,tr.destination,tr.elapsedtime,tr.fixednumber,tr.remainnumber);
						}
						else
						{
							printf("%d\t%d-%d-%d %d:00\t%s\t%s  %.1f\t  %d    %d\n",tr.trainnumber,tr.time.year,tr.time.month,tr.time.day,tr.time.hour,tr.origin,tr.destination,tr.elapsedtime,tr.fixednumber,tr.remainnumber);
						}
					}
					else
					{
						printf("%d\t此车已出发\t%s\t%s  %.1f\t  %d    %d\n",tr.trainnumber,tr.origin,tr.destination,tr.elapsedtime,tr.fixednumber,tr.remainnumber);
					}
				}
				fread(&tr,sizeof(tr),1,fp);
			}
			if(K==0)
			{
				printf("输入错误或者没有该车次!\n");
			}
		fclose(fp);
	}
/************************************************** 购票 */
void BuytheTicket()
{
	FILE *fp,*fp0;
	int x,n;
	TI tr[500];
	fp=fopen("d:\\TTMSfile\\schedule.dat","rb");
	if(fp==0)
	{
		printf("file error!\n");
		exit(1);
	}
	fread(&tr,sizeof(tr),1,fp);
	fclose(fp);
		do
		{
			printf("请输入你要购买的票的序号(从上到下依次为1、2...),按0返回主菜单\n");
			scanf("%d",&x);
		}while(x<0||x>GettheTrain());
		if(x==0)
		{
			SelectMainMenu();
		}
			if((TimeCompare(tr[x-1].time.year,tr[x-1].time.month,tr[x-1].time.day,tr[x-1].time.hour,tr[x-1].time.min)==1)
				&&(tr[x-1].remainnumber>0))
			{
				tr[x-1].remainnumber-=1;
				printf("购买成功!\n");
				fp0=fopen("d:\\TTMSfile\\schedule.dat","wb");
				if(fp0==0)
				{
					printf("file error!\n");
					exit(1);
				}
				fwrite(tr,sizeof(tr),1,fp0);
				fclose(fp0);
				do
				{
					printf("			------0.返回 主菜单-------\n");
					scanf("%d",&n);
					break;
				}while(n!=0);
				if(n==0)
				{
					SelectMainMenu();
				}
			}
			else
			{
				printf("票已售完或车已出发!\n");
				do
				{
					printf("			------0.返回 主菜单-------\n");
					scanf("%d",&n);
					break;
				}while(n!=0);
				if(n==0)
				{
					SelectMainMenu();
				}
			}
}
/************************************************* 退票 */
void RetheTicket()
{
	FILE *fp,*fp0;
	int x,n;
	TI tr[500];
	fp=fopen("d:\\TTMSfile\\schedule.dat","rb");
	if(fp==0)
	{
		printf("file error!\n");
		exit(1);
	}
	fread(&tr,sizeof(tr),1,fp);
	fclose(fp);
	do
	{
		printf("请输入你要退购的票的序号(从上到下依次为1、2...),按0返回主菜单\n");
		scanf("%d",&x);
	}while(x<0||x>GettheTrain());
	if(x==0)
	{
		SelectMainMenu();
	}
			if((TimeCompare(tr[x-1].time.year,tr[x-1].time.month,tr[x-1].time.day,tr[x-1].time.hour,tr[x-1].time.min)==1)
				)
			{
				tr[x-1].remainnumber+=1;
				printf("退票成功!\n");
				fp0=fopen("d:\\TTMSfile\\schedule.dat","wb");
				if(fp0==0)
				{
					printf("file error!\n");
					exit(1);
				}
				fwrite(tr,sizeof(tr),1,fp0);
				fclose(fp0);
				do
				{
					printf("			------0.返回 主菜单-------\n");
					scanf("%d",&n);
					break;
				}while(n!=0);
				if(n==0)
				{
					SelectMainMenu();
				}
			}
			else
			{
				printf("票已售完或车已出发!\n");
				do
				{
					printf("			------0.返回 主菜单-------\n");
					scanf("%d",&n);
					break;
				}while(n!=0);
				if(n==0)
				{
					SelectMainMenu();
				}
			}
}
/************************************************* 管理员页面 */
void TheAdministratorMenu()
{
	printf("\n");
	printf("		     ╔═══ 1.增 加 车 次 ═══╗\n");
	printf("	  	     ╠═══ 2.修 改 车 次 ═══╣\n");
	printf("		     ╠═══ 3.删 除 车 次 ═══╣\n");
	printf("		     ╠═══               ═══╣\n");
	printf("		     ╠═══ 9.初始化 数据 ═══╣\n");
	printf("		     ╠═══               ═══╣\n");
	printf("		     ╚═══ 0.返回 主菜单 ═══╝\n");
}
/************************************************* 车次录入 */
void TrainInput(int zushu)
{
	int n=0,i;
	int tnum,year,month,day,hour,min,f;
	double e;
	char ori[20];
	char des[20];
	FILE *fp,*fp0;
	TI tr[500];
	fp=fopen("d:\\TTMSfile\\schedule.dat","rb");
	if(fp==0)
	{
		printf("file error!\n");
		exit(1);
	}
	fread(&tr,sizeof(tr),1,fp);
	for(n=0;n<500;n++)
	{
		if(tr[n].trainnumber==0)
		{
			break;
		}
	}
	printf("请依次输入车次号、时间(年月日时分)、起点、终点、行车时间(h)、额定量，并按回车键:\n");
	for(i=n;i<(n+zushu);i++)
	{
		scanf("%d%d%d%d%d%d%s%s%lf%d",&tnum,&year,&month,&day,&hour,&min,ori,des,&e,&f);
		tr[i].trainnumber=tnum;
		tr[i].time.year=year;
		tr[i].time.month=month;
		tr[i].time.day=day;
		tr[i].time.hour=hour;
		tr[i].time.min=min;
		strcpy(tr[i].origin,ori);
		strcpy(tr[i].destination,des);
		tr[i].elapsedtime=e;
		tr[i].fixednumber=f;
		tr[i].remainnumber=f;
	}
	fp0=fopen("d:\\TTMSfile\\schedule.dat","wb");
	if(fp0==0)
	{
		printf("file error!\n");
		exit(1);
	}
	fwrite(tr,sizeof(tr),1,fp0);
	fclose(fp);
	fclose(fp0);
}
/***************************************************** 车次删除 */
void TrainDelete(int zushu)
{
	int i,j,k;
	int tnum;
	char ori[20];
	char des[20];
	FILE *fp;
	TI tr[500];
	fp=fopen("d:\\TTMSfile\\schedule.dat","rb");
	if(fp==0)
	{
		printf("file error!\n");
		exit(1);
	}
	fread(&tr,sizeof(tr),1,fp);
	printf("请依次输入车次号、起点、终点,并按回车:\n");
	for(k=0;k<zushu;k++)
	{
		scanf("%d%s%s",&tnum,ori,des);
		for(i=0;i<500;i++)
		{
			if((tr[i].trainnumber==tnum)&&(strcmp(tr[i].origin,ori)==0)&&(strcmp(tr[i].destination,des)==0))
			{
				for(j=i;j<499;j++)
				{
					tr[j].trainnumber=tr[j+1].trainnumber;
					tr[j].time.year=tr[j+1].time.year;
					tr[j].time.month=tr[j+1].time.month;
					tr[j].time.day=tr[j+1].time.day;
					tr[j].time.hour=tr[j+1].time.hour;
					tr[j].time.min=tr[j+1].time.min;
					strcpy(tr[j].origin,tr[j+1].origin);
					strcpy(tr[j].destination,tr[j+1].destination);
					tr[j].elapsedtime=tr[j+1].elapsedtime;
					tr[j].fixednumber=tr[j+1].fixednumber;
					tr[j].remainnumber=tr[j+1].remainnumber;
					fwrite(tr,sizeof(tr),1,fp);
					fp=fopen("d:\\TTMSfile\\schedule.dat","wb");
					if(fp==0)
					{
						printf("file error!\n");
						exit(1);
					}
					fwrite(tr,sizeof(tr),1,fp);
					fclose(fp);
				}
			}
		}
	}
	fclose(fp);
}
/***************************************************** 车次修改 */
void TrainChange(int D)
{
	int a,b,c,d,g,h,j;
	double k;
	char o[20];
	char ds[20];
	FILE *fp,*fp0;
	TI tr[500];
	fp=fopen("d:\\TTMSfile\\schedule.dat","rb");
	if(fp==0)
	{
		printf("file error!\n");
		exit(1);
	}
	fread(&tr,sizeof(tr),1,fp);
	printf("请重新输入车次信息(车次号、时间(年月日时分)、起点、终点、行车时间(h)、额定量)，并按回车键:\n");
	scanf("%d%d%d%d%d%d%s%s%lf%d",&a,&b,&c,&d,&g,&h,o,ds,&k,&j);
			tr[D-1].trainnumber=a;
			tr[D-1].time.year=b;
			tr[D-1].time.month=c;
			tr[D-1].time.day=d;
			tr[D-1].time.hour=g;
			tr[D-1].time.min=h;
			strcpy(tr[D-1].origin,o);
			strcpy(tr[D-1].destination,ds);
			tr[D-1].elapsedtime=k;
			tr[D-1].fixednumber=j;
			tr[D-1].remainnumber=j;
	fp0=fopen("d:\\TTMSfile\\schedule.dat","wb");
	if(fp0==0)
	{
		printf("file error!\n");
		exit(1);
	}
	fwrite(tr,sizeof(tr),1,fp0);
		fclose(fp0);
		fclose(fp);
}
/******************************************** 具有功能的主页面选项表 */
void SelectMainMenu()
{
	int n,m,N,k,/*pass,*/zushu,D,i,pass;
	char str[20],test[20]={"0"};
	char C,password[6];
	char PASS[]="123456";
	MainMenu();
	do
	{
		printf("      请输入正确的序号:");
		scanf("%d",&N);
	}while(N!=1&&N!=2&&N!=3&&N!=4&&N!=9&&N!=0);
	if(N==1)
	{
		OutputTrainTime();
		do
		{
			printf("			------0.返回 主菜单-------\n");
			scanf("%d",&n);
			break;
		}while(n!=0);
		if(n==0)
		{
			SelectMainMenu();
		}
	}
	if(N==2)
	{
			FindMenu();
			do
			{
				printf("      请输入正确的序号:");
				scanf("%d",&n);
			}while(n!=1&&n!=2&&n!=3&&n!=0);
			if(n==1)
			{
					printf("      请输入你要查询的车次号(按0返回主菜单):");
					scanf("%d",&k);
					if(k==0)
					{
						SelectMainMenu();
					}
					else
					{
						Find_trainnumber(k);
						do
						{
							printf("			------0.返回 主菜单-------\n");
							scanf("%d",&n);
						}while(n!=0);
						if(n==0)
						{
							SelectMainMenu();
						}
					}
			}
			if(n==2)
			{
					printf("      请问你要查询从哪里出发的(按0返回主菜单):");
					scanf("%s",str);
					if(strcmp(str,test)==0)
					{
						SelectMainMenu();
					}
					else
					{
						Find_origin(str);
						do
						{
							printf("			------0.返回 主菜单-------\n");
							scanf("%d",&n);
						}while(n!=0);
						if(n==0)
						{
							SelectMainMenu();
						}
					}
			}
			if(n==3)
			{
					printf("      请问你要查询到哪里的(按0返回主菜单):");
					scanf("%s",str);
					if(strcmp(str,test)==0)
					{
						SelectMainMenu();
					}
					else
					{
						Find_destination(str);
						do
						{
							printf("			------0.返回 主菜单-------\n");
							scanf("%d",&n);
						}while(n!=0);
						if(n==0)
						{
							SelectMainMenu();
						}
					}
			}
			if(n==0)
			{
				SelectMainMenu();
			}
	}
	if(N==3)
	{
		OutputTrainTime();
		BuytheTicket();
	}
	if(N==4)
	{
		OutputTrainTime();
		RetheTicket();
	}
	if(N==9)
	{
		printf("      请输入管理员密码:");
		scanf("%d",&pass);
		/*for(i=0;i<6;i++)
		{
			password[i]=getch();
			putchar('*');
		}*/
			//if(strcmp(password,PASS)==0)
			if(pass==123456)
			{
				TheAdministratorMenu();
				do
				{
					printf("      请输入正确的序号:");
					scanf("%d",&n);
				}while(n!=1&&n!=2&&n!=3&&n!=0&&n!=9);
				if(n==1)
				{
						OutputTrainTime();
						printf("      请问你要输入几组车次信息(按0返回主菜单):");
						scanf("%d",&zushu);
						if(zushu==0)
						{
							SelectMainMenu();
						}
						else
						{
							TrainInput(zushu);
							printf("      录入成功!");
							do
							{
								printf("			------0.返回 主菜单-------\n");
								scanf("%d",&m);
							}while(m!=0);
							if(m==0)
							{
								SelectMainMenu();
							}
						}
				}
				if(n==2)
				{
						OutputTrainTime();
						do
						{
							printf("请问你要修改哪一条车次信息（从上到下依次为1、2...）,按0返回主菜单\n");
							scanf("%d",&D);
						}while(D<0||D>GettheTrain());
						if(D==0)
						{
							SelectMainMenu();
						}
						else
						{
							TrainChange(D);
							printf("      修改成功!");
							do
							{
								printf("			------0.返回 主菜单-------\n");
								scanf("%d",&m);
							}while(m!=0);
							if(m==0)
							{
								SelectMainMenu();
							}
						}
				}
				if(n==3)
				{
						OutputTrainTime();
						do
						{
							printf("请问你要删除几条信息（按0返回主菜单）\n");
							scanf("%d",&zushu);
						}while(zushu<0||zushu>GettheTrain());
						if(zushu==0)
						{
							SelectMainMenu();
						}
						else
						{
							TrainDelete(zushu);
							printf("      删除成功!");
							do
							{
								printf("			------0.返回 主菜单-------\n");
								scanf("%d",&n);
							}while(n!=0);
							if(n==0)
							{
								SelectMainMenu();
							}
						}
				}
				if(n==9)
				{
					printf("      真的要初始化车次数据?(y/n)");
					do
					{

						scanf("%c",&C);
					}while((C!='y')&&(C!='n'));
					if(C=='y')
					{
						InitializeSchedule();
						printf("      初始化成功!\n");
						do
						{
							printf("			------0.返回 主菜单-------\n");
							scanf("%d",&n);
						}while(n!=0);
						if(n==0)
						{
							SelectMainMenu();
						}
					}
					else
					{
						do
						{
							printf("			------0.返回 主菜单-------\n");
							scanf("%d",&m);
						}while(m!=0);
						if(m==0)
						{
							SelectMainMenu();
						}
					}
				}
				if(n==0)
				{
					SelectMainMenu();
				}
			}
			else
			{
				printf("     密码错误!\n");
				do
				{
					printf("			------0.返回 主菜单-------\n");
					scanf("%d",&n);
				}while(n!=0);
				if(n==0)
				{
					SelectMainMenu();
				}
			}
	}
	if(N==0)
	{
		exit(1);
	}
}
/***************************************************** 主程序 */
int main()
{
		printf("	 	----════════════════----\n");
		printf("		         火 车 票 务 管 理 系 统    \n");
		printf("	 	----════════════════----\n");
	SelectMainMenu();
}
