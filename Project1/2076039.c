#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main(void)
{
#define MAX_LENGTH 81


	// 파일 불러오기
	FILE* fp = fopen("input.txt", "r");

	if (fp == NULL) {
		perror("input.txt 파일이 있어야 합니다.");

		system("pause");
		return 1;
	}

	// output 파일 쓰기
	FILE* output_file = fopen("output.txt", "w");

	if (output_file == NULL) {
		perror("출력 파일 생성 실패");

		system("pause");
		return 1;
	}


	char buf[MAX_LENGTH]; // 파일의 line하나를 저장할 buffer
	const char separator[] = " \t,";

	// while 문의 한 루프는 \n를 만날때 까지. 즉, 하나의 line까지
	while (fgets(buf, MAX_LENGTH, fp) != NULL) { 
		// line 끝의 \n 제거
		buf[strcspn(buf, "\n")] = '\0';

		// 한 line 내에서 token 분리
		char *token = strtok(buf, separator);
		while (token != NULL) {
			// 토큰 내에 '가 있을 경우
			char* first_squote_addr = strchr(token, '\'');
			if (first_squote_addr != NULL) {
				char* second_squote_addr = strchr(first_squote_addr + 1, '\'');  // 두번째 '를 찾음
				if (second_squote_addr != NULL) {
					*second_squote_addr = '\0'; // 임시 변환
					char* Xnum = first_squote_addr + 1;
					if (*(first_squote_addr - 1) == 'C') {
						printf("C\n");
						fprintf(output_file, "C\n");
						printf("%s\n", Xnum);
						fprintf(output_file, "%s\n", Xnum);
					}
					else if (*(first_squote_addr - 1) == 'X') {
						//printf("X\n");
						fprintf(output_file, "X\n");
						int hex;
						(void)sscanf(Xnum, "%x", &hex); // 16진수로 변환한 값 저장
						char numbuf[30];
						sprintf(numbuf, "%d", hex);
						printf("%s\n", numbuf);
						fprintf(output_file, "%s\n", numbuf);
					}
					*second_squote_addr = '\'';
				}	
				// ' 이후에 .가 있을 경우
				char* comma_addr = strchr(token, '.');
				if (comma_addr != NULL) {
					printf(".\n");
					fprintf(output_file, ".\n");
					// . 뒤는 모두 주석으로 처리하므로 이후 토큰 확인 할 필요 없음
					break;
				}
			}
			else {
				// 토큰 내에 .이 존재할경우, .를 \0로 바꿔버리고 .을 따로 출력
				char* comma_addr = strchr(token, '.');
				if (comma_addr != NULL) {
					*comma_addr = '\0';
					// token의 내용이 비어있지 않은 경우에만 token을 출력, token이 비어있다면 .만 출력
					if (token[0] != '\0') {
						printf("%s\n", token);
						fprintf(output_file, "%s\n", token);
					}
					printf(".\n");
					fprintf(output_file, ".\n");
					// . 뒤는 모두 주석으로 처리하므로 이후 토큰 확인 할 필요 없음
					break;
				}

				printf("%s\n", token);
				fprintf(output_file, "%s\n", token);
			}

			// 토큰 내에 .이 존재할경우, .를 \0로 바꿔버리고 .을 따로 출력
			char* comma_addr = strchr(token, '.');
			if (comma_addr != NULL) {
				*comma_addr = '\0';
				if (token[0] != '\0') {
					printf("%s\n", token);
					fprintf(output_file, "%s\n", token);
				}
				printf(".\n");
				fprintf(output_file, ".\n");
				// . 뒤는 모두 주석으로 처리하므로 이후 토큰 확인 할 필요 없음
				break;
			}


			token = strtok(NULL, separator); // 이전에 멈춘 곳에서 다시 시작하라는 의미
		}
	}



	// 출력 파일 닫기
	if (output_file != NULL) {
		if (fclose(output_file) == EOF) {
			perror("출력 파일을 닫는 데 실패했습니다.");
		}
		output_file = NULL;
	}
	
	system("pause");
	return 0;
}