#include <stdio.h>
#include <stdlib.h>
#include <string.h>


typedef struct {
        char name[50];
        int age;
} PersonInfo;


int main() {
	FILE *pFile;
	char myString[50];	
	// creating contact structure
	PersonInfo *Contacts;
	int contact_size = 20;
	int count = 0;
	Contacts = malloc(sizeof(PersonInfo) * contact_size);
	
	// parsing the text file
	pFile = fopen("w6_contacts.txt", "r");
	if (pFile == NULL) {
		printf("Failed to open file\n");
	}
	else {
		
		int reading_flag = 0;
		PersonInfo user;
		while(fgets(myString, 50, pFile) != NULL)  {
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
	}


	// print contacts
	for (int i=0; i < count; i ++) {
              	printf("===User %d===\n", i);
              	printf("Name: %s\n", Contacts[i].name);
              	printf("Age: %d\n", Contacts[i].age);
      	}


	// task2 - asking user to put new contacts
	int inputno;
	printf("Enter 1 to add new contact\n");
        printf("Enter 2 to view contacts\n");
        printf("Enter 3 to exit\n");
        if(scanf("%d", &inputno) != 1) return 1;
        getchar();
        printf("Choice: %d\n", inputno);
        switch (inputno) {
                        case 1:
				PersonInfo user;
                                printf("Enter user's name: ");
                                scanf("%[^\n]", user.name);
                                getchar();
                                printf("Enter age: ");
                                scanf("%d", &(user.age));
				Contacts[count++] = user;
                                printf("New user is created.\n");
                                break;
			case 2:
				break;
			case 3:
				printf("The program is closed.\nAuthor: Kyaw Htet Lin\n");
				return 0;
	}
	return 0;
}
