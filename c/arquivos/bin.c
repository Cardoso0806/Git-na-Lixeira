#include <stdio.h>
#include <stdlib.h>

typedef struct {
	int id;
	char name[51];
} Movie;

long get_size(const char* filepath) {
/*Função auxiliar: retorna o tamanho de um arquivo*/
	FILE* file = fopen(filepath, "r");
	if (!file) {
		return -1;
	}
	fseek(file, 0, SEEK_END);
	long sizef = ftell(file);
	fclose(file);
	return sizef;	
}

void write_array(const char* filepath, const int* v, int n) {
/*Grava o conteúdo de um vetor de inteiros em um arquivo*/
	FILE* file = fopen(filepath, "w");
	if (!file) {
		return;
	}
	fwrite(v, sizeof(int), n, file);
	fclose(file);
}

int* read_array(const char* filepath, int* n) {
/*Lê o conteúdo de um arquivo binário para um vetor de inteiros na heap*/
	long sizef = get_size(filepath);
	if (sizef < 0) {
		return NULL;
	}
	FILE* file = fopen(filepath, "r");
	if (!file) {
		*n = 0;
		return NULL;
	}

	*n = sizef/ sizeof(int);
	int* vec = malloc(sizef);

	fread(vec, sizeof(int), *n, file);
	fclose(file);
	return vec;
}

void write_all_movies(const char* filepath, const Movie* list, int n) {
/*Grava o conteúdo de um vetor de filmes em um arquivo binário*/
	FILE* file = fopen(filepath, "w");
	if (!file) {
		return;
	}
	fwrite(list, sizeof(Movie), n, file);
	fclose(file);
}

int count_movies(const char* filepath) {
/*Retorna a quantidade de registros de filmes contidos em um arquivo*/
	long sizef = get_size(filepath);
	if (sizef < 0) {
		return -1;
	}
	
	return (int)(sizef / sizeof(Movie));
}

Movie read_movie(const char* filepath, int pos) {
/*Lê um registro de filme de um arquivo na posição indicada e retorna esse registro*/
	long sizef = get_size(filepath);
	if (sizef < 0) {
		Movie Null = {0, ""};
		return Null;
	}
	FILE* file = fopen(filepath, "r");
	long offset = (long)(pos * sizeof(Movie));
	Movie filme[1]; //HACK: Não sei como usar uma variável primitiva com fread(), então utilizo um vetor de uma única posição

	fseek(file, offset, SEEK_CUR);
	fread(filme, sizeof(Movie), 1, file);
	fclose(file);

	return filme[0];
}

long find_movie(const char* filepath, int id) {
/*Retorna a posição de um registro de filme em um arquivo com base no seu ID*/
	long sizef = get_size(filepath);
	if (sizef < 0) {
		return -1;
	}
	FILE* file = fopen(filepath, "r");
	
	for (long i = 0; i < (sizef / sizeof(Movie)); i++) {
		Movie filme[1];
		long offset = i * sizeof(Movie);
		fseek(file, offset, SEEK_SET);
		fread(filme, sizeof(Movie), 1, file);
		if (filme[0].id == id) {
			fclose(file);
			return i;
		}
	}
	fclose(file);
	return -1;
}

int add_movie(const char* filepath, const Movie* movie) {
/*Adiciona um registro ao final de um arquivo de filmes.
 *A função retorna 1 (true) para sucesso ou 0 (false) em caso de erro*/
	FILE* file = fopen(filepath, "a");
	if (!file) {
		return 0;
	}
	fwrite(movie, sizeof(Movie), 1, file);
	fclose(file);
	return 1;
}

int update_movie(const char* filepath, const Movie* movie) {
/*Grava um registro em um arquivo de filmes a partir de seu ID (Movie::id),
substituindo o existente.
A função deve retornar 1 (true) para sucesso ou 0 (false), em caso de erro
ou ID inexistente.*/
	FILE* file = fopen(filepath, "r+");
	if (!file) {
		return 0;
	}
	long pos = find_movie(filepath, movie[0].id);
	if (pos < 0) {
		return 0;
	}
	fseek(file, pos * sizeof(Movie), SEEK_SET);
	fwrite(movie, sizeof(Movie), 1, file);
	fclose(file);
	return 1;
}

int delete_movie(const char* filepath, int id) {
/*Remove um registro em um arquivo de filmes, a partir de seu ID
(Movie::id), marcando-o como removido, definindo ID = -1. 
A função deve retorna 1 (true) para sucesso ou 0 (false) em caso de erro*/
	FILE* file = fopen(filepath, "r+");
	if (!file) {
		return 0;
	}
	long pos = find_movie(filepath, id);
	if (pos < 0) {
		return 0;
	}
	Movie filme[1] = {{-1, ""}};
	fseek(file, pos * sizeof(Movie), SEEK_SET);
	fwrite(filme, sizeof(Movie), 1, file);
	fclose(file);
	return 1;
}

