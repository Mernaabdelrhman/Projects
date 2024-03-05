#include <stdio.h>
#include <time.h>
#include <stdlib.h>
/* 1st part of Assignment 1 SD */

int get_minimum_number_with_k_occurences(int arr[], int n, int k);

int main() {
	/* this is code to measure the time of your algorithm, please don't touch it */

    	clock_t t; 
	double time_taken;

    	t = clock(); 
  
	/* read here the stdin to get the values of N, a1...an and K
	 * and store them
	 *
	 * for this you can use scanf e.g. like this:
	 *
	 * int n;
	 * scanf("%d", &n);
	 */
	int outcome=0;
    int N;
	scanf("%d", &N);
	int arr[N];
	for(int i =0 ; i<N; i++)
	{
	   scanf("%d", &arr[i]);
	}
	int K;
	scanf("%d", &K);

	

	/* implement her your code e.g. like this 
	 * outcome = get_minimum_number_with_k_occurences( choose your own arguments );
	 */
	 outcome = get_minimum_number_with_k_occurences( arr, N, K );


	/* this is the (performance) test code, please don't touch it */

	t = clock() - t;
	time_taken = ((double)t)/CLOCKS_PER_SEC;
	printf("minimum number of K occurences is %d\n", outcome);
#ifdef TEST_TIME
	printf("time needed was %f seconds\n", time_taken);
#endif
	return 0;
}

int get_minimum_number_with_k_occurences(int arr[], int n, int k)
{

	int* count = (int *)calloc(n, sizeof(int)); 
    int i, min_repeated = -1;

    for (i = 0; i < n; i++) {
        count[arr[i]]++;
    }

    for (i = 0; i <= 100000; i++) {
        if (count[i] == k) {
            min_repeated = i;
            break;
        }
    }

    return min_repeated;
}