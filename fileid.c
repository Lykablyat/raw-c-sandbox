#include <stdio.h>

int main(int argc, char *argv[]){
	//File check
	if(argc < 2){
		printf("Please provide a file.");
		getchar();
		return 1;
	}
	
	//Open file
	FILE *file = fopen(argv[1], "rb");
	
	//Check for file availability
	if(file == NULL){
		printf("Could not open file.");
		getchar();
		return 2;
	}
	
	//Read first 8 bytes into an array and check for small files
	unsigned char header[8];	
	size_t bytes_read = fread(header, 1, 8, file);
	if(bytes_read < 8){
		printf("File too small.");
		fclose(file);
		return 3;
	}
	
	//Print out the bytes as well as the header
	printf("0x");
	for(size_t i = 0; i < bytes_read; i++){
		printf("%02X", header[i]);
	}
	printf(" | ");
	for(size_t i = 0; i < bytes_read; i++){
		printf("%c", header[i]);
	}
	printf("\n");
	
	//File type analysis and output
	printf("File type: ");
	switch(header[0]){
		case 'M':
			if(header[1] == 'Z'){
				printf("Windows PE Executable File");
			}
			else{
				printf("Unknown file type.");
			}
			break;
		case '%':
			if(header[1] == 'P' && header[2] == 'D' && header[3] == 'F'){
				printf("PDF File");
			}
			else{
				printf("Unknown file type.");
			}
			break;
		default:
			if(header[1] == 'E' && header[2] == 'L' && header[3] == 'F'){
				printf("Linux ELF File");
			}
			else if(header[1] == 'P' && header[2] == 'N' && header[3] == 'G'){
				printf("PNG File");
			}
			else{
				printf("Unknown file type.");
			}
			break;
	}
	printf("\n");
	
	//Calculate and output size
	fseek(file, 0, SEEK_END);
	long position = ftell(file);
	fseek(file, 0, SEEK_SET);
	printf("Size: %ld\n", position);
	
	
	
	//Close file and finish program
	fclose(file);
	getchar();
	return 0;
}
