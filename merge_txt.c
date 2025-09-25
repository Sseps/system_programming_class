#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>

// 확장자가 ".txt" 인지 확인
int is_txt_file(const char *filename) {
    const char *dot = strrchr(filename, '.');
    if (!dot) return 0;
    return strcmp(dot, ".txt") == 0;
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "사용법: %s <source_directory> <output_file>\n", argv[0]);
        exit(1);
    }

    const char *src_dir = argv[1];
    const char *out_file = argv[2];

    DIR *dir = opendir(src_dir);
    if (!dir) {
        perror("디렉터리 열기 실패");
        exit(1);
    }

    int out_fd = open(out_file, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (out_fd < 0) {
        perror("출력 파일 열기 실패");
        closedir(dir);
        exit(1);
    }

    struct dirent *entry;
    char filepath[1024];

    while ((entry = readdir(dir)) != NULL) {
        if (is_txt_file(entry->d_name)) {
            snprintf(filepath, sizeof(filepath), "%s/%s", src_dir, entry->d_name);
            int in_fd = open(filepath, O_RDONLY);
            if (in_fd < 0) {
                perror("원본 파일 열기 실패");
                continue;
            }

            char buf;
            ssize_t bytes_read;
            while ((bytes_read = read(in_fd, &buf, 1)) > 0) {
                if (buf != ' ') {  // 공백 제거
                    if (write(out_fd, &buf, 1) < 0) {
                        perror("쓰기 실패");
                        close(in_fd);
                        close(out_fd);
                        closedir(dir);
                        exit(1);
                    }
                }
            }

            if (bytes_read < 0) perror("읽기 실패");
            close(in_fd);
        }
    }

    closedir(dir);
    close(out_fd);

    printf("모든 .txt 파일이 %s 파일로 병합되었습니다.\n", out_file);
    return 0;
}
