#include <stddef.h>
#include <stdio.h>
#include <stdint.h>
#include <arpa/inet.h>

uint32_t read_file(const char* filename){
	FILE* fp = fopen(filename, "rb");
	if(fp == NULL){
		printf("%s file cannot open \n", filename);
		return 0;
	}

	uint32_t val;
	size_t read_len = fread(&val, 1, 4, fp);
	if(read_len <4){
		printf("%s file < 4 byte \n", filename);
		fclose(fp);
		return 0;
	}
	fclose(fp);
	return ntohl(val);
}

int main(int argc, char* argv[]){
	uint32_t sum=0;
	for(int i=1; i< argc; i++){
		uint32_t num = read_file(argv[i]);
		sum+=num;
	printf("%u(0x%08x)", num, num);
	if(i<argc-1){
		printf("+");
	}else{
		printf("=");
	}
}
printf("%u(0x%08x)\n", sum, sum);
return 0;
}

