#include <iostream>
#include <Windows.h>
#include <iomanip>

using namespace std;

const int sizeOfMatrix = 8;
const int blockSize = sizeOfMatrix / 2;
const int maxValue = sizeOfMatrix * sizeOfMatrix;
const int minValue = 0;

void hideCursor() {
	CONSOLE_CURSOR_INFO cursorInfo;
	GetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursorInfo);
	cursorInfo.bVisible = false;
	SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursorInfo);
}

void showCursor() {
	CONSOLE_CURSOR_INFO cursorInfo;
	GetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursorInfo);
	cursorInfo.bVisible = true;
	SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursorInfo);
}

void gotoxy(int x, int y) {
	COORD coord;
	coord.X = x;
	coord.Y = y;
	SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

void printMatrix(int* matrix, int n) {
	for (int i = 0; i < n; i++) {
		for (int j = 0; j < n; j++) {
			cout << setw(4) << *(matrix + i * n + j) << "\t";
		}
		cout << endl;
	}
}

void spiral(int* matrix) {
	system("cls");

	for (int i = 0; i < sizeOfMatrix; i++) {
		for (int j = 0; j < sizeOfMatrix; j++) {
			*(matrix + i * sizeOfMatrix + j) = 0;
		}
	}

	int top = 0, bottom = sizeOfMatrix - 1, left = 0, right = sizeOfMatrix - 1;
	
	while (top <= bottom && left <= right) {
		for (int i = left; i <= right; i++) {
			*(matrix + top * sizeOfMatrix + i) = rand() % (maxValue - minValue + 1) + minValue;
			gotoxy(i*4, top);
			cout << setw(4) << *(matrix + top * sizeOfMatrix + i);
			Sleep(50);
		}
		top++;

		for (int j = top; j <= bottom; j++) {
			*(matrix + j * sizeOfMatrix + right) = rand() % (maxValue - minValue + 1) + minValue;
			gotoxy(right * 4, j);
			cout << setw(4) << *(matrix + j * sizeOfMatrix + right);
			Sleep(50);
		}
		right--;

		if (top <= bottom) {
			for (int i = right; i >= left; i--) {
				*(matrix + bottom*sizeOfMatrix + i) = rand() % (maxValue - minValue + 1) + minValue;
				gotoxy(i * 4, bottom);
				cout << setw(4) << *(matrix + bottom * sizeOfMatrix + i);
				Sleep(50);
			}
			bottom--;
		}

		if (left <= right) {
			for (int j = bottom; j >= top; j--) {
				*(matrix + j*sizeOfMatrix + left) = rand() % (maxValue - minValue + 1) + minValue;
				gotoxy(left * 4, j);
				cout << setw(4) << *(matrix + j * sizeOfMatrix + left);
				Sleep(50);
			}
			left++;
		}
	}
	gotoxy(0, sizeOfMatrix);
}

void snake(int* matrix) {
	system("cls");

	for (int i = 0; i < sizeOfMatrix; i++) {
		for (int j = 0; j < sizeOfMatrix; j++) {
			*(matrix + i * sizeOfMatrix + j) = 0;
		}
	}

	for (int i = 0; i < sizeOfMatrix; i++) {
		if (i % 2 == 0) {
			for (int j = 0; j < sizeOfMatrix; j++) {
				*(matrix + j*sizeOfMatrix + i) = rand() % (maxValue - minValue + 1) + minValue;
				gotoxy(i * 4, j);
				cout << setw(4) << *(matrix + j * sizeOfMatrix + i);
				Sleep(50);
			}
		}
		else {
			for (int j = sizeOfMatrix - 1; j >= 0; j--) {
				*(matrix + j * sizeOfMatrix + i) = rand() % (maxValue - minValue + 1) + minValue;
				gotoxy(i * 4, j);
				cout << setw(4) << *(matrix + j * sizeOfMatrix + i);
				Sleep(50);
			}
		}
	}
	gotoxy(0, sizeOfMatrix);
}

void swapClockwise(int* matrix) {
	int* tempMatrix = new int[blockSize * blockSize];
	for (int i = 0; i < blockSize; i++) {
		for (int j = 0; j < blockSize; j++) {
			*(tempMatrix + i * blockSize + j) = *(matrix + i * sizeOfMatrix + j);
		}
	}

	for (int i = 0; i < blockSize; i++) {
		for (int j = 0; j < blockSize; j++) {
			*(matrix + i * sizeOfMatrix + j) = *(matrix + (i + blockSize) * sizeOfMatrix + j);
		}
	}

	for (int i = 0; i < blockSize; i++) {
		for (int j = 0; j < blockSize; j++) {
			*(matrix + (i + blockSize) * sizeOfMatrix + j) = *(matrix + (i + blockSize) * sizeOfMatrix + (j + blockSize));
		}
	}

	for (int i = 0; i < blockSize; i++) {
		for (int j = 0; j < blockSize; j++) {
			*(matrix + (i + blockSize) * sizeOfMatrix + (j + blockSize)) = *(matrix + i * sizeOfMatrix + (j + blockSize));
		}
	}

	for (int i = 0; i < blockSize; i++) {
		for (int j = 0; j < blockSize; j++) {
			*(matrix + i * sizeOfMatrix + (j + blockSize)) = *(tempMatrix + i * blockSize + j);
		}
	}

	delete[] tempMatrix;
}

void swapHorizontally(int* matrix) {
	int* tempMatrix = new int[blockSize * blockSize];
	for (int i = 0; i < blockSize; i++) {
		for (int j = 0; j < blockSize; j++) {
			*(tempMatrix + i * blockSize + j) = *(matrix + i * sizeOfMatrix + j);
		}
	}

	for (int i = 0; i < blockSize; i++) {
		for (int j = 0; j < blockSize; j++) {
			*(matrix + i * sizeOfMatrix + j) = *(matrix + i * sizeOfMatrix + (j + blockSize));
		}
	}

	for (int i = 0; i < blockSize; i++) {
		for (int j = 0; j < blockSize; j++) {
			*(matrix + i * sizeOfMatrix + (j + blockSize)) = *(tempMatrix + i * blockSize + j);
		}
	}

	for (int i = 0; i < blockSize; i++) {
		for (int j = 0; j < blockSize; j++) {
			*(tempMatrix + i * blockSize + j) = *(matrix + (i + blockSize) * sizeOfMatrix + j);
		}
	}

	for (int i = 0; i < blockSize; i++) {
		for (int j = 0; j < blockSize; j++) {
			*(matrix + (i + blockSize) * sizeOfMatrix + j) = *(matrix + (i + blockSize) * sizeOfMatrix + (j + blockSize));
		}
	}

	for (int i = 0; i < blockSize; i++) {
		for (int j = 0; j < blockSize; j++) {
			*(matrix + (i + blockSize) * sizeOfMatrix + (j + blockSize)) = *(tempMatrix + i * blockSize + j);
		}
	}

	delete[] tempMatrix;
}

void swapVertically(int* matrix) {
	int* tempMatrix = new int[blockSize * blockSize];
	for (int i = 0; i < blockSize; i++) {
		for (int j = 0; j < blockSize; j++) {
			*(tempMatrix + i * blockSize + j) = *(matrix + i * sizeOfMatrix + j);
		}
	}

	for (int i = 0; i < blockSize; i++) {
		for (int j = 0; j < blockSize; j++) {
			*(matrix + i * sizeOfMatrix + j) = *(matrix + (i + blockSize) * sizeOfMatrix + j);
		}
	}

	for (int i = 0; i < blockSize; i++) {
		for (int j = 0; j < blockSize; j++) {
			*(matrix + (i + blockSize) * sizeOfMatrix + j) = *(tempMatrix + i * blockSize + j);
		}
	}

	for (int i = 0; i < blockSize; i++) {
		for (int j = 0; j < blockSize; j++) {
			*(tempMatrix + i * blockSize + j) = *(matrix + i * sizeOfMatrix + (j + blockSize));
		}
	}

	for (int i = 0; i < blockSize; i++) {
		for (int j = 0; j < blockSize; j++) {
			*(matrix + i * sizeOfMatrix + (j + blockSize)) = *(matrix + (i + blockSize) * sizeOfMatrix + (j + blockSize));
		}
	}

	for (int i = 0; i < blockSize; i++) {
		for (int j = 0; j < blockSize; j++) {
			*(matrix + (i + blockSize) * sizeOfMatrix + (j + blockSize)) = *(tempMatrix + i * blockSize + j);
		}
	}

	delete[] tempMatrix;
}

void swapDiagonally(int* matrix) {
	int* tempMatrix = new int[blockSize * blockSize];
	for (int i = 0; i < blockSize; i++) {
		for (int j = 0; j < blockSize; j++) {
			*(tempMatrix + i * blockSize + j) = *(matrix + i * sizeOfMatrix + j);
		}
	}

	for (int i = 0; i < blockSize; i++) {
		for (int j = 0; j < blockSize; j++) {
			*(matrix + i * sizeOfMatrix + j) = *(matrix + (i + blockSize) * sizeOfMatrix + (j + blockSize));
		}
	}

	for (int i = 0; i < blockSize; i++) {
		for (int j = 0; j < blockSize; j++) {
			*(matrix + (i + blockSize) * sizeOfMatrix + (j + blockSize)) = *(tempMatrix + i * blockSize + j);
		}
	}

	for (int i = 0; i < blockSize; i++) {
		for (int j = 0; j < blockSize; j++) {
			*(tempMatrix + i * blockSize + j) = *(matrix + i * sizeOfMatrix + (j + blockSize));
		}
	}

	for (int i = 0; i < blockSize; i++) {
		for (int j = 0; j < blockSize; j++) {
			*(matrix + i * sizeOfMatrix + (j + blockSize)) = *(matrix + (i + blockSize) * sizeOfMatrix + j);
		}
	}

	for (int i = 0; i < blockSize; i++) {
		for (int j = 0; j < blockSize; j++) {
			*(matrix + (i + blockSize) * sizeOfMatrix + j) = *(tempMatrix + i * blockSize + j);
		}
	}

	delete[] tempMatrix;
}

void sortMatrix(int* matrix) {
	int* left = matrix;
	int* right = matrix + sizeOfMatrix*sizeOfMatrix - 1;
	int* p;
	int swapped = 1;

	while (left < right && swapped) {
		swapped = 0;

		for (p = left; p < right; p++) {
			if (*p > *(p + 1)) {
				int temp = *p;
				*p = *(p + 1);
				*(p + 1) = temp;
				swapped = 1;
			}
		}
		if (!swapped) break;

		right--;
		swapped = 0;

		for (p = right; p > left; p--) {
			if (*p < *(p - 1)) {
				int temp = *p;
				*p = *(p - 1);
				*(p - 1) = temp;
				swapped = 1;
			}
		}
		left++;
	}
}

void operations(int* matrix, int op, double value) {
	if (op < 1 || op > 4) {
		cout << "Неверный выбор." << endl;
		return;
	}
	if (op == 4 && value == 0) {
		cout << "Деление на ноль." << endl;
		return;
	}

	for (int i = 0; i < sizeOfMatrix * sizeOfMatrix; i++) {
		switch (op) {
		case 1: *(matrix + i) += value; break;
		case 2: *(matrix + i) -= value; break;
		case 3: *(matrix + i) *= value; break;
		case 4: *(matrix + i) /= value; break;
		}
	}
}

int determinant(int* matrix) {
	printMatrix(matrix, 3);
	cout << "\nФормула: det = a11*a22*a33 + a12*a23*a31 + a13*a21*a32 - a13*a22*a31 - a12*a21*a33 - a11*a23*a32" << endl;
	cout << "a11*a22*a33 = " << *(matrix) << " * " << *(matrix + 4) << " * " << *(matrix + 8) << " = " << *(matrix) * *(matrix + 4) * *(matrix + 8) << endl;
	cout << "a12*a23*a31 = " << *(matrix + 1) << " * " << *(matrix + 5) << " * " << *(matrix + 6) << " = " << *(matrix + 1) * *(matrix + 5) * *(matrix + 6) << endl;
	cout << "a13*a21*a32 = " << *(matrix + 2) << " * " << *(matrix + 3) << " * " << *(matrix + 7) << " = " << *(matrix + 2) * *(matrix + 3) * *(matrix + 7) << endl;
	cout << "a13*a22*a31 = " << *(matrix + 2) << " * " << *(matrix + 4) << " * " << *(matrix + 6) << " = " << *(matrix + 2) * *(matrix + 4) * *(matrix + 6) << endl;
	cout << "a12*a21*a33 = " << *(matrix + 1) << " * " << *(matrix + 3) << " * " << *(matrix + 8) << " = " << *(matrix + 1) * *(matrix + 3) * *(matrix + 8) << endl;
	cout << "a11*a23*a32 = " << *(matrix) << " * " << *(matrix + 5) << " * " << *(matrix + 7) << " = " << *(matrix) * *(matrix + 5) * *(matrix + 7) << endl;
	int det = (*(matrix) * *(matrix + 4) * *(matrix + 8)) + (*(matrix + 1) * *(matrix + 5) * *(matrix + 6)) + (*(matrix + 2) * *(matrix + 3) * *(matrix + 7)) - (*(matrix + 2) * *(matrix + 4) * *(matrix + 6)) - (*(matrix + 1) * *(matrix + 3) * *(matrix + 8)) - (*(matrix) * *(matrix + 5) * *(matrix + 7));
	cout << "det = " << det << endl;
	return det;
}

int main() {
	setlocale(LC_ALL, "");
	srand(time(NULL));
	hideCursor();

	int* matrix = nullptr;
	int choice;

	do {
		system("cls");
		cout << "1) Заполнение матрицы" << endl;
		cout << "2) Переставление блоков матрицы" << endl;
		cout << "3) Сортировка матрицы" << endl;
		cout << "4) Операции с элементами матрицы" << endl;
		cout << "5) Определитель матрицы 3x3" << endl;
		cout << "6) Вывод матрицы" << endl;
		cout << "0) Выход" << endl;
		cout << " " << endl;
		cout << "Выберите пункт: ";
		cin >> choice;

		switch (choice) {
			case 1: {
				if (matrix != nullptr) {
					delete[] matrix;
				}

				matrix = new int[sizeOfMatrix * sizeOfMatrix];
				int fillChoice;

				cout << "\nСпособ заполнения:" << endl;
				cout << "1) Спираль" << endl;
				cout << "2) Змейка" << endl;
				cout << "Выберите способ: ";
				cin >> fillChoice;

				if (fillChoice == 1) {
					spiral(matrix);
				}
				else if (fillChoice == 2) {
					snake(matrix);
				}
				else {
					cout << "Неверный выбор." << endl;
				}

				gotoxy(0, sizeOfMatrix + 5);
				system("pause");
				break;
			}
			case 2: {
				if (matrix == nullptr) {
					cout << "Для начала заполните матрицу" << endl;
					system("pause");
					break;
				}

				int blockChoice;
				cout << "\nСпособ перестановки:" << endl;
				cout << "1) По часовой стрелке" << endl;
				cout << "2) Диагонально" << endl;
				cout << "3) Вертикально" << endl;
				cout << "4) Горизонтально" << endl;
				cout << "Выберите способ: ";
				cin >> blockChoice;

				cout << "\nИсходная матрица:" << endl;
				printMatrix(matrix, sizeOfMatrix);

				switch (blockChoice) {
				case 1: swapClockwise(matrix); break;
				case 2: swapDiagonally(matrix); break;
				case 3: swapVertically(matrix); break;
				case 4: swapHorizontally(matrix); break;
				default: cout << "Неверный выбор." << endl; break;
				}

				cout << "\nМатрица после перестановки:" << endl;
				printMatrix(matrix, sizeOfMatrix);
				system("pause");
				break;
			}
			case 3: {
				if (matrix == nullptr) {
					cout << "Для начала заполните матрицу" << endl;
					system("pause");
					break;
				}

				cout << "\nИсходная матрица:" << endl;
				printMatrix(matrix, sizeOfMatrix);

				sortMatrix(matrix);

				cout << "\nОтсортированная матрица:" << endl;
				printMatrix(matrix, sizeOfMatrix);
				system("pause");
				break;
			}
			case 4: {
				if (matrix == nullptr) {
					cout << "Для начала заполните матрицу" << endl;
					system("pause");
					break;
				}

				cout << "\nИсходная матрица:" << endl;
				printMatrix(matrix, sizeOfMatrix);

				int operationChoice;
				double operationValue;
				cout << "Операции с элементами матрицы:" << endl;
				cout << "1) +" << endl;
				cout << "2) -" << endl;
				cout << "3) *" << endl;
				cout << "4) /" << endl;
				cout << "Выберите операцию: ";
				cin >> operationChoice;

				cout << "Введите число: ";
				cin >> operationValue;

				operations(matrix, operationChoice, operationValue);

				cout << "\nМатрица после операций:" << endl;
				printMatrix(matrix, sizeOfMatrix);
				system("pause");
				break;
			}
			case 5: {
				int* mat3x3 = new int[9];
				cout << "Генерация матрицы 3x3:" << endl;
				for (int i = 0; i < 3; i++) {
					for (int j = 0; j < 3; j++) {
						*(mat3x3 + i * 3 + j) = rand() % 61 - 30;
					}
				}

				int det = determinant(mat3x3);
				cout << "Определитель матрицы 3x3: " << det << endl;

				delete[] mat3x3;
				system("pause");
				break;
			}
			case 6: {
				if (matrix == nullptr) {
					cout << "Для начала заполните матрицу" << endl;
					system("pause");
					break;
				}

				cout << "\nТекущая матрица:" << endl;
				printMatrix(matrix, sizeOfMatrix);

				system("pause");
				break;
			}
			case 0: {
				cout << "Выход из программы." << endl;
				break;
			}
			default: {
				cout << "Неверный выбор." << endl;
				system("pause");
				break;
			}
		}
	} while (choice != 0);
	
	if (matrix != nullptr) {
		delete[] matrix;
	}

	showCursor();
	return 0;
}