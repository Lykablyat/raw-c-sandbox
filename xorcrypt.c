#include <stdio.h>

int main (int argc, char *argv[]){
	if(argc < 4){
		printf("Provide input.");
		return 5;
	}
	
	FILE *input_file = fopen(argv[1], "rb");
	FILE *output_file = fopen(argv[2], "wb");
	
	if(input_file == NULL){
		printf("Cannot access input file.");
		return 1;
	}
	if(output_file == NULL){
		printf("Cannot access output file.");
		return 2;
	}
	
	size_t key_len = 0;
	while(argv[3][key_len] != '\0'){
		key_len++;
	}
	if(key_len == 0){
		printf("Empty key!");
		return 3;
	}
	
	fseek(input_file, 0, SEEK_END);
	long file_len = ftell(input_file);
	fseek(input_file, 0, SEEK_SET);
	
	unsigned char buffer[16];
	long count = 0;
	while(count < file_len){
		size_t bytes_read = fread(buffer, 1, 16, input_file);
		if(bytes_read == 0){
			break;
		}
		for(size_t i = 0; i < bytes_read; i++){
			buffer[i] ^= argv[3][(count + i) % key_len];
		}
		fwrite(buffer, 1, bytes_read, output_file);
		count+=bytes_read;
	}
	
	fclose(input_file);
	fclose(output_file);
}
