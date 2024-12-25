#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DATABASE_DIR "./database"
#define DATABASE_SIZE 100
#define PADDING_SIZE 3
#define MAX(X,Y) (X>Y)?X:Y

typedef struct {
	unsigned salary;
	unsigned bday;
	unsigned bmonth;
	unsigned byear;
	// need to allocate dynamically
	char name[50];
	char address[100];
	char phone[20];
	char occupation[50];
} PersonalData;

PersonalData *database;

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
		printf("| %*lld ", spacing[i]-numPlaces(total_salary_per_month[i]), total_salary_per_month[i]);
	printf("|\n");
	printf("%s\n", breakline);

	// free allocations
	free(breakline);
}

int readInputFiles(const char* folder_path, char* format) {
	int SBUFFER_SIZE = 100;
	char sbuffer[SBUFFER_SIZE];
	for (int i = 1; i <= DATABASE_SIZE; i++) {
		char file_path[16];
		sprintf(file_path, "./%s/%0*d.dat", folder_path, PADDING_SIZE, i);
		FILE *pFile;
		pFile = fopen(file_path, "r");
		if (pFile == NULL) printf("Failed to open file %s\n", file_path);
		int info_progress = 0;
		while(fgets(sbuffer, SBUFFER_SIZE, pFile) != NULL) {
			sbuffer[strcspn(sbuffer, "\n")] = 0;
			char* token = strtok(sbuffer, ":");
			char key[16], value[84];
			memcpy(key, token, sizeof(key));
			token = strtok(NULL, ":");
			memcpy(value, token+1, sizeof(value));
			switch(info_progress) {
				case 0:
					if (strcmp(key, "Name") != 0) break;
					strcpy(database[i-1].name, value);
					info_progress++;
					break;
				case 1:
					if (strcmp(key, "Address") != 0) break;
					strcpy(database[i-1].address, value);
					info_progress++;
					break;
				case 2:
					if (strcmp(key, "Phone") != 0) break;
					strcpy(database[i-1].phone, value);
					info_progress++;
					break;
				case 3:
					if (strcmp(key, "Date of birth") != 0) break;
					database[i-1].byear = (value[0] - '0')*1000 + (value[1] - '0')*100 
								+ (value[2] - '0')*10 + (value[3] - '0');
					database[i-1].bmonth = (value[5] - '0')*10 + (value[6] - '0');
					database[i-1].bday = (value[8] - '0')*10 + (value[9] - '0');
					info_progress++;
					break;
				case 4:
					if (strcmp(key, "Occupation") != 0) break;
					strcpy(database[i-1].occupation, value);
					info_progress++;
					break;
				case 5:
					if (strcmp(key, "Salary") != 0) break;
					database[i-1].salary = (unsigned) atoi(value);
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
//		printf("Input file %d has been processed!\n", i);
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
		fprintf(stderr, "NO ENTRY FOUND IN THE DATABASE!\n");

	free(database);
	return 0;
}
