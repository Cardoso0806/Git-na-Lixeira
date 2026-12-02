#include <stdio.h>
#include <stdlib.h>

struct {
	int id;
	char data[256];
	int active;
} typedef Data;

struct {
	long id;
	char name[51];
	int enable;
} typedef Item;

int* vectorize(int r, int c, int m[r][c]) {
/*Recebe o endereço de uma matriz e aloca seus elementos em um vetor na heap*/
	int* vec = malloc((r * c) * sizeof(int));
	int k = 0;
	for (int i = 0; i < r; i++) {
		for (int j = 0; j < c; j++) {
			vec[k] = m[i][j];
			k++;
		}
	} 
	return vec;
}

int create_item(char* filepath, Item *data, int size) {
	FILE* file = fopen(filepath, "w");
	if (!file) {
		return 0;
	}
	fwrite(data, sizeof(Item), size, file);
	fclose(file);
	return 1;
}

int create(char* filepath, Data *data, int size) {
	FILE* file = fopen(filepath, "w");
	if (!file) {
		return 0;
	}
	fwrite(data, sizeof(Data), size, file);
	fclose(file);
	return 1;
}	

void clear_deleted(char* filepath) {

	FILE* fileR = fopen(filepath,"r");
	if (!fileR) {
		return;
	}
	FILE* fileW = fopen("./tmpdata", "w");
	if (!fileW) {
		return;
	}
	
	fseek(fileR, 0, SEEK_END);
	long size = ftell(fileR) / sizeof(Data);
	rewind(fileR);

	Data atual;
	long k = 0;
	for (long i = 0; i < size; i++) {
		fseek(fileR,  i * sizeof(Data), SEEK_SET);
		fread(&atual, sizeof(Data), 1, fileR);
		if (atual.active != 0) {
			fseek(fileW, k * sizeof(Data),  SEEK_SET);
			fwrite(&atual, sizeof(Data), 1, fileW);
			k++;
		}
	}
	fclose(fileW);
	fclose(fileR);
	remove(filepath);
	rename("./tmpdata", filepath);
}

int* uncompress(const char* filepath, int* n) {
	FILE* file = fopen(filepath, "r");
	if (!file) {
		fclose(file);
		return NULL;
	}

	int sizeVec = 0;
	fread(&sizeVec, sizeof(int), 1, file);
	fseek(file, 1 * sizeof(int), SEEK_SET);
	fread(n, sizeof(int), 1, file);

	int* Uncompress = malloc(*n * sizeof(int));

	int atual;
	int i = 2;
	int k = 0;
	while (i < sizeVec) {
		fseek(file, i * sizeof(int), SEEK_SET);
		fread(&atual, sizeof(int), 1, file);
		if (atual >= 0) {
			Uncompress[k] = atual;
			i++;
			k++;
		}
		if (atual < 0) {
			i++;
			int times;
			int num;
			fseek(file, i * sizeof(int), SEEK_SET);
			fread(&num, sizeof(int), 1, file);
			i++;
			fseek(file, i * sizeof(int), SEEK_SET);
			fread(&times, sizeof(int), 1, file);
			for (int j = 0; j < times; j++) {
				Uncompress[k] = num;
				k++;
			}
			i++;
		}
	}
	fclose(file);
	return Uncompress;
}

Item* make_compac(int n, const Item* items) {
	Item* compac = malloc(n * sizeof(Item));
	int k = 0;
	for (int i = 0; i < n; i++) {
		if (items[i].enable == 1) {
			compac[k] = items[i];
			k++;
		}
	}
	return compac;
}

int is_present(char somechar, char* charlist) {
	for (int i = 0; charlist[i] != '\0'; i++) {
		if (charlist[i] == somechar) {
			return 1;
		}
	}
	return 0;
}

int replace_char(const char* source, const char* target, char* oldchar, char newchar) {
	FILE* fileR = fopen(source, "r");
	if (!fileR) {
		return 0;
	}
	FILE* fileW = fopen(target, "w");
	if (!fileW) {
		return 0;
	}

	char c = fgetc(fileR);
	while(c != EOF) {
		if (is_present(c, oldchar)) {
			fputc(newchar, fileW);
		} else {
			fputc(c, fileW);
		}
		c = fgetc(fileR);
	}
	return 1;
}

int main() {
	/*int m[3][4] = {
		{1,2,3,4},
		{5,6,7,8},
		{9,10,11,12}
	};
	int* vec = vectorize(3, 4, m);
	for (int i = 0; i < 12; i++) {
		printf("%d\n", vec[i]);
	}
	free(vec);*/
/*
	char* path = "./foobar";
	Data data[4] = {
		{0, "pato", 1},
		{1, "bolo", 0},
		{2, "bola", 1},
		{3, "pave", 0}
	};

	create(path, data, 4);
	printf("%ld",sizeof(Data));
	clear_deleted(path);
*/
	/*
	int vec[16] = {14, 30, 1, -1, 2, 3, -1, 3, 2, 4, -1, 6, 3, -1, 5, 12};
	FILE* file = fopen("./bytes", "w");
	fwrite(vec, sizeof(int), 16, file);
	fclose(file);*/
/*	int n = 0;
	int* vec = uncompress("./bytes", &n);
	for (int i = 0; i < n; i++){
		printf("%d\n", vec[i]);
	}
	free(vec);
*/
/*
	char path[] = "./Itens";
	Item list[5] = {
		{0,"a",1},
		{1,"b",1},
		{2,"c",0},
		{3,"d",1},
		{4,"e",0}
	};
	int n = 0;
	//create_item(path, list, 5);
	Item* compac = make_compac(5,list);
	for (int i = 0; i < 5; i++) {
		printf("%ld \n", compac[i].id);
	}

	free(compac);
*/
	replace_char("./curiosity.txt", "./new.txt", "aeiou", '_');	

	return 0;
}
