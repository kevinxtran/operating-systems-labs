#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#define max_m 10
#define max_n 10

int n,m,resourceVector[max_m],availableVector[max_m],maxClaimsArray[max_m][max_n],allocationArray[max_m][max_n],needArray[max_m][max_n];

void detSafeSeq() 
{
	bool finish[n];
	for (int i = 0; i < n; i++) finish[n]=false;
	for (int x = 0; x < n; x++) 
	{
		for (int i = 0; i < n; i++)
		{
		if (!finish[i]) 
			{
				printf ("Checking: < ");
				for (int j = 0; j < m; j++) 
					printf ("%d ", needArray[i][j]);
					printf ("> <= < ");
				for (int j = 0; j < m; j++) 
					printf ("%d ", availableVector[j]);
					printf ("> ");
				bool process = true;
				for (int j = 0; j < m; j++)
				{
					if (needArray[i][j] > availableVector[j]) 
					{
						process = false;
						break;
					}
				}
	 		if (process) 
	 		{
				for (int j = 0; j < m; j++) 
				availableVector[j] += allocationArray[i][j];
				finish[i] = true;
				printf (":p%d safely sequenced", i);
			}
			printf ("\n");
			}
		}
	}
}

void input() 
{
	printf ("Enter number of processes: ");
	scanf ("%d", &n);
	printf ("Enter number of resources: ");
	scanf ("%d", &m);
	printf ("Enter number of units for resources (r0 to r%d): ", (m - 1));
	for (int i = 0; i < m; i++) 
	{
		scanf ("%d",&resourceVector[i]);
		availableVector[i]=resourceVector[i];
	}
	for (int i=0;i<n;i++) 
	{
		printf ("Enter maximum number of units process p%d will request for each resource (r0 to r%d): ", i, (m-1));
		for (int j=0;j<m;j++) 
		scanf ("%d", &maxClaimsArray[i][j]);
	}
	for (int i = 0;i<n;i++) 
	{
	printf ("Enter number of units each resource (r0 to r%d) allocated to process p%d: ", (m - 1), i);
		for (int j = 0; j < m; j++) 
		{
			scanf ("%d", &allocationArray[i][j]);
			availableVector[j]-=allocationArray[i][j];
			needArray[i][j] = maxClaimsArray[i][j] - allocationArray[i][j];
		}
	}
}


void display() 
{
	printf ("\nResources:\n");
	printf ("%-5s", "");
	for (int i = 0; i < m; i++) 
		printf ("r%-4d", i);
		printf ("\n%-5s", "");
	for (int i = 0; i < m; i++) 
		printf ("%-5d", resourceVector[i]);
		printf ("\n\nAvailable:\n");
		printf ("%-5s", "");
	for (int i = 0; i < m; i++) 
		printf ("r%-4d", i);
		printf ("\n%-5s", "");
	for (int i = 0; i < m; i++) 
		printf ("%-5d", availableVector[i]);
		printf ("\n\nMax claim:\n");
		printf ("%-5s", "");
	for (int i = 0; i < m; i++) 
		printf ("r%-4d", i);
		printf ("\n");
	for (int i = 0; i < n; i++) 
	{
		printf ("p%-4d", i);
		for (int j = 0; j < m; j++)
			printf ("%-5d", maxClaimsArray[i][j]);
			printf ("\n");
	}
	printf ("\n\nAllocated:\n");
	printf ("%-5s", "");
	for (int i = 0; i < m; i++) 
		printf ("r%-4d", i);
		printf ("\n");
	for (int i = 0; i < n; i++) 
	{
		printf ("p%-4d", i);
		for (int j = 0; j < m; j++)
			printf ("%-5d", allocationArray[i][j]);
			printf ("\n");
	}
	printf ("\n\nNeed:\n");
	printf ("%-5s", "");
	for (int i = 0; i < m; i++) 
		printf ("r%-4d", i);
		printf ("\n");
	for (int i = 0; i < n; i++) 
	{
		printf ("p%-4d", i);
		for (int j = 0; j < m; j++)
			printf ("%-5d", needArray[i][j]);
			printf ("\n");
	}
}

int main()
{
	int choice;
	while (true) 
	{
		printf ("\nBanker's Algorithm");
		printf ("\n---------------------\n");
		printf ("1) Enter parameters\n");
		printf ("2) Determine safe sequence\n");
		printf ("3) Quit program\n");
		printf ("Enter selection: ");
		scanf ("%d", &choice);

		if (choice == 1) 
		{
			input();
			display();
		}
		else if (choice == 2) 
		{
			detSafeSeq();
		}
		else if (choice == 3) 
		{
			printf ("\nQuitting program...\n");
			break;
		}
		else 
		{
			printf ("\nDoes not work, Please try again.\n");
		}
	}
	return 0;
}
