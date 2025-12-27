#define _CRT_SECURE_NO_DEPRECATE
#define _CRT_NONSTDC_NO_DEPRECATE

#include <stdio.h>
#include <locale.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>

#define A 1000

int** user_fill_matrix(int** m, int row, int col);

int** random_fill_matrix(int** m, int row, int col);

void print_matrix(int** m, int row, int col);

int count_local_min(int** m, int row, int col);

int sum_elements(int** m, int row, int col);

void main()
{
	int** m;
	int row, col, k, count, sum;
	

	setlocale(LC_ALL, "Rus");	
	system("color F0");

	printf("\n\n");
	printf("\t\t* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * *\n");
	printf("\t\t* *                                                           * *\n");
	printf("\t\t* *    Тема: Реализация динамического многомерного массива    * *\n");
	printf("\t\t* *                                                           * *\n");
	printf("\t\t* *  Программа для нахождения количества локальных минимумов  * *\n");
	printf("\t\t* *   и суммы модулей элементов, расположенных выше главной   * *\n");
	printf("\t\t* *            диагонали заданной квадратной матрицы          * *\n"); 
	printf("\t\t* *                                                           * *\n");
	printf("\t\t* *                    Выполнил Сериков Н.А.                  * *\n"); 
	printf("\t\t* *                                                           * *\n");
	printf("\t\t* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * *\n");


	do {
		printf("\n\n\tУкажите порядок квадратной матрицы: ");		
		scanf("%d", &row);
		printf("\t==============================================");
		printf("=====================================\n");		
		col = row;


		//выбор способа заполнения матрицы
		do {			
			printf("\n\t0 - заполнение матрицы вручную \n");
			printf("\t1 - заполнение матрицы случайными числами  ");
			scanf("%d", &k);
			if (k != 0 && k != 1) {
				printf("\tНекорректный ввод!\n");
			}
		} while (k != 0 && k != 1);

		//выделение памяти
		m = (int**)malloc(row * sizeof(int*));
		for (int i = 0; i < row; i++) {
			*(m + i) = (int*)malloc(col * sizeof(int));
		}

		switch (k)
		{
		case 0:
			m = user_fill_matrix(m, row, col);
			break;
		case 1:			
			m = random_fill_matrix(m, row, col);
			break;
		}

		//вывод матрицы
		print_matrix(m, row, col);

		//выбор выполняемой операции
		do {			
			printf("\t0 - операция подсчета количества локальных минимумов матрицы \n");
			printf("\t1 - нахождение суммы модулей элементов, расположенных выше главной ");
			printf("диагонали  ");
			scanf("%d", &k);
			if (k != 0 && k != 1) {
				printf("\tНекорректный ввод!\n");
			}
		} while (k != 0 && k != 1);		

		switch (k)
		{
		case 0:
			count = count_local_min(m, row, col);
			printf("\n\n\tЧисло локальных минимумов матрицы = %d\n", count);
			break;
		case 1:
			sum = sum_elements(m, row, col);
			printf("\n\n\tСумма модулей элементов, расположенных выше главной диагонали = %d\n", sum);
			break;
		}

		//освобождение памяти
		for (int i = 0; i < row; i++) {
			free(*(m + i));
		}
		free(m);

		printf("\t==============================================");
		printf("=====================================\n\n");
		printf("\t0 - начать заново\n");
		printf("\t1 - завершить работу программы ");
		scanf("%d", &k);

	} while (k == 0);	
	
	printf("\t=====================================   2025   ==");
	printf("==================================\n\n\n\n");	

	system("pause");
	return 0;
}

int** user_fill_matrix(int** m, int row, int col)
{
	printf("\n\n");
	for (int i = 0; i < row; i++) {
		for (int j = 0; j < col; j++) {
			printf("\t\t\t\t\t\tm[%d][%d] = ", i, j);
			scanf("\n%d", &*(*(m + i) + j));
		}
	}
	return m;
}

int** random_fill_matrix(int** m, int row, int col)
{
	srand(time(NULL));
	for (int i = 0; i < row; i++) {
		for (int j = 0; j < col; j++) {
			*(*(m + i) + j) = -A + rand() % (2 * A);
		}
	}
	return m;
}

void print_matrix(int** m, int row, int col)
{
	printf("\t==============================================");
	printf("=====================================\n\n");
	for (int i = 0; i < row; i++) {
		printf("      ");
		for (int j = 0; j < col; j++) {
			printf("%6d", *(*(m + i) + j));
		}
		printf("\n\n");
	}
	printf("\n\t==============================================");
	printf("=====================================\n");
}

int count_local_min(int** m, int row, int col)
{
	int count = 0;
	for (int i = 0; i < row; i++) {
		for (int j = 0; j < col; j++) {
			if ((i - 1 < 0 || j - 1 < 0 || m[i][j] < m[i - 1][j - 1]) &&
				(i - 1 < 0 || m[i][j] < m[i - 1][j]) &&
				(i - 1 < 0 || j + 1 >= col || m[i][j] < m[i - 1][j + 1]) &&
				(j - 1 < 0 || m[i][j] < m[i][j - 1]) &&
				(j + 1 >= col || m[i][j] < m[i][j + 1]) &&
				(i + 1 >= row || j - 1 < 0 || m[i][j] < m[i + 1][j - 1]) &&
				(i + 1 >= row || m[i][j] < m[i + 1][j]) &&
				(i + 1 >= row || j + 1 >= col || m[i][j] < m[i + 1][j + 1])) {
				count++;
			} else {
				continue;
			}
		}
	}
	return count;
}

int sum_elements(int** m, int row, int col)
{
	int sum = 0;
	for (int i = 0; i < row; i++) {
		for (int j = i + 1; j < col; j++) {
			sum += abs(m[i][j]);
		}
	}
	return sum;
}