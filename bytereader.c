#include <stdio.h>

int main (int argc, char *argv[]){
	if(argc < 2){
		printf("Please provide a file to read.");
		getchar();
		return 1;
	}

    FILE *file = fopen(argv[1], "rb");
    if(file == NULL) {
    	printf("Could not open file.\n");
    	getchar();
    	return 2;
	}

	int j = 1;
	size_t offset = 0;
	while(j > 0){
		unsigned char buffer[16];
		size_t bytes_read = fread(buffer, 1, 16, file);
		if(bytes_read == 0){
			j = -1;
			printf("End of file\n");
			break;
		}
		printf("%08zX: ", offset);
		for(size_t i = 0; i<bytes_read; i++){
		printf("%02X ", buffer[i]);
		}
		offset += bytes_read;
		size_t pad = 16 - bytes_read;
		if(pad > 0){
			do{
				printf("   ");
				pad -= 1;
			}while(pad > 0);
		}
		printf(" | ");
		
		for(size_t i = 0; i < bytes_read; i++){
			if(buffer[i] >= 32 && buffer[i] <= 126){
				printf("%c", buffer[i]);
			}
			else{
				printf(".");
			}
		}
		printf("|\n");
	}
	
	fclose(file);
	getchar();
	return 0;
}
