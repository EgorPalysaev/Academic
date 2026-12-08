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

enum {namelength = 18, max_points = 50};

typedef struct {
    char name[namelength];
    double x, y;
} POINT;

POINT table[max_points];


int main(int argc, char **argv) {
    if (argc > 3 || argc == 1) {
	printf("Error: Invalid argument\n");
	printf("Enter: [./app.exe --help]\n");
	exit(1);
    }
    if (strcmp(argv[1], "--help") == 0) {
	printf("-l            List all files in directory.       [./app.exe -l <path>]\n");
	printf("-d            Delete file.                       [./app.exe -d <path/filename>]\n");
	printf("-rmdir        Delete directory.                  [./app.exe -mkdir <path/dirname>]\n");
	printf("-touch        Add file.                          [./app.exe -touch <path/filename>]\n");
	printf("-mkdir        Make directory.                    [./app.exe -mkdir <path/dirname>]\n");
	printf("-rtext        Read text file.                    [./app.exe -rtext <path/filename>]\n");
	printf("-rstruct      Read struct.                       [./app.exe -rstruct <path/filename>]\n");
	printf("-wstruct      Write struct.                      [./app.exe -wstruct <path/filename>]\n");
	printf("-astruct      Add(end) struct.                   [./app.exe -astruct <path/filename>]\n");
	printf("-pstruct      Search struct.                     [./app.exe -pwtruct <path/filename>]\n");
	printf("-cstruct      Correct struct.                    [./app.exe -cstruct <path/filename>]\n");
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

    } else if (strcmp(argv[1], "-touch") == 0 && argc == 3) {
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
	
    } else if (strcmp(argv[1], "-rtext") == 0 && argc == 3) {
	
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
    
    } else if (strcmp(argv[1], "-wstruct") == 0 && argc == 3) {
	FILE *file = fopen(argv[2], "wb");
	if (file == NULL) {
	    perror("fopen");
	    exit(1);
	}

	printf("Enter data:\n");
	size_t lenght = 0;
	char ch;

	while(lenght < max_points) {
	    sprintf(table[lenght].name, "Point %ld", lenght+1);
	    printf("x = ");
	    scanf("%lf", &table[lenght].x);
	    printf("y = ");
	    scanf("%lf", &table[lenght].y);
	    lenght++;
	    printf("Quit? y, n ");
	    while((ch = getchar()) != '\n' && ch != EOF) ;
	    if (getc(stdin) == 'y') {break;}
	}

	fwrite(&table, sizeof(POINT), lenght, file);

	fclose(file);
	exit(0);

    } else if (strcmp(argv[1], "-rstruct") == 0 && argc == 3) {
	FILE *file = fopen(argv[2], "rb");
	if (file == NULL) {
	    perror("fopen");
	    exit(1);
	}

	size_t lenght = 0;

	while(fread(&table[lenght], sizeof(POINT), 1, file) == 1) {
	    lenght++;
	}

	for(size_t i = 0; i < lenght; i++) {
	    printf("%s: (%lf, %lf)\n", table[i].name, table[i].x, table[i].y);
	}

	fclose(file);
	exit(0);

    } else if (strcmp(argv[1], "-astruct") == 0 && argc == 3) {
	FILE *file = fopen(argv[2], "ab");
	if (file == NULL) {
	    perror("fopen");
	    exit(1);
	}

	struct stat statbuf;

	if (stat(argv[2], &statbuf) != 0) {
	    perror("stat");
	    exit(1);
	}

	printf("Enter data:\n");
	size_t lenght = 0;
	char ch;

	while(lenght < max_points) {
	    sprintf(table[lenght].name, "Point %d", (int)(lenght+1+(statbuf.st_size / sizeof(POINT))));
	    printf("x = ");
	    scanf("%lf", &table[lenght].x);
	    printf("y = ");
	    scanf("%lf", &table[lenght].y);
	    lenght++;
	    printf("Quit? y, n ");
	    while((ch = getchar()) != '\n' && ch != EOF) ;
	    if (getc(stdin) == 'y') {break;}
	}

	fwrite(&table, sizeof(POINT), lenght, file);

	fclose(file);
	exit(0);

    } else if (strcmp(argv[1], "-pstruct") == 0 && argc == 3) {
	FILE *file = fopen(argv[2], "rb");
	if (file == NULL) {
	    perror("fopen");
	    exit(1);
	}
	double x, y;
	printf("x = ");
	if (scanf("%lf", &x) != 1) { fprintf(stderr, "invalid x\n"); fclose(file); exit(1); }
	printf("y = ");
	if (scanf("%lf", &y) != 1) { fprintf(stderr, "invalid y\n"); fclose(file); exit(1); }

	size_t lenght = 0;

	while(fread(&table[lenght], sizeof(POINT), 1, file) == 1) {
	    lenght++;
	}

	for(size_t i = 0; i < lenght; i++) {
	    if (table[i].x == x && table[i].y == y) {
		printf("%s: (%lf, %lf)\n", table[i].name, table[i].x, table[i].y);
	    }
	}

	fclose(file);
	exit(0);
    } else if (strcmp(argv[1], "-cstruct") == 0 && argc == 3) {
	FILE *file = fopen(argv[2], "rb+");
	if (file == NULL) { perror("fopen"); exit(1); }

	struct stat st;
	if (fstat(fileno(file), &st) != 0) { perror("fstat"); fclose(file); exit(1); }
	int count = (int)(st.st_size / (off_t)sizeof(POINT));

	int n;
	printf("Point to change (0..%d): ", count - 1);
	if (scanf("%d", &n) != 1) { fprintf(stderr, "invalid number\n"); fclose(file); exit(1); }
	if (n < 0 || n >= count) {
	    fprintf(stderr, "no record %d (file has %d)\n", n, count);
	    fclose(file);
	    exit(1);
	}

	POINT temp;
	printf("x = ");
	if (scanf("%lf", &temp.x) != 1) { fprintf(stderr, "invalid x\n"); fclose(file); exit(1); }
	printf("y = ");
	if (scanf("%lf", &temp.y) != 1) { fprintf(stderr, "invalid y\n"); fclose(file); exit(1); }
	snprintf(temp.name, sizeof temp.name, "Point %d", n+1);

	long off = (long)n * (long)sizeof(POINT);
	if (fseek(file, off, SEEK_SET) != 0) {
	    perror("fseek");
	    fclose(file);
	    exit(1);
	}
	if (fwrite(&temp, sizeof temp, 1, file) != 1) {
	    perror("fwrite");
	    fclose(file);
	    exit(1);
	}

	fclose(file);
	exit(0);
    }

    return 0;
}
