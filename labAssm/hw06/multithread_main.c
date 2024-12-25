#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <semaphore.h>

#define DATABASE_DIR "./database"
#define FILE_EXT ".dat"
#define DATABASE_SIZE 100
#define BUFFER_SIZE 10
#define PRODUCER_COUNT 10
#define CONSUMER_COUNT 10

#define PADDING_SIZE 3
#define MAX(X,Y) (X>Y)?X:Y

typedef struct {
	unsigned salary;
	unsigned bday;
	unsigned bmonth;
	unsigned byear;
	char *name;
	char *address;
	char *occupation;
	char phone[20];
} PersonalData;

PersonalData *database;
pthread_mutex_t buffer_mutex = PTHREAD_MUTEX_INITIALIZER;
sem_t buffer_full;
sem_t buffer_empty;
int file_count = 0;
int database_count = 0;
long long unsigned total_salary_per_month[12] = {0};

int numPlaces (int n) {
    int r = 1;
    if (n < 0) return 0;
    while (n > 9) {n /= 10;r++;}
    return r;
}

void printSummary() {
	long long unsigned avg_salary = 0;
	long long unsigned total_salary_per_month[12];
	memset(total_salary_per_month, 0, 12*sizeof(long long unsigned));
	const char months_name[12][4] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};
	const char *padding = "                        ";
	int spacing[12] = {0};
	int breakline_len = 50;
	int breakline_cursor = 0;
	char* breakline;
	breakline = (char*) malloc(breakline_len * sizeof(char));
	for (int i = 0; i < DATABASE_SIZE; i++) 
		total_salary_per_month[database[i].bmonth - 1] += database[i].salary;
	for (int i = 0; i < 12; i++) {
		avg_salary += total_salary_per_month[i];
		spacing[i] = MAX(numPlaces(total_salary_per_month[i]), 3);
		if (breakline_cursor+spacing[i]+5 >= breakline_len) {
			breakline_len += 50;
			breakline = realloc(breakline, breakline_len*sizeof(char));
		}
		breakline[breakline_cursor++] = '+';
		for (int c = 0; c < spacing[i]+2; c++)
			breakline[breakline_cursor++] = '-';

	}
	breakline[breakline_cursor++] = '+';
	breakline[breakline_cursor] = 0;
	avg_salary = avg_salary/12;

	// start printing
	printf("#Average Salary: %lld\n", avg_salary);
	printf("#Month histogram:\n");
	printf("%s\n", breakline);
	for (int i = 0; i < 12; i++)
		printf("| %*.*s%s ", spacing[i]-3, spacing[i]-3, padding, months_name[i]);
	printf("|\n");
	printf("%s\n", breakline);
	for (int i = 0; i < 12; i++) 
		printf("| %*lld ", spacing[i]-numPlaces(total_salary_per_month[i])+1, total_salary_per_month[i]);
	printf("|\n");
	printf("%s\n", breakline);

	// free allocations
	free(breakline);
}

