/* 
	tofi: a command line utility to find TODO's in source code
	todo finder...

	Compile: gcc -Werror -Wall -pedantic tofi.c -o tofi


*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


int main(int argc, char** argv){

	FILE *fd;
	int file_seek_result;
	long offset_start, offset_end;
	char *buffer;
	size_t bytes_read;
	char *start_comment, *end_comment;

	fd = fopen(argv[1], "r");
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
		fprintf(stderr, "Error while allocating enough memory!\n");
		fclose(fd);
		exit(EXIT_FAILURE);
	}

	bytes_read = fread(buffer, offset_end, sizeof(char), fd);
	if(feof(fd) && bytes_read != offset_end){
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
	/* printf("file:\n%s", buffer); */

	/* Just find comments because we find TODO's in comments only... */
	start_comment = strstr(buffer, "/*");
	end_comment = strstr(buffer, "*/");
	printf("Comment:\n");
	while((start_comment <= end_comment+1)){
		printf("%c", *(start_comment++));
	}
	
	printf("\n");

	free(buffer);
	buffer = NULL;

	exit(EXIT_SUCCESS);
}
