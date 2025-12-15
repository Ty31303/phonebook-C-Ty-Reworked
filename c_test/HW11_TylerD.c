//this program takes input for information (name age ID) of 3 studends and sorts them using bubble sort printing before and after sorted data

#include <stdio.h>
#include <string.h>
//struct containing variables name age an id
struct Student {
	char name[50]; //stores full name of student
	int age; //stores age of student
	char id[20]; //stores student ID
};


int main(void) {
	struct Student students[3]; //stores students along with info as elements
	int i;//input loop increments
	int j;
	//prompt user input
	//run 3 times for 3 students input
	for (i = 0; i < 3; i++) {
		printf("Enter student %d's name:", i + 1); //adjust i ouput based on loop

		fgets(students[i].name, sizeof(students[i].name), stdin); //store inputted name in students[i],name and remove newline
		students[i].name[strcspn(students[i].name, "\n")] = 0;

		printf("Enter student %d's age:", i + 1);
		scanf("%d", &students[i].age);

		printf("Enter student %d's id:", i + 1);
		scanf("%s", &students[i].id);

		getchar(); // clear neewline


	}

	//print data before sorting (prints each students name age and id by looping through students[] indicies)
	printf("Student details before sorting:\n\n");
	for (i = 0; i < 3; i++) {
		printf("Student %d details: \n", i + 1);
		printf("Name: %s\n", students[i].name);
		printf("Age: %d\n", students[i].age);
		printf("Id: %s\n", students[i].id);
	}

	//calculation:
	//bubble sort using temp struct as a temp instead of array or variable 
	struct Student temp;
	for (i = 0; i < 3 - 1; i++) {
		for (j = 0; j < 3 - i - 1; j++) {
			if (strcmp(students[j].name, students[j + 1].name) > 0) { //if comparison of elements is true then swap using temp (strcmp returning >1 means the first string is larger)
				temp = students[j]; //copy
				students[j] = students[j + 1];//swap
				students[j + 1] = temp;//swap
			}
		}
	}

	//print data after sorting (prints each students name age and id by looping through students[] indicies)
	printf("Student details after sorting:\n\n");
	for (i = 0; i < 3; i++) {
		printf("Student %d details: \n", i + 1);
		printf("Name: %s\n", students[i].name); 
		printf("Age: %d\n", students[i].age);
		printf("Id: %s\n", students[i].id);
	}

	
}