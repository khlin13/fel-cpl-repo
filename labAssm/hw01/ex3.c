#include <stdio.h>

int main(void) {
	int year, m, day;
	printf("Enter the date in format YYYY-MM-DD\n");
	int scan_res = scanf("%d-%d-%d", &year, &m, &day);
	if (scan_res!=3 || m < 1 || m > 12 || day > 31) {
		printf("Wrong Input!\n");
		return 0;
	}; 
	char month_lib[] = "JanuaryFebruaryMarchAprilMayJuneJulyAugustSeptemberOctoberNovemberDecember";
	int m_idx[13] = {0, 7, 15, 20, 25, 28, 32, 36, 42, 51, 58, 66, 74};
	char month[10];
	for (int i = m_idx[m-1]; i < m_idx[m]; ++i) {
		*(month+i-m_idx[m-1]) = month_lib[i];
	};
	switch (day) {
		case 1:
		case 21:
		case 31:
			printf("%dst %s %d\n", day, month, year); break;
		case 2:
		case 22:
			printf("%dnd %s %d\n", day, month, year); break;
		case 3:
		case 23:
			printf("%drd %s %d\n", day, month, year); break;
		default:
			printf("%dth %s %d\n", day, month, year); break;
	}
	return 0;
}