int print_Movies(const char* filepath) {
/*Função apoio: imprime todos registros em um arquivo de filmes*/
	long sizef = get_size(filepath);
	if (sizef < 0) {
		return 0;
	}
	FILE *file = fopen(filepath, "r");
	if (!file) {
		return 0;
	}
	long sizeR = sizef / sizeof(Movie);
	Movie filme[1];
	for (int i = 0; i < sizeR; i++) {
		fseek(file, (long)(i * sizeof(Movie)), SEEK_SET);
		fread(filme, sizeof(Movie), 1, file);
		printf("%d, %s\n", (*filme).id, (*filme).name); 
	}
	fclose(file);
	return 1;
}

int insert_sorted(const char* filepath, const Movie* movie) {
/*Adiciona um registro em um registro em um arquivo de filmes, de forma ordenada crescente, a partir de seu ID (Movie::id). A função retorna 1 (true) para sucesso ou 0 (false) em caso de erro*/
	long sizef = get_size(filepath);
	if (sizef < 0) {
		return 0;
	} 
	FILE *file = fopen(filepath, "r+");
	if (!file) {
		return 0;
	}
	long sizeR = sizef / sizeof(Movie);
	Movie atual[1];

	long pos = sizeR; 
	// checa aonde o novo elemento sera adicionado
	for (int i = 0; i < (int) sizeR; i++) {
		fseek(file, i * sizeof(Movie), SEEK_SET);
		fread(&atual, sizeof(Movie), 1, file);
		if ((*atual).id > (*movie).id) {
			pos = i;
			break;
		}
	}
	
	//desloca os itens para a direita
	for (long i = sizeR - 1; i >= pos; i--) {
		fseek(file, i * sizeof(Movie), SEEK_SET);
		fread(&atual, sizeof(Movie), 1, file);
		fseek(file, (i + 1) * sizeof(Movie), SEEK_SET);
		fwrite(&atual, sizeof(Movie), 1, file);
	}

	//adiciona o novo item
	fseek(file, pos * sizeof(Movie), SEEK_SET);
	fwrite(movie, sizeof(Movie), 1, file);

	fclose(file);
	return 1;
}

int defrag(const char* filepath) {
/*Desfragmenta o arquivo, deixando todos os registros válidos de forma consecutiva, a partir do início do arquivo*/
	long sizef = get_size(filepath);
	if (sizef < 0) {
		return 0;
	} 
	FILE *file = fopen(filepath, "r+");
	if (!file) {
		return 0;
	}
	long sizeR = sizef / sizeof(Movie);
	long shifts = 0;
	Movie delete[1] = {{-1, ""}}; //Seria milhões de vezes mais inteligente definir uma macro para este segmento, mas fds também. Eu quero dormir
	Movie atual[1];
	
	for (int k = 0; k < (int)sizeR; k++) {
		long pos = sizeR; 
		// checa aonde o novo elemento sera adicionado
		for (int i = 0; i < (int) sizeR; i++) {
			fseek(file, i * sizeof(Movie), SEEK_SET);
			fread(&atual, sizeof(Movie), 1, file);
			if ((*atual).id == -1) {
				pos = i;
				shifts++;
				break;
			}
		}
		//desloca os itens para a direita
		for (long i = pos; i < sizeR ; i++) {
			fseek(file, (i+1) * sizeof(Movie), SEEK_SET);
			fread(&atual, sizeof(Movie), 1, file);
			fseek(file, i * sizeof(Movie), SEEK_SET);
			fwrite(&atual, sizeof(Movie), 1, file);
		}
	}
	for (long j = shifts; j > 0; j--) {
		fseek(file, (sizeR - j) * sizeof(Movie), SEEK_SET);
		fwrite(delete, sizeof(Movie), 1, file);
	}

	fclose(file);

	return 1;
}

int main() {
	char path[] = "./bytedata";
	/*
	int vec[] = {1,2,3,4,5,6,7,8,9,0};
	//write_array(path, vec, 10);
	*/
	/*
	int n = 0;
	int* vec = read_array(path, &n);

	for (int i = 0; i < n; i++) {
		printf("%d\n", vec[i]);
	}
	free(vec);
	*/

	char pathM[] = "./movies.bin";
	Movie list[] = {
		{1, "O homem que copiava"},
		{2, "Tropa de Elite"},
		{4, "Bingo"},
		{5, "Cidade de Deus"},
		{6, "O auto da compadecida"},
		{7, "Ainda estou aqui"},
		{8, "Bacurau"}
	};

	write_all_movies(pathM, list, 7);
	//printf("%d\n", count_movies(pathM));
	//Movie filme = read_movie(pathM, 1);
	//printf("%d\t%s\n", filme.id, filme.name);
	//printf("%ld\n", find_movie(pathM, 2));
/*
	Movie novo_filme = {8, "O agente secreto"};
	add_movie(pathM, &novo_filme);
	Movie filme = read_movie(pathM, 7);
	printf("%d\t%s\n", filme.id, filme.name);
*/
/*
	Movie upt_filme = {3, "Bingo: rei das manhãs"};
	update_movie(pathM, &upt_filme);
	Movie filme = read_movie(pathM, 2);
	printf("%d\t%s\n", filme.id, filme.name);
*/
/*
	delete_movie(pathM, 6);
	Movie filme = read_movie(pathM, 5);
	printf("%d\t%s\n", filme.id, filme.name);
*/
	Movie novo = {3, "Sanduíche"};
	insert_sorted(pathM, &novo);
	//defrag(pathM);
	print_Movies(pathM);

	return 0;
}
