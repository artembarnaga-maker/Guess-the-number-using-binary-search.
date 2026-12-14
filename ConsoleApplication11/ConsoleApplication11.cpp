#include <iostream>
#include <cmath>
#include <random>
#include <cassert>

using namespace std;

//проверка входных данных и опрос хотим ли продолжать?
bool Playagain(char cen) {
	while(true) {
		cout << "Не хотите ли вы предпринять следующую попытку..? y/n: ";
		if (!(cin >> cen)) return false;
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
		cout << '\n';
		if (cen == 'y' || cen == 'Y') return true;
		if (cen == 'n' || cen == 'N') {
			cout << "Программа завершена...\n";
			return false;
		}
		cout << "Ответьте n или y.\n";
	}
}

//end



int main() {
	setlocale(LC_ALL, "Russian");
	random_device rd;
	mt19937 gen(rd());
	uniform_int_distribution<> num(1, 100);
	static int y = 0;
	bool isPlaying = true;
	char cen = 'y';

	//цикл мы все ещё играем?
	while (isPlaying) {
		//Генерация рандомного числа.
		int roll = num(gen);
		cout << "Вам даётся 7 попыток на то чтобы угадать число от 1-100\n";
		y = 0;

		// цикл самой игры
		while (y != 7) {
			cout << "Введите число: ";
			int x = 0;
			//Проверка входных данных
			if (!(cin >> x)) {
				cerr << "Вы ввели не число! Попробуйте ещё раз..\n\n";
				cin.clear();
				cin.ignore(numeric_limits<streamsize>::max(), '\n');
				continue;
			}
			//Смотрит символ впереди числа и если это не перевод строки а что то другое кроме числа выдает ошибку
			if (cin.peek() != '\n') {
				cerr << "Ошибка! Введите целое число без букв.\n";
				cin.clear();
				cin.ignore(numeric_limits<streamsize>::max(), '\n');
				continue;
			}
			// Нельзя вводить число больше 100.
			else if (x > 100) {
				cerr << "Число не может быть больше ста!\n";
				cin.clear();
				cin.ignore(numeric_limits<streamsize>::max(), '\n');
				continue;
			}
			// Проверка введеного числа совпадает ли оно с загаданным
			if (x > roll) {
				cout << "Меньше\n";
				y++;
				continue;
			}
			//Если нет идем к следующиму условию
			if (x < roll) {
				cout << "Больше\n";
				y++;
				continue;
			}
			if (x == roll) {
				cout << "Угадал!\n";
				break;
			}

		}
		//Проверка на проигрыш
		if (y == 7) {
			cout << '\n';
			cout << "К сожалению вы проиграли... Правильный ответ: " << roll << '\n';
		}
		//Вызов проверки входных данных и опрос хотим ли продолжать?
		isPlaying = Playagain(cen);
		
	}
		// цикл самой игры закончен подходим к проверке на проигрыш и будем ли мы продолжать играть
}




