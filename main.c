/****************************************************************************
 *                                                                          *
 * File    : main.c                                                         *
 *                                                                          *
 * Purpose : Console mode (command line) program.                           *
 *                                                                          *
 * History : Date      Reason                                               *
 *           00/00/00  Created                                              *
 *                                                                          *
 ****************************************************************************/

#include <stdio.h>
#include <string.h>
#include "math.h"
#include <stdlib.h>

/****************************************************************************
 *                                                                          *
 * Function: main                                                           *
 *                                                                          *
 * Purpose : Main entry point.                                              *
 *                                                                          *
 * History : Date      Reason                                               *
 *           00/00/00  Created                                              *
 *                                                                          *
 ****************************************************************************/
#define MAX_STRING_LEN 80

unsigned int Sum(char *string1)
{
    int len = strlen(string1);
	unsigned int csum = 0;

    for (int i = 0; i < len; i++)
    {
		if (string1[i]>='0'&&string1[i]<='9')
        csum = csum + (string1[i]-'0');
    }

	return csum;
}

int GenerateRandomInt(int range_min, int range_max)
{
// Generate random numbers in the half-closed interval  
// [range_min, range_max). In other words,  
// range_min <= random number < range_max  
int genNumb = (int)((double)rand() / (RAND_MAX + 1) * (range_max - range_min)+ range_min);
return genNumb;

}


void GenerateRandNumWithSumVer(int* dest, int n, int m, int min)
{
	int csum = m;

	// Generate n random numbers
    for (int i = 0; i < n; i++)
    {

		int Maxim = csum-((n-i-1)*min);
		if (Maxim>9)  // In our case we have maxim '9' char
		Maxim = 9;

		if (i==n-1)  // if last number
		dest[i] = csum;
		else
        dest[i] = GenerateRandomInt(min, Maxim); // GenerateRandomInt(min, max)

        csum -= dest[i];
    }


}


int IsSumPosible(int n, int m, int min)
{
int calc_min_sum = min*n;
if (calc_min_sum<=m)  // if final sum less or equal then minim sum
return 1;
else
return 0;

}


int main(int argc, char *argv[])
{
	// Test value: input string "12345678"
	// sum("12345678") = 1+2+3+4+5+6+7+8 = 36
	// sum(sum("12345678")) = sum("36") = 3+6 = "9"
    printf("Chars from string should be only numbers from 0 to 9\r\n");
	char S1[MAX_STRING_LEN];
  	printf("String:\t");
  	scanf("%s",S1);
	unsigned int firstSum = Sum(S1);
	printf("firstSum = %u\r\n", firstSum);
	
	char x_str[MAX_STRING_LEN];
    sprintf(x_str, "%u", firstSum);
	unsigned int SecondSum = Sum(x_str);
	printf("SecondSum = %u\r\n", SecondSum);

	int NumberOfChars = 0;
	printf("Enter number of chars:\t");
  	scanf("%d", &NumberOfChars);


	int numbers[NumberOfChars];
	GenerateRandNumWithSumVer(numbers, NumberOfChars, SecondSum, 0);

	char dst[12];
	char buf[12];
	dst[0] = 0;
	buf[0] = 0;
	for (int i=0;i<NumberOfChars;i++)
	{
	sprintf(buf, "%d", numbers[i]); // puts string into buffer
	strcat(dst, buf);
	}

	printf("SecondSum nr. generated = %s\r\n", dst);

	int SumToGenerate = atoi(dst);
	printf("SumToGenerate = %d\r\n", SumToGenerate);

	int numbers2[9];
	// 8 = size of final string - numbers of chars
	GenerateRandNumWithSumVer(numbers2, 8, SumToGenerate, 0);

	printf("Generated sumofsum str = ");
	dst[0] = 0;
	buf[0] = 0;
	for (int i=0;i<8;i++)
	{
	printf("%d", numbers2[i]);
	sprintf(buf, "%d", numbers2[i]); // puts string into buffer
	strcat(dst, buf);
	}

	printf("\r\n");

	unsigned int firstSum2 = Sum(dst);
	sprintf(x_str, "%u", firstSum2);
	unsigned int SecondSum2 = Sum(x_str);

	if (SecondSum2!=SecondSum)
	printf("Something went wrong!!!\r\n");
	else
	printf("Second sum are equal (is OK!)\r\n");


    return 0;
}

