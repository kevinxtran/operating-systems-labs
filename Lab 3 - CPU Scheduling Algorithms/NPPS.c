#include<stdlib.h>
#include<stdio.h>

int n,totalburst_time,*arrivalTime,*burst_time,*processNumber,minimumArrivalTime,*priority;
float avgwaiting_time=0,avgtat=0;
void drawGanttChart();

int main()
{
	int i,j,temp;    
	printf("Enter the number of processes :");
	scanf("%d",&n);
	arrivalTime=(int*)malloc(sizeof(int)*n);
	burst_time=(int*)malloc(sizeof(int)*n);
	processNumber=(int*)malloc(sizeof(int)*n);
	priority=(int *)malloc(sizeof(int)*n);
	minimumArrivalTime=2147483647;
	for(i=0;i<n;i++)
	{
		processNumber[i]=i;
		printf("\nEnter the data for process number: %d\n",i);
		printf("Enter arrival time: ");
		scanf("%d",&arrivalTime[i]);
		printf("Enter burst time: ");
		scanf("%d",&burst_time[i]);
		printf("Enter priority: ");
		scanf("%d",&priority[i]);          
		totalburst_time+=burst_time[i];
		if(minimumArrivalTime>arrivalTime[i])
		minimumArrivalTime=arrivalTime[i];
	}
               
               
	for(i=0;i<n;i++)
	{
		for(j=0;j<n-i-1;j++)
		{
			if(priority[j]>priority[j+1])
			{
				temp=priority[j];
				priority[j]=priority[j+1];
				priority[j+1]=temp;
				temp=arrivalTime[j];
				arrivalTime[j]=arrivalTime[j+1];
				arrivalTime[j+1]=temp;
				temp=burst_time[j];
				burst_time[j]=burst_time[j+1];
				burst_time[j+1]=temp;
				temp=processNumber[j];
				processNumber[j]=processNumber[j+1];
				processNumber[j+1]=temp;
			}
		}
	}
               
	for(i=0;i<n;i++)
	{
		printf("P%d -> %d,%d\n",processNumber[i],arrivalTime[i],burst_time[i]);
	}
	drawGanttChart();            
}
void drawGanttChart()
{
	const int maxWidth=100;
	int scalingFactor,i,counter,temp,currentTime;
	
	printf("\nGANTT CHART");
	printf("\n***********\n");
	scalingFactor=maxWidth/totalburst_time;
	for(i=0;i<scalingFactor*totalburst_time+2+n;i++)
	{
		printf("-");
	}
	printf("\n|");
	counter=0,temp=0;
	for(i=0;i<scalingFactor*totalburst_time;i++)
	{
		if(i==burst_time[counter]*scalingFactor+temp)
		{
			counter++;
			temp=i;
			printf("|");
		}
		else if(i==(burst_time[counter]*scalingFactor)/2+temp)
		{
			printf("P%d",processNumber[counter]);
		}
		else
		{
			printf(" ");
		}
	}
	printf("|\n");
	for(i=0;i<scalingFactor*totalburst_time+2+n;i++)
	{
		printf("-");
	}
	printf("\n");
	
	counter=0;
	temp=0;
	currentTime=minimumArrivalTime;
	printf("%d",currentTime);
	for(i=0;i<scalingFactor*totalburst_time;i++)
	{
		if(i==burst_time[counter]*scalingFactor+temp)
		{                        
			temp=i;
			currentTime+=burst_time[counter];
			avgwaiting_time+=currentTime;
			counter++;
			printf("%2d",currentTime);
		}
		else
		{
		printf(" ");
		}
	}
	currentTime+=burst_time[counter];
	printf("%2d\n\n",currentTime);
	avgwaiting_time=avgwaiting_time/n;
	avgtat=avgwaiting_time+totalburst_time/n;
               
	printf("Average Waiting Time: %f\n",avgwaiting_time);
	printf("Average Turnaround Time: %f\n",avgtat);
}
