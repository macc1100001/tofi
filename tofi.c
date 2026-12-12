/* 
*	tofi: a command line utility to find TODO's in source code
*	todo finder...
*
*	Compile: gcc -Wextra -Werror -Wall -pedantic -std=c99 tofi.c -o tofi
*
*
*/
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#include <ctype.h>

#include <getopt.h>

struct todo{
	int linenum;
	char *content;
	char *file;
};

int main(int argc, char** argv){

	FILE *fd;
	int file_seek_result;
	long offset_start, offset_end;
	char *buffer;
	size_t bytes_read;
	char *character;
	int i;

	int opt;

	while((opt = getopt(argc, argv, "r")) != -1){
		switch(opt){
			case 'r':
				fprintf(stderr, "Recursive...\n");
				break;
			default:
				fprintf(stderr, "Invalid option\n");
				exit(EXIT_FAILURE);

		}
	}

	if(optind >= argc){
		fprintf(stderr, "Expected filename/directory after options\n");
		exit(EXIT_FAILURE);
	}

	fd = fopen(argv[optind], "r");
	if(!fd){
		perror("popen");
		exit(EXIT_FAILURE);
	}

	offset_start = ftell(fd);	
	if(offset_start == -1){
		perror("ftell_start");
		fclose(fd);
		exit(EXIT_FAILURE);	
	}
	file_seek_result = fseek(fd, 0, SEEK_END);
	if(file_seek_result == -1){
		perror("fseek");
		fclose(fd);
		exit(EXIT_FAILURE);
	}
	offset_end = ftell(fd);
	if(offset_end == -1){
		perror("ftell_end");
		fclose(fd);
		exit(EXIT_FAILURE);
	}

	rewind(fd);

	buffer = malloc(offset_end + 1); 
	if(!buffer){
		fprintf(stderr, "Error while allocating enough memory!\n"); /* TODO: */
		fclose(fd);
		exit(EXIT_FAILURE);
	}

	bytes_read = fread(buffer, offset_end, sizeof(char), fd);
	if(feof(fd)){
		fprintf(stderr, "bytes read: %ld\n", bytes_read);
		fprintf(stderr, "offset_end: %ld\n", offset_end);
		if(!ferror(fd)){
			fprintf(stderr, "Error while reading the file\n");
			fclose(fd);
			free(buffer);
			buffer = NULL;
			exit(EXIT_FAILURE);
		}	
	}

	fclose(fd);

	buffer[offset_end] = '\0';

	i = 1;
	for(character = buffer; *(character) != '\0'; ++character){
		if(*(character) == '\n'){
			++i;
		}
		if(*(character) == '('){
			do{
				++character;
			}while(*(character) != ')');
		}
		else if((*(character) == '/') && (*(character+1) == '*')){
			printf("Line: %d\n", i);
			printf("%c", *(character++));
			printf("%c", *(character++));
			while((*(character) != '*') || (*(character+1) != '/')){
				if(*(character) == '\n')
					++i;
				printf("%c", *(character++));
			}
			printf("%c", *(character++));
			printf("%c", *(character));
			printf("\n");
		}
	}

	free(buffer);
	buffer = NULL;

	exit(EXIT_SUCCESS);
}
