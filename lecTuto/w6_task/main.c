#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define BUFFER_SIZE 50

typedef struct {
        char name[50];
        int age;
} PersonInfo;


void deleteContact(const char * src_path, const char * temp_path, char* name) {
	FILE *src, *temp;
	src = fopen(src_path, "r");
	temp = fopen(temp_path, "w");
	char buffer[BUFFER_SIZE];
	strcat(name, "\n");
	
	int isFound = 0;
	while (fgets(buffer, BUFFER_SIZE, src) != NULL) {
		if (strcmp(buffer, name) == 0) {
			fgets(buffer, BUFFER_SIZE, src);
			isFound = 1;
		}
		else fputs(buffer, temp);
	}
	if (!isFound) printf("<<Contact not found!>>\n");
	fclose(src);
	fclose(temp);
	remove(src_path);
	rename(temp_path, src_path);
}


void printContact(const char * file_path) {
	// creating contact structure
	char myString[BUFFER_SIZE];	
	PersonInfo *Contacts;
	int contact_size = 20;
	int count = 0;
	Contacts = malloc(sizeof(PersonInfo) * contact_size);
	
	// parsing the text file
	FILE *pFile;
	pFile = fopen(file_path, "r");
	if (pFile == NULL) {
		printf("Failed to open file\n");
	}
	else {
		
		int reading_flag = 0;
		PersonInfo user;
		while(fgets(myString, BUFFER_SIZE, pFile) != NULL)  {
           		//printf("%s", myString);
			switch(reading_flag) {
				case 0:
					myString[strcspn(myString, "\n")] = 0;
					strcpy(user.name, myString);
					reading_flag = 1;
					break;
				case 1:
					user.age = atoi(myString);
					reading_flag = 0;
					Contacts[count++] = user;
					break;
			}
        	}
		fclose(pFile);
	}

	// print contacts
	for (int i=0; i < count; i ++) {
              	printf("===User %d===\n", i);
              	printf("Name: %s\n", Contacts[i].name);
              	printf("Age: %d\n", Contacts[i].age);
      	}

	free(Contacts);
}


int main() {
	const char file_path[] = "w6_contacts.txt";
	// print function
	printContact(file_path);


	// task2 - asking user to put new contacts
	while(1) {
		int inputno;
		printf("Enter 1 to add new contact\n");
	        printf("Enter 2 to view contacts\n");
		printf("Enter 3 to delete a contact by name\n");
	        printf("Enter 4 to exit\n");
	        if(scanf("%d", &inputno) != 1) return 1;
	        getchar();
	        printf("Choice: %d\n", inputno);
	        switch (inputno) {
	        	case 1:
	                        // open file again and add new contact
				FILE *pFile;
				pFile = fopen(file_path, "r+");
				if (pFile == NULL) {
					printf("Failed to open file\n");
				}
				else {
					if(fseek(pFile, 0, SEEK_END) != 0) return -1;
					//int cur_pos = ftell(pFile);
					//printf("cursor: %d\n", cur_pos);
					char name[50]; 
					int age;
					printf("Enter user's name: ");
                        		scanf("%[^\n]", name);
                        		getchar();
                        		printf("Enter age: ");
                        		scanf("%d", &age);
                        		getchar();
				       	fprintf(pFile, "%s\n%d\n", name, age);
					fclose(pFile);
				}					
				printf("New user is created.\n");
	                        break;
			case 2:
				printContact(file_path);
				break;
			case 3:
				char name[50];
				printf("Enter user's name you want to delete: ");
                        	scanf("%[^\n]", name);
                        	getchar();
				char temp_path[] = "w6_temp.txt";
				deleteContact(file_path, temp_path, name);	
				break;
			case 4:
				printf("+-----------------------+\n");
				printf("| The program is closed |\n");
				printf("| Author: Kyaw Htet Lin |\n");
				printf("+-----------------------+\n");
				return 0;
		}
	}
	return 0;
}
