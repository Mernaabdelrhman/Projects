#include <time.h>
#include <stdlib.h>
#include <limits.h>
#include <stdbool.h>
#include <stdio.h>

struct Stack
{
	int top;
	unsigned capacity;
	int *array;
};

struct Stack *createStack(unsigned capacity)
{
	struct Stack *stack = (struct Stack *)malloc(sizeof(struct Stack));
	stack->capacity = capacity;
	stack->top = -1;
	stack->array = (int *)malloc(stack->capacity * sizeof(int));
	return stack;
}

long isFull(struct Stack *stack)
{
	return stack->top == stack->capacity - 1;
}

int isEmpty(struct Stack *stack)
{
	return stack->top == -1;
}

long pop(struct Stack *stack)
{
	if (isEmpty(stack))
		return INT_MIN;
	return stack->array[stack->top--];
}

void push(struct Stack *stack, long item)
{
	if (isFull(stack))
		return;
	stack->array[++stack->top] = item;
}
int peek(struct Stack *stack)
{
	if (isEmpty(stack))
		return INT_MIN;
	return stack->array[stack->top];
}
long findMaxInRange(long array[], int length, int k , long* m)
{
	if (k < 0 || k >= length)
	{
		printf("Invalid index 'k'\n");
		return INT_MIN;
	}

	long max_value = array[length - 1]; // Start with the last element as the initial max

	for (int i = length - 1; i > k; i--)
	{
		if (array[i] > max_value)
		{
			max_value = array[i];
			*m = i;
		}
	}

	return max_value;
}
int isEmptyArray(long array[], int length)
{
	for (int i = 0; i < length; i++)
	{
		if (array[i] != 0)
		{
			return 0; // Not empty, found a non-zero element
		}
	}
	return 1; // Empty, all elements are zero
}

int main()
{
	clock_t t;
	double time_taken;
	t = clock();

	int MAX_NUM;
	scanf("%d", &MAX_NUM);
	long array[MAX_NUM];
	long arrayTemp[MAX_NUM];
	long ArrayValue[MAX_NUM];

	long K;
	scanf("%ld", &K);
	long o = K;
	for (int i = 0; i < MAX_NUM; i++)
	{
		scanf("%ld", &array[i]);
	}

	struct Stack *stack1 = createStack(MAX_NUM);
	struct Stack *TempStack = createStack(MAX_NUM);

	for (int i = MAX_NUM - 1; i >= 0; i--)
	{
		push(stack1, array[i]);
	}

	long sum1 = pop(stack1);
	K--;

	long sum2 = 0;
	long x = K;
	long l = 0;
	long top = 0;
	long TempSum = 0;
	long StackSum = 0;
	for (int i = 0; i <= K; i++)
	{
		long top = peek(stack1);

		if (top > stack1->array[x - 1] && isEmptyArray(arrayTemp, l))
		{
			sum1 += top;
			pop(stack1);
			K--;
		}
		else
		{
			arrayTemp[l] = top;
			pop(stack1);
			l++;
		}
		x--;
	}

	for (int i = 0; i < l; i++)
	{

		push(TempStack, arrayTemp[i]);
	}

	long i = l - 1;
	bool go = true;
	long j = 0;
	for (int k = 0; k < l; k++)
	{
		if (TempStack->array[i] < stack1->array[j])
		{
			i--;
			j++;
		}
		else if (TempStack->array[i] > stack1->array[j])
		{

			for (i; i >= 0; i--)
			{
				TempSum += TempStack->array[i];
				StackSum += stack1->array[j];
				j++;
				if (TempSum > StackSum)
				{
					long sum = TempSum+StackSum;
					ArrayValue[i]= sum;
				}
			}
		}
	}
	long m = 0 ;
    findMaxInRange(ArrayValue,MAX_NUM,0,&m);
	for (i; i >= 0; i--)
	{
		sum1 += TempStack->array[i];
		K--;
	}

	struct Stack *stack2 = createStack(MAX_NUM);
	while (!isEmpty(stack1))
	{
		long element = pop(stack1);
		push(stack2, element);
	}

	while (K > 0)
	{
		sum2 += pop(stack2);
		K--;
	}

	long outcome = (sum1 + sum2);

	t = clock() - t;
	time_taken = ((double)t) / CLOCKS_PER_SEC;
	printf("Maximum sum is %ld\n", outcome);

	return 0;
}