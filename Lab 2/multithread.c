#include <pthread.h>
#include <stdio.h>

double avg=0.0;
int min=0,max=0;
int size=7;

void *calcAvg(void *arg)
{
	int x=0, s=0;
	int *num;
	num = (int*)arg;

	for(x=0; x<size; x++)
	{
		s+=num[x];
	}
	avg = s/(double)size;
	return NULL;
}

void *calcMin(void *arg)
{
	int x = 0;
	int *num;
	num = (int*)arg;
	min = num[0];

	for(x=0; x<size; x++)
	{
		if(num[x]<min)  
		{
			min=num[x];
		}
	}
	return NULL;
}


void *calcMax(void *arg)
{
	int x=0;
	int *num;
	num = (int*)arg;

	max = num[0];

	for(x=0; x<size; x++)
	{
		if(num[x]>max)  
		{
			max=num[x];
		}
	}
	return NULL;
}


int main(void)
{
	pthread_t avgPath, minPath, maxPath;  
	int x = 0;
	int num[] = {90, 81, 78, 95, 79, 72, 85};
	pthread_create(&avgPath,NULL,calcAvg,num);
	pthread_create(&minPath,NULL,calcMin,num);
	pthread_create(&maxPath,NULL,calcMax,num);
	pthread_join(avgPath,NULL);
	pthread_join(minPath,NULL);
	pthread_join(maxPath,NULL);
	printf("Average value = %f \n", avg);
	printf("Minimum value = %d \n", min);
	printf("Maximum value = %d \n", max);
	return 0;
}
