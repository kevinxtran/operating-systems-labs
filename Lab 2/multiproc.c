#include <stdlib.h>
#include <sys/mman.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <stdio.h>
#include <unistd.h>

static int listofNum[]={90,81,78,95,79,72,85};
static size_t size=sizeof(listofNum)/sizeof(int);
static double *avg;
static int *min, *max;

static pid_t pid[3];

void calcAvg()
{
	int sum = 0;
	for (int x=0; x<size; x++)
	{
		sum += listofNum[x];
	}
	*avg = (double)sum/(double)size;
	exit(EXIT_SUCCESS);
}

void calcMin()
{
	*min = listofNum[0];
	for (int x=0; x<size; x++)
	{
		if (listofNum[x]<*min)
		{
			*min = listofNum[x];
		}
	}
	exit(EXIT_SUCCESS);
}

void calcMax()
{
	*max = listofNum[0];
	for (int x=0; x<size; x++)
	{
		if (listofNum[x]>*max)
		{
			*max = listofNum[x];
		}
	}
	exit(EXIT_SUCCESS);
}

typedef void (*proc_t)(void);

proc_t procs[] = {calcAvg, calcMin, calcMax};

int main()
{

	avg=(double *)mmap(NULL, sizeof(*avg), PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);
	min=(int *)mmap(NULL, sizeof(*min), PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);
	max=(int *)mmap(NULL, sizeof(*max), PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);

	for (int x=0; x<3; x++)
	{
		pid[x]=fork();
		if (pid[x]==0)
		{
			procs[x]();
		}
	}

	while (wait(NULL) > 0);
	printf("Average value = %f\n", *avg);
	printf("Minimum value = %d\n", *min);
	printf("Maximum value = %d\n", *max);
	printf("Parent pid = %d\n", getpid());
	munmap(avg, sizeof(*avg));
	munmap(min, sizeof(*min));
	munmap(max, sizeof(*max));
	return 0;
}
