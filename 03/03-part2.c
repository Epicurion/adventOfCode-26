#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define SIZE 141
typedef struct {
	int yx[SIZE * SIZE][2];
	int count;
} Coord;

Coord *create() {
	Coord *created = malloc(sizeof(Coord));
	created->count = 0;
	return created;
}

void append(Coord *coord, int line, int col) {
	coord->yx[coord->count][0] = line;
    coord->yx[coord->count][1] = col;	
	coord->count++;
}

bool inGrid(int vector[2], int firstPoint[2], int secondPoint[2]) {
	if (firstPoint[0] - vector[1] < 0 || secondPoint[0] - vector[1] < 0) return false;
	if (firstPoint[1] + vector[0] < 0 || secondPoint[1] + vector[0] < 0) return false;
	if (firstPoint[0] - vector[1] >= SIZE || secondPoint[0] - vector[1] >= SIZE) return false;
	if (firstPoint[1] + vector[0] >= SIZE || secondPoint[1] + vector[0] >= SIZE) return false;
	return true;
}

bool isSharp(char list[SIZE][SIZE + 2], int vector[2], int firstPoint[2], int secondPoint[2]) {
	if (list[firstPoint[0] - vector[1]][firstPoint[1] + vector[0]]== '#' && list[secondPoint[0] - vector[1]][secondPoint[1] + vector[0]] == '#') return true;
	return false;
}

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

	Coord *coord = create();
	for(int line = 0; line < SIZE; line++) {
		for(int col = 0; col < SIZE; col++) {
			if (list[line][col] == '#') {
				append(coord, line, col);
			}
		}
	}

	for(int firstPoint = 0; firstPoint < coord->count - 1; firstPoint++) {
		for(int secondPoint = firstPoint + 1; secondPoint < coord->count; secondPoint++) {
			int vector[2];
			vector[0] = coord->yx[secondPoint][0] - coord->yx[firstPoint][0];
			vector[1] = coord->yx[secondPoint][1] - coord->yx[firstPoint][1];
			 
			if(inGrid(vector, coord->yx[firstPoint], coord->yx[secondPoint]) && isSharp(list, vector, coord->yx[firstPoint], coord->yx[secondPoint])) squares++;
		}
	}

	free(coord);
	printf("%d\n", squares / 2);
}
