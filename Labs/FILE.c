#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>
#include <limits.h>
#include <stdint.h>
#include <time.h>
#include <langinfo.h>


int main(int argc, char **argv) {
    if (argc > 3 || argc == 1) {
	printf("Error: Invalid argument\n");
	printf("Enter: [./app.exe --help]\n");
	exit(1);
    }
    if (strcmp(argv[1], "--help") == 0) {
	printf("-l List all files in directory.  [./app.exe -l <path>]\n");
	printf("-d Delete file.                  [./app.exe -d <path/filename>]\n");
	printf("-rmdir Delete directory.         [./app.exe -mkdir <path/dirname>]\n");
	printf("-a Add file.                     [./app.exe -a <path/filename>]\n");
	printf("-mkdir Make directory.           [./app.exe -mkdir <path/dirname>]\n");
	printf("-r Open file.                    [./app.exe -r <path/filename>]\n");
	printf("-w Write file.                   [./app.exe -w <path/filename>]\n");
    } else if (strcmp(argv[1], "-l") == 0 && argc == 3) {
	DIR *dir = opendir(argv[2]);
	if (dir == NULL) {
	    perror("opendir");
	    exit(1);
	}
	char path[PATH_MAX];
	struct dirent *entry = NULL;
	FILE *file = NULL;
	struct stat statbuf;
	while ((entry = readdir(dir)) != NULL) {
	    if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) continue;
	    snprintf(path, sizeof path, "%s/%s", argv[2], entry->d_name);
	    file = fopen(path, "r"); 
	    if (file == NULL) {
		perror("fopen");
		continue;
	    }

	    if (stat(path, &statbuf) != 0) {
		perror("\nstat\n");
		fclose(file);
		continue;
	    }

	    fclose(file);
	    printf("%-30s\t[%jd].bytes\n", entry->d_name, statbuf.st_size);
	}
	closedir(dir);
	exit(0);
	
    } else if (strcmp(argv[1], "-d") == 0 && argc == 3) {
	if (remove(argv[2]) != 0) {
	    perror("remove");
	    exit(1);
	}
	printf("File was deleted\n");
	exit(0);

    } else if (strcmp(argv[1], "-a") == 0 && argc == 3) {
	FILE *file = fopen(argv[2], "a+"); 
	if (file == NULL) {
	    perror("fopen");
	    exit(1);
	}
	printf("File was created\n");
	fclose(file);
	exit(0);
	
    } else if (strcmp(argv[1], "-rmdir") == 0 && argc == 3) {
	if (rmdir(argv[2]) == 0) {
	    printf("Directory was deleted\n");
	    exit(0);
	} else {
	    perror("rmdir");
	    exit(1);
	}

    } else if (strcmp(argv[1], "-mkdir") == 0 && argc == 3) {
	if (mkdir(argv[2], 0755) == 0) {
	    printf("Directory was created\n");
	    exit(0);
	} else {
	    perror("mkdir");
	    exit(1);
	}
	
    } else if (strcmp(argv[1], "-r") == 0 && argc == 3) {
	
	struct stat statbuf;
	struct tm *tm;
	char datestring[256];

	if (stat(argv[2], &statbuf) != 0) {
	    perror("stat");
	    exit(1);
	}

	if (statbuf.st_size < 0) {
	    fprintf(stderr, "File size[%jd].bytes\n", statbuf.st_size);
	    exit(1);
	}

	FILE *file = fopen(argv[2], "r"); 
	if (file == NULL) {
	    perror("fopen");
	    exit(1);
	}

	tm = localtime(&statbuf.st_atime);
	strftime(datestring, sizeof(datestring), nl_langinfo(D_T_FMT), tm);

	printf("File size [%jd].bytes\nFile mode [%#o]\nFile last opening [%s]\n", statbuf.st_size, (unsigned)statbuf.st_mode & 077777, datestring);
	char *buffer = (char *)calloc(statbuf.st_size, sizeof(char));

	if ((size_t)statbuf.st_size != fread(buffer, 1, statbuf.st_size, file)) {
	    fclose(file);
	    free(buffer);
	    exit(1);
	}
	printf("File:\n");
	for (size_t i = 0; i < (size_t)statbuf.st_size; i++) {
	    printf("%c", buffer[i]);
	}

	printf("\n");
	fclose(file);
	free(buffer);
	exit(0);
    
    } else if (strcmp(argv[1], "-w") == 0 && argc == 3) {
	FILE *file = fopen(argv[2], "a+");
	if (file == NULL) {
	    perror("fopen");
	    exit(1);
	}

	printf("Enter data: \n");
	char ch;
	while ((ch = getchar()) != '\n' && ch != EOF) {
	    if (!fwrite(&ch, 1, 1, file)) {
		if (ferror(file)) {
		    perror("fwrite");
		    fclose(file);
		    exit(1);
		}
	    }
	}

	fclose(file);
	exit(0);

    } else {
	printf("Error: Invalid argument\n");
	printf("Enter: [./app.exe --help]\n");
	exit(1);
    }

    return 0;
}