PersonalData readFile(const char* folder_path, char* format, int file_no) {
	PersonalData data;
	char file_path[16];
	sprintf(file_path, "./%s/%0*d.dat", folder_path, PADDING_SIZE, file_no);
	FILE *pFile;
	pFile = fopen(file_path, "r");
	if (pFile == NULL) printf("Failed to open file %s\n", file_path);
	
	int info_progress = 0;
	int reading_done = 0;
	while (!reading_done) {
		// reading char by char until newline feed is found
		// input buffer is dynamically allocated with default size 10 and increment by 10
		int inputSize = 10;
		int inputLen = 0;
		char *input;
		input = (char*) malloc(inputSize*sizeof(char));
		char temp;
		while (temp = getc(pFile)) {
			if (inputLen == inputSize) {
				inputSize += 10;
				input = realloc(input, inputSize);
			}
			if (temp == '\n') {
				input[inputLen] = 0;
				break;
			}
			else if (temp == EOF) {
				input[inputLen] = 0;
				reading_done = 1;
				break;
			}
			else input[inputLen++] = temp;
		}
		printf("Readline:\n\t..%s..\n", input);	
		// parsing each line of input file
		char* token = strtok(input, ":");
		switch(info_progress) {
			case 0:
				if (strcmp(token, "Name") != 0) break;
				token = strtok(NULL, ":");
				data.name = (char*) malloc((inputLen-5)*sizeof(char));
				strcpy(database[i-1].name, token+1);
				info_progress++;
				break;
			case 1:
				if (strcmp(token, "Address") != 0) break;
				token = strtok(NULL, ":");
				data.address = (char*) malloc((inputLen-8)*sizeof(char));
				strcpy(database[i-1].address, token+1);
				info_progress++;
				break;
			case 2:
				if (strcmp(token, "Phone") != 0) break;
				token = strtok(NULL, ":");
				strcpy(data.phone, token+1);
				info_progress++;
				break;
			case 3:
				if (strcmp(token, "Date of birth") != 0) break;
				token = strtok(NULL, ":");
				token++; // skipping a whitespace
				data.byear = (token[0] - '0')*1000 + (token[1] - '0')*100 
							+ (token[2] - '0')*10 + (token[3] - '0');
				data.bmonth = (token[5] - '0')*10 + (token[6] - '0');
				data.bday = (token[8] - '0')*10 + (token[9] - '0');
				info_progress++;
				break;
			case 4:
				if (strcmp(token, "Occupation") != 0) break;
				token = strtok(NULL, ":");
				data.occupation = (char*) malloc((inputLen-11)*sizeof(char));
				strcpy(data.occupation, token+1);
				info_progress++;
				break;
			case 5:
				if (strcmp(token, "Salary") != 0) break;
				token = strtok(NULL, ":");
				data.salary = (unsigned) atoi(token);
				info_progress++;
				break;
			default:
				break;
		}
	}
	fclose(pFile);
	
	if (info_progress < 6) {
		fprintf(stderr, "THE INPUT DATA IS INCOMPLETE OR IN WRONG FORMAT!\n");
		return (PersonalData)NULL;
	}
	printf("Input file %d has been processed!\n", i);
	return data;
}

int readInputFiles(const char* folder_path, char* format) {
	// make this one dynamic allocation
	for (int i = 1; i <= DATABASE_SIZE; i++) {
		char file_path[16];
		sprintf(file_path, "./%s/%0*d.dat", folder_path, PADDING_SIZE, i);
		FILE *pFile;
		pFile = fopen(file_path, "r");
		if (pFile == NULL) printf("Failed to open file %s\n", file_path);
		int info_progress = 0;
		
		int reading_done = 0;
		while (!reading_done) {
			// reading char by char until newline feed is found
			// input buffer is dynamically allocated with default size 10 and increment by 10
			int inputSize = 10;
			int inputLen = 0;
			char *input;
			input = (char*) malloc(inputSize*sizeof(char));
			char temp;
			while (temp = getc(pFile)) {
				if (inputLen == inputSize) {
					inputSize += 10;
					input = realloc(input, inputSize);
				}
				if (temp == '\n') {
					input[inputLen] = 0;
					break;
				}
				else if (temp == EOF) {
					input[inputLen] = 0;
					reading_done = 1;
					break;
				}
				else input[inputLen++] = temp;
			}
//			printf("Readline:\n\t..%s..\n", input);	
			// parsing each line of input file
			char* token = strtok(input, ":");
			switch(info_progress) {
				case 0:
					if (strcmp(token, "Name") != 0) break;
					token = strtok(NULL, ":");
					database[i-1].name = (char*) malloc((inputLen-5)*sizeof(char));
					strcpy(database[i-1].name, token+1);
					info_progress++;
					break;
				case 1:
					if (strcmp(token, "Address") != 0) break;
					token = strtok(NULL, ":");
					database[i-1].address = (char*) malloc((inputLen-8)*sizeof(char));
					strcpy(database[i-1].address, token+1);
					info_progress++;
					break;
				case 2:
					if (strcmp(token, "Phone") != 0) break;
					token = strtok(NULL, ":");
					strcpy(database[i-1].phone, token+1);
					info_progress++;
					break;
				case 3:
					if (strcmp(token, "Date of birth") != 0) break;
					token = strtok(NULL, ":");
					token++; // skipping a whitespace
					database[i-1].byear = (token[0] - '0')*1000 + (token[1] - '0')*100 
								+ (token[2] - '0')*10 + (token[3] - '0');
					database[i-1].bmonth = (token[5] - '0')*10 + (token[6] - '0');
					database[i-1].bday = (token[8] - '0')*10 + (token[9] - '0');
					info_progress++;
					break;
				case 4:
					if (strcmp(token, "Occupation") != 0) break;
					token = strtok(NULL, ":");
					database[i-1].occupation = (char*) malloc((inputLen-11)*sizeof(char));
					strcpy(database[i-1].occupation, token+1);
					info_progress++;
					break;
				case 5:
					if (strcmp(token, "Salary") != 0) break;
					token = strtok(NULL, ":");
					database[i-1].salary = (unsigned) atoi(token);
					info_progress++;
					break;
				default:
					break;
			}
		}
		if (info_progress < 6) {
			fprintf(stderr, "THE INPUT DATA IS INCOMPLETE OR IN WRONG FORMAT!\n");
			return 1;
		}
		printf("Input file %d has been processed!\n", i);
		fclose(pFile);
	}
	return 0;
}

