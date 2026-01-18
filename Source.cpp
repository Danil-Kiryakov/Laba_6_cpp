#include "Header.h"
#include <vector>
#include <iomanip>

// 1
void zadacha1() {
	setlocale(LC_ALL, "RU");

	int n;
	cout << "Введите кол-во клиентов: ";
	cin >> n;

	vector<client> Arr1(n); // массив для всех клиентов
	for (int i = 0; i < n; i++) {
		cout << "Код клиента (10 - 99): ";
		cin >> Arr1[i].code;
		cout << "Год (2000 - 2010): ";
		cin >> Arr1[i].year;
		cout << "Месяц (1 - 12): ";
		cin >> Arr1[i].month;
		cout << "Продолжительность занятий (1 - 30): ";
		cin >> Arr1[i].hour;
	}

	vector<client> Arr2(n); // массив для клиентов с максимальным временет тренировок
	int max_hour = -1; // 
	int j = 0; // счётчик для Arr2
	for (int i = 0; i < n; i++) {
		if (Arr1[i].hour >= max_hour) {
			max_hour = Arr1[i].hour;
			Arr2[j].code = Arr1[i].code;
			Arr2[j].year = Arr1[i].year;
			Arr2[j].month = Arr1[i].month;
			Arr2[j].hour = Arr1[i].hour;
			j++;
		}
	}

	
	if (Arr2.size() == 1) {
		cout << Arr2[0].month << "\t" << Arr2[0].year << "\t" << Arr2[0].code << "\t" << Arr2[0].hour << "\n";
	}
	else {
		int last_year = -1, last_month = -1, max_index = -1;
		for (int i = 0; i < j; i++) {
			if (Arr2[i].year > last_year) {
				last_year = Arr2[i].year;
				max_index = i;
				last_month = Arr2[i].month;
			}
			else if(Arr2[i].month > last_month) {
				last_month = Arr2[i].month;
				max_index = i;
			}
		}
		cout << Arr2[max_index].month << "\t" << Arr2[max_index].year << "\t" << Arr2[max_index].code << "\t" << Arr2[max_index].hour << "\n";
	}
}

// 2
void zadacha2() {
	setlocale(LC_ALL, "RU");

	cout << "Запись сведений об учениках начальной школы\n\n";

	int n;
	cout << "Сколько учеников нужно записать в журнал: ";
	cin >> n;
	int c = 0;
	vector<student> journal(n);

	cin.ignore();

	for (int i = 0; i < journal.size(); i++) {
		cout << "Имя ученика: ";
		getline(cin, journal[i].name);
		cout << "Фамилия ученика: ";
		getline(cin, journal[i].surname);
		int num_class;
		cout << "Класс (1 - 4): ";
		cin >> num_class;
		if (num_class < 1 || num_class > 4) {
			cout << "Тупой? Ещё раз: ";
			cin >> num_class;
		}
		journal[i].klass = static_cast<Klass>(num_class);
		if (journal[i].klass == first) {
			cout << "Кол-во слов в минуту (10 - 200): ";
			cin >> journal[i].info.read_speed;
		}
		else if (journal[i].klass == fourth) {
			cout << "Кол-во баллов за тест (1 - 100): ";
			cin >> journal[i].info.ball;
		}
		else {
			cout << "Оценка за контрольную по математике (1 - 10): ";
			cin >> journal[i].info.estimation;
		}

		c++;


		string file;
		cout << "Введите название для файла, в который будем сохранять данные: ";
		//cin.ignore();
		getline(cin, file);
		ofstream FileOut(file);
		if (!FileOut.is_open()) {
			cout << "Ошибка открытия файла\n\n";
		}
		FileOut << setw(15) << left << "Фамилия"
			<< " | " << setw(10) << left << "Имя"
			<< " | " << setw(6) << left << "Класс"
			<< " | " << "Доп.инфо\n";
		FileOut << "--------------------------------------------------\n";

		//for (int i = 0; i < journal.size(); i++)
		for (int i = 0; i < c; i++) {
			FileOut << setw(15) << left << journal[i].surname
				<< " | " << setw(10) << left << journal[i].name
				<< " | " << setw(6) << left << static_cast<int>(journal[i].klass)
				<< " | ";
			if (journal[i].klass == first) {
				FileOut << journal[i].info.read_speed;
			}
			else if (journal[i].klass == fourth) {
				FileOut << journal[i].info.ball;
			}
			else {
				FileOut << journal[i].info.estimation;
			}
			FileOut << "\n";
		}
		FileOut.close();

		cout << "Данный сохранены в файл: " << file << "\n\n";
		cout << "Содержимое файла: \n\n";
		cout << "\t" << setw(15) << left << "Фамилия"
			<< " | " << setw(10) << left << "Имя"
			<< " | " << setw(6) << left << "Класс"
			<< " | " << "Доп.инфо\n";
		cout << "\t--------------------------------------------------\n";
		
		//for (int i = 0; i < journal.size(); i++)
		for (int i = 0; i < c; i++) {
			cout << "\t" << setw(15) << left << journal[i].surname
				<< " | " << setw(10) << left << journal[i].name
				<< " | " << setw(6) << left << static_cast<int>(journal[i].klass)
				<< " | ";
			if (journal[i].klass == first) {
				cout << journal[i].info.read_speed << " слов/мин ";
			}
			else if (journal[i].klass == fourth) {
				cout << journal[i].info.ball << " баллов";
			}
			else {
				cout << journal[i].info.estimation << " баллов";
			}
			cout << "\n";
		}
	}
}

