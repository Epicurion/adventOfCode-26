#include <stdio.h>
#include <string.h>

#define SIZE 141

int main() {
	FILE *f = fopen("03-list.txt", "r");
	if (f == NULL) {
		perror("fopen");
		return 1;
	}

	char list[SIZE][SIZE + 2];
	char line[SIZE + 2];
	for(int i = 0; i < SIZE; i++) {
		fgets(line, sizeof line, f);
		strcpy(list[i], line);
	}
	fclose(f);
	int squares = 0;
	for(int line = 0; line < SIZE; line++) {
		//How many trees on this line and where?
		int treeI[SIZE] = {0};
		int treeCount = 0;
		for(int col = 0; col < SIZE; col++) {
			if (list[line][col] == '#') {
				treeCount++;
				treeI[treeCount] = col;
			}
		} 
		treeI[0] = treeCount;

		for(int i = 1; i < treeI[0]; i++) {
			for (int j = i + 1; j <= treeI[0]; j++) {
				int k = treeI[j] - treeI[i];
				if (line + k < SIZE && list[line + k][treeI[i]] == '#' && list[line + k][treeI[j]] == '#') {
					squares++;
				}
			}
		}
	}
	printf("%d\n", squares);
}
