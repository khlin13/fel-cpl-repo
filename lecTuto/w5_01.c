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
		printf("Choice: %d", inputno);
		switch (inputno) {
			case 1:
				// add new contact
				PersonInfo user;
				printf("Enter user's name: ");
				scanf("%s\n", user.name);
				printf("Enter age: ");
				scanf("%d\n", &(user.age));
				printf("Enter address: ");
				scanf("%s\n", user.address);
				printf("Enter date of birth: ");
				scanf("%d . %d . %d\n", &(user.dob[0]), &(user.dob[1]), &(user.dob[2]));
				Contacts[idx] = user;
				printf("New user is created.\n");
				break;
	
			case 2:
				// view contacts and continue
				for (int i=0; i < idx; i ++) {
					printf("===User %d===", i);
					printf("Name: %s", Contacts[i].name);
					printf("Age: %d", Contacts[i].age);
					printf("Address: %s", Contacts[i].address);
					printf("Date of Birth: %d.%d.%d", Contacts[i].dob[0], Contacts[i].dob[1], Contacts[i].dob[2]);
				}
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
