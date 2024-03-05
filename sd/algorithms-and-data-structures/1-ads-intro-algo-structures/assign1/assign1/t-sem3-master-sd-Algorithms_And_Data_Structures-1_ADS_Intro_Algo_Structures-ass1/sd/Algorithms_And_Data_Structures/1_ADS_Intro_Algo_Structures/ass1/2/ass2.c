#include <stdio.h>
#include <time.h>
/* 2nd part of Assignment 1 SD */

void selection_sort(int arr[], int n);
int find_difference(int arr[], int n, int k);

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
	 int n, k;
    scanf("%d", &n);

    int arr[n];
    for (int i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    scanf("%d", &k);

	/* implement her your code e.g. like this 
	 * outcome = get_difference_between_min_and_max_sum_of_k_elems( choose your own arguments );
	 */
     outcome = find_difference(arr, n, k);

	/* this is the (performance) test code, please don't touch it */

	t = clock() - t;
	time_taken = ((double)t)/CLOCKS_PER_SEC;
	printf("difference between minimum and maximum sum of K elements is %d\n", outcome);
#ifdef TEST_TIME
	printf("time needed was %f seconds\n", time_taken);
#endif
	return 0;
}
void selection_sort(int arr[], int n)
 {
    int i, j, min_index, temp;
    for (i = 0; i < n - 1; i++) {
        min_index = i;
        for (j = i + 1; j < n; j++) {
            if (arr[j] < arr[min_index]) 
            {
                min_index = j;
            }
        }
        temp = arr[i];
        arr[i] = arr[min_index];
        arr[min_index] = temp;
    }
}
int find_difference(int arr[], int n, int k) 
{
    selection_sort(arr, n);

    int min_sum = 0, max_sum = 0;

    for (int i = 0; i < k; i++) {
        min_sum += arr[i];
    }

    for (int i = n - 1; i >= n - k; i--) {
        max_sum += arr[i];
    }

    return max_sum - min_sum;
}