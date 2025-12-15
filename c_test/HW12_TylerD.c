//this program reads a sales data text file, calculates and displays: Total sales, Avg sales, Lowest sales in month, and Highest sales in month
#include <stdio.h>
#include <stdlib.h>

int main(void) {

	FILE *file = fopen("sales_data.txt", "r"); //open file in read mode
	


	int sale; //a line/sale within sales_data.text
	int total = 0; //total sales current
	int count = 0; //number of sales
	int lowest; // current* lowest sale
	int highest; // current* highest sale

	fscanf(file, "%d", &sale); //initialize first value to start calculations

	total = sale;//initialize first value to start calculations
	count = 1;
	lowest = sale;
	highest = sale;
	 

	//calculations while fscanf can read an input from sales_data.txt it while iterate through each integer adding the read sale to the total, increasing the count, and comparing/swapping current highest and lowest with current iteration's sale/int. (and closing the file when done reading)
	while (fscanf(file, "%d", &sale) == 1) {
		total += sale;
		count++;
		if (sale > highest) {
			highest = sale;
		}
		if (sale < lowest) {
			lowest = sale;
		}
	}
	fclose(file);

	//calculate and declare average
	double average =  (double)total / count;

	//prints total average highest and lowest sales as doubles (average is converted during declaration and calculation)
	printf("Total sales = %.2f\n", (double)total);
	printf("Average sales = %.2f\n", average);
	printf("Highest sales = %.2f\n", (double)highest);
	printf("Lowest sales = %.2f\n", (double)lowest);




}
