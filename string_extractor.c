#include <stdio.h>

int is_ascii(unsigned char test);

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
	int count = 0;
	char temp[256];
	while(j > 0){
		unsigned char buffer[16];
		size_t bytes_read = fread(buffer, 1, 16, file);
		if(bytes_read == 0){
			j = -1;
			break;
		}
		for(size_t i = 0; i<bytes_read; i++){
			if(is_ascii(buffer[i]) == 1){
				temp[count] = buffer[i];
				count++;
			}
			else{
				if(count > 3){
					for(int k = 0; k < count; k++){
						printf("%c", temp[k]);
					}
					printf("\n");
				}
				count = 0;
			}
			if(count == 255){
				for(int k = 0; k < count; k++){
					printf("%c", temp[k]);
				}
				count = 0;
			}
		}
	}
	
	if(count > 3){
		for(int k = 0; k < count; k++){
			printf("%c", temp[k]);
		}
	}
	
	fclose(file);
	printf("\nEnd of file\n");
	getchar();
	return 0;
}

int is_ascii(unsigned char test){
	if(test >= 32 && test <= 126){
		return 1;
	}
	else{
		return 0;
	}
}
