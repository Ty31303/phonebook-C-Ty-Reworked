//This program formats a financial summary/invoice of the purchasing of user inputted products and discounts
#include <stdio.h>
#include <string.h>
#define SIZE 50

//calculation section: written step by step
void thousands_separator(double num, char *newNum) {

	//store floating point double with sign and 2 decimals, since we cannot include + in the printing within main as it will be a string not a number.
	sprintf(newNum, "%+.2f", num);

	size_t len = strlen(newNum); //holds length of string array
	int deci = -1; //holds index of decimal point in the string


	

	//Iterate through string newNum (now containing float with +- and 2 decimals) to find the decimal point of out float (number of digits) to then use to place decimal points

	for (size_t i = 0; i < len; i++) {
		if (newNum[i] == '.') {
			deci = i;
			break;
		}

	}

	//insert space by checking if decimal place (end of whole digits) is >4 signifying >=1000 then if true starting at the end of the string iterating backwards

	if (deci == -1) return;
	if (deci > 4) {

		for (size_t i = len; i >= deci - 3; i--) {
			newNum[i + 1] = newNum[i];
		}
		newNum[deci - 3] = ' ';
	}





}






int main(void) {
	char product[SIZE]; //user inputted product name (string)
	int quantity; //user inputted quantity of product
	double unitPrice; //user inputted price per unit of product
	double discount; //user inputted discount percentage


	printf("Enter product name: "); //prompt user inputs
	fgets(product, SIZE, stdin);
	product[strcspn(product, "\n")] = '\0'; //remove newline (causes issues with printing/formatting I found.)

	printf("Enter quantity: ");
	scanf("%d", &quantity);

	printf("Enter price per unit: ");
	scanf("%lf", &unitPrice);

	printf("Enter discount percentage: ");
	scanf("%lf", &discount);


	double totalPrice = quantity * unitPrice; //initial total with no discount
	double discountedPrice = totalPrice * (1 - discount / 100.0); //final discounted total by multiplying totalPrice by user entered discount as a decimal percentage


	//create arrays to store formatted strings after being converted and formatted (seperated thousands)
	char sepPrice[SIZE]; //thousands separated unit price
	char sepTotal[SIZE]; //thousands seperated final discounted price

	thousands_separator(discountedPrice, sepTotal); //reformat discountedPrice
	thousands_separator(unitPrice, sepPrice); //reformat unitPrice


	



	//prints left shifted 20 (Product) right shifted 5(Qty) and right shifted 10 (price total and discount)
	printf("\n-------------------------------------------------------------\n");
	printf("%-20s %5s %+10s %10s %10s", "Product", "Qty", "Price", "Total", "Discount");
	printf("\n-------------------------------------------------------------\n");
	//the same shifts with the use of variables instead, along with the adittion of forcing decimal to be present on discount #, adding a percentage symbol %%, and making the floating point number printed as .1f (1 decimal place)
	printf("%-20s %5d %10s %10s %#10.1f%%", product, quantity, sepPrice, sepTotal, discount);





}