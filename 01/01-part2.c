#include <stdio.h>
#include <string.h>
#include <stdlib.h>


// That part is my quickSort
void swap(int *a, int *b) {
	int c = *a;
	*a = *b;
	*b = c;
}

int quickSort(int *list, int *pivot) {
	int steps = 0;
	if (list >= pivot) {
		return 0;
	}
	int *wall = list;

	for (int *pointer = list; pointer < pivot; pointer++) {
		if (*pointer <= *pivot) {
			swap(pointer, wall);
			wall++;
			steps++;
		}
	}
	swap(pivot, wall);

	steps += quickSort(list, wall - 1);
	steps += quickSort(wall + 1, pivot);
	return steps;
}

//This one sort the three targets
void aSort(int a[3][2]) {
	for(int i = 2; i > 0; i--) {
		if (a[i][1] > a[i - 1][1]) {
			swap(&a[i][1], &a[i - 1][1]);
			swap(&a[i][0], &a[i - 1][0]);
		}
	}
}


//We see the whole list and search 3 targets in a list a[value][count] and the result is calculated
int result(int *liste, int size) {
	quickSort(liste, liste + size - 1);
	int a[3][2] = {{1000, 1000}, {1000, 1000}, {1000, 1000}};
	int value = liste[0];
	int count = 1;
	for(int i = 1; i < size; i++) {
		if (liste[i] == value) {
			count++;
		} else {
			if (count < a[0][1]) {
				a[0][0] = value;
				a[0][1] = count;
				aSort(a);
			}
			count = 1;
			value = liste[i];
		}
	}
	if (count < a[0][1]) {
		a[0][0] = value;
		a[0][1] = count;
		aSort(a);
	}

	int result = a[0][0] * a[1][0] * a[2][0];
	printf("%d\n", result);
	return result;
}

//We read the .txt and make a list, next we search the result
int main() {
	FILE *f = fopen("01-list.txt", "r");
	if (f == NULL) {
    	perror("fopen");
    	return 1;
	}
	int liste[2000] = {0};

	char ligne[256];
	int i = 0;
	while(fgets(ligne, sizeof ligne, f) != NULL) {
		if (ligne[0] == '\n') continue;
		liste[i] = atoi(ligne);
		i++;
	}
	fclose(f);
	
	result(liste, i);
}