// 3
void zadacha3() {
	setlocale(LC_ALL, "RU");

	cout << "Работа с книгами: добавление, поиск, редакция, удаление\n";

	vector <book> library; // список, выступающий в качестве библиотеки

	//int num = 0; // счётчик для добавления книг в библиотеку (case 2)

	int choise; // переменная для выбора действия в меню
	do {
		cout << "Меню действий\n";
		cout << "1 - Показать все книги\n";
		cout << "2 - Добавить книгу\n";
		cout << "3 - Найти по автору\n";
		cout << "4 - Найти по названию\n";
		cout << "5 - Редактировать информацию о книге\n";
		cout << "6 - Удалить книгу\n";
		cout << "0 - Выйти\n";
		cout << "Ваш выбор: ";
		cin >> choise;
		cout << "\n";

		if (choise < 0 || choise > 6) {
			cout << "Тупой? Ещё раз: ";
			cin >> choise;
		}

		string author; // Переменная для поиска книги по автору (case 3)

		string title; // переменная для поиска книги по названию (case 4) и редактирования (case 5)

		int choise_5; // переменная для выбора информации для редактирования в case 5
		bool qual = false; // флаг для case 3, 4, 5, 6

		string s, t; // локальные переменные для добавления названия и автора книги в case 2
		int x; // локальная переменная для добавления года написания книги в case 2

		switch (choise) {
		case 1:
			if (library.size() == 0) {
				cout << "Библиотека пуста, добавь в неё книги\n";
			}
			else {
				for (int i = 0; i < library.size(); i++) {
					cout << (i + 1) << ".";
					cout << library[i].title << "\t" << library[i].author << "\t" << library[i].year << "\n";
				}
			}
			cout << "\n";
			break;
		case 2:
			cin.ignore();
			cout << "Введите информацию о книге, коротую хотите добавить\n";
			cout << "Название: "; getline(cin, s);
			cout << "Автор: "; getline(cin, t);
			cout << "Год написания: "; cin >>  x;
			library.push_back({ s,t,x });
			cout << "\n";
			cout << "Книга добавлена в библиотеку\n\n";
			break;
		case 3:
			cin.ignore();
			cout << "Введите имя и фамилию автора: ";
			getline(cin, author);
			cout << "\n";

			for (int i = 0; i < library.size(); i++) {
				if (author == library[i].author) {
					qual = true;
					cout << "Книги этого автора в библиотеке: \n\n";
					cout << (i + 1) << "." << library[i].title << "\t" << library[i].year << "\n\n";
					break;
				}
			}
			if (qual == false) {
				cout << "В библиотеке нет книг этого автора\n\n";
				qual = false;
			}
			break;
		case 4:
			cin.ignore();
			cout << "Введите название книги: ";
			getline(cin, title);
			cout << "\n";

			for (int i = 0; i < library.size(); i++) {
				if (title == library[i].title) {
					qual = true;
					cout << library[i].author << "\t" << library[i].year << "\n\n";
				}
			}
			if (qual == false) {
				cout << "В библиотеке нет книги м таким названием\n\n";
				qual = false;
			}
			break;
		case 5:
			cin.ignore();
			cout << "Введите название книги, информацию о которой хотите редактировать: ";
			getline(cin, title);
			cout << "\n";

			for (int i = 0; i < library.size(); i++) {
				if (title == library[i].title) {
					qual = true;
					cout << "Книга найдена. Какую информацию вы хотите изменить?\n";
					cout << "1 - Название\n";
					cout << "2 - Автора\n";
					cout << "3 - Год написания\n";
					cout << "Ваш выбор: ";
					cin >> choise_5;

					cin.ignore();
					switch (choise_5) {
					case 1:
						cout << "Введите новое название: ";
						getline(cin, library[i].title);
						break;
					case 2:
						cout << "Введите имя и фамилию нового автора: ";
						getline(cin, library[i].author);
						break;
					case 3:
						cout << "Введите новый год написания: ";
						cin >> library[i].year;
						break;
					}
					cout << "Изменения сохранены\n\n";
				}
				if (qual == false) {
					cout << "Такой книги в библиотеке нет(\n\n";
					qual == false;
				}
				break;
			}
			break;
		case 6:
			cin.ignore();
			if (library.size() == 0) {
				cout << "Нече удалать, у тебя пустая библиотека идиот\n\n";
			}
			else {
				cout << "Введи название книги для аннигиляции: ";
				getline(cin, title);
				cout << "\n";
				
				for (int i = 0; i < library.size(); i++) {
					if (title == library[i].title) {
						qual = true;
						library.erase(library.begin() + i);
						cout << "Книга удалена из библиотеки\n\n";
						break;
					}
				}
				if (qual == false) {
					cout << "В библиотеке нет книги с таким названием, не получится удалить\n\n";
					qual = false;
				}
			}
			break;
		case 0: break; break;
		default: cout << "Сука бля иди нахуй отсюда не беси меня пока пизды тебе не дал\n\n"; break;
		}

	} while (choise != 0);
}