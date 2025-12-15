//this program generates 10 random numbers from 0 - 999, stores them in an array and prints the number of even and odd numbers in the array

#include <stdio.h>
#include <stdlib.h>



int main(void) {

	int numEven = 0; //total even integers
	int numOdd = 0; //total odd integers

	srand(time(NULL)); //seed is generated from pc clock for random numbers each run.
	int nums[10] = { rand() % 999, rand() % 999,rand() % 999, rand() % 999, rand() % 999, rand() % 999, rand() % 999, rand() % 999, rand() % 999, rand() % 999 }; //array initialized with a size of 10 storing 10 randomly generated ints from 0 - 999

	printf("Random numbers generated are:"); //prints array contents using for loop
	for (int i = 0; i < 10; i++) {
		printf("%d,", nums[i]);
	}



	//calculation
	for (int i = 0; i < 10; i++) { //iterating through the array of random numbers determining if each element is even or odd and counting them
		if (nums[i] % 2 == 0) {
			numEven += 1;
		}
		else {
			numOdd += 1;
		}
	}


	printf("\n%d numbers are even\n", numEven); //prints number of even integers
	printf("%d numbers are odd\n", numOdd); //prints number of odd integers
}