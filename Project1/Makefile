# Makefile for 2076039.c (Assembler Parser)

# 최종 실행 파일 이름
TARGET = 2076039.exe

# 소스 파일 목록
SRCS = 2076039.c

# C 컴파일러 및 옵션 설정
# -Wall: 모든 경고 표시 (권장)
# -g: 디버깅 정보 포함
# -D_CRT_SECURE_NO_WARNINGS: 소스 코드에 정의된 매크로를 컴파일러 옵션으로 전달
CC = gcc
CFLAGS = -Wall -g -D_CRT_SECURE_NO_WARNINGS

# =======================================================
# 1. 기본 목표 (make 명령 시 실행)
all: $(TARGET)

# 2. 실행 파일 생성 규칙 (링크 및 컴파일)
# 종속성: 소스 파일 목록
$(TARGET): $(SRCS)
	$(CC) $(CFLAGS) $< -o $@

# 3. 정리 규칙 (생성된 .exe 파일 삭제)
.PHONY: clean
clean:
	# Windows와의 호환성을 위해 rm -f 사용 (MinGW/Cygwin 환경)
	# 만약 파일이 생성되지 않았다면 오류를 무시합니다.
	-rm -f $(TARGET) *.o

# 기본 목표를 명시하지 않고 make 실행 시 all이 실행되도록 합니다.
.PHONY: all