int printEntry(unsigned age, unsigned dd, unsigned mm) {
	for(int i = 0; i < DATABASE_SIZE; i++) {
		if (database[i].bmonth == mm && database[i].bday == dd &&
			database[i].byear == 2024 - age - ((database[i].bmonth == 2 && database[i].bday >=23) || (database[i].bmonth > 2))){
			printf("#Found entry:\n");
			printf("Name: %s\n", database[i].name);
			printf("Address: %s\n", database[i].address);
			printf("Phone: %s\n", database[i].phone);
			printf("Date of birth: %d-%02d-%02d\n", database[i].byear, database[i].bmonth, database[i].bday);
			printf("Occupation: %s\n", database[i].occupation);
			printf("Salary: %d\n", database[i].salary);
			return 0;
		}
	}	
	return 1;
}

void* producer(void* arguments) {
	// process the data
	PersonalData new_data = readFile(DATABASE_DIR, FILE_EXT, file_count++);

	sem_wait(&buffer_empty);
	pthread_mutex_lock(&buffer_mutex);

	// put data into the buffer array
	

	pthread_mutex_unlock(&buffer_mutex);
	sem_post(&buffer_full);
}

void* consumer(void* arguments) {
	
	sem_wait(&buffer_full);
	pthread_mutex_lock(&buffer_mutex);

	pthread_mutex_unlock(&buffer_mutex);
	sem_post(&buffer_empty);
}

int main(int argc, char *argv[]) {
	// argv inputs
	// argv[1] = n-th birthday
	// argv[2] = DD-MM (birthday)
	if (argc < 3) {
		fprintf(stderr, "ERROR: THERE IS NO ENOUGH ARGUMETNS TO PROCESS!\n");
		return 0;
	}
	unsigned n = atoi(argv[1]);
	char *bdsearch = argv[2];
	unsigned dd = (bdsearch[0] - '0')*10 + (bdsearch[1] - '0');
	unsigned mm = (bdsearch[3] - '0')*10 + (bdsearch[4] - '0');
	
	// Initializing semaphores
	sem_init(&buffer_full, 0, 0);
	sem_init(&buffer_empty, 0, BUFFER_SIZE);

	// creating multiple threads for producer-consumer scheme 
	pthread_t prod_thread[PRODUCER_COUNT];
	pthread_t cons_thread[CONSUMER_COUNT];
	DataBuffer = (PersonalData*) malloc(BUFFER_SIZE * sizeof(PersonalData));
	printf("Creating Threads...\n");
	for (int i = 0; i < PRODUCER_COUNT; i++) {
		pthread_create(&prod_thread[i], NULL, producer, NULL);
		pthread_create(&cons_thread[i], NULL, consumer, NULL);
	}



	database = (PersonalData*) malloc(DATABASE_SIZE * sizeof(PersonalData));
	if (readInputFiles(DATABASE_DIR, ".dat") != 0)
		fprintf(stderr, "ERROR: CREATING DATABASE FAILED!\n");
	if (argc == 4) {
		int i = atoi(argv[3]);
		printf("Name: %s\n", database[i].name);
		printf("Address: %s\n", database[i].address);
		printf("Phone: %s\n", database[i].phone);
		printf("Date of birth: %d-%02d-%02d\n", database[i].byear, database[i].bmonth, database[i].bday);
		printf("Occupation: %s\n", database[i].occupation);
		printf("Salary: %d\n", database[i].salary);
		printf("-----------------------------------\n");
	}

	printSummary();
	
	if (printEntry(n, dd, mm) != 0)
		fprintf(stderr, "No entries found!\n");

	free(database);
	return 0;
}
