#include <stdio.h>
#include <stdlib.h>

typedef struct {
	char name[30];
	int age;
	char address[60];
	int dob[3];
} PersonInfo;


int main(int argc, char *argv[]) {
	int contact_size = 20;
	PersonInfo *Contacts;
       	Contacts = malloc(sizeof(PersonInfo) * contact_size);
	
	int idx = 0;  // current reading index in Contacts array
	// start reading commands
	int inputno;
	while(1) {
		printf("Enter 1 to add new contact\n");
		printf("Enter 2 to view contacts\n");
		printf("Enter 3 to exit\n");
		if(scanf("%d", &inputno) != 1) return 1;
		getchar();
		printf("Choice: %d\n", inputno);
		switch (inputno) {
			case 1:
				// add new contact
				PersonInfo user;
				printf("Enter user's name: ");
				scanf("%[^\n]", user.name);
				//getchar();
				printf("Enter age: ");
				scanf("%d", &(user.age));
				getchar();
				printf("Enter address: ");
				scanf("%[^\n]", user.address);
				getchar();
				printf("Enter date of birth: ");
				scanf("%d . %d . %d", &(user.dob[0]), &(user.dob[1]), &(user.dob[2]));
				Contacts[idx++] = user;
				getchar();
				printf("New user is created.\n");
				break;
	
			case 2:
				// view contacts and continue
				for (int i=0; i < idx; i ++) {
					printf("===User %d===\n", i);
					printf("Name: %s\n", Contacts[i].name);
					printf("Age: %d\n", Contacts[i].age);
					printf("Address: %s\n", Contacts[i].address);
					printf("Date of Birth: %d.%d.%d\n\n", Contacts[i].dob[0], Contacts[i].dob[1], Contacts[i].dob[2]);
				}
				printf("-----------------------------\n");
				break;
	
			case 3:
				return 0;
	
			default:
				printf("Error: Unknown input!\n");
				break;
		}
	}
	return 0;
}
