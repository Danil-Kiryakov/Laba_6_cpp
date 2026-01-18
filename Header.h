#ifndef HEADER_H
#define HEADER_H

#include <iostream>
#include <fstream>
#include <string>

using namespace std;

// Задача 1
struct client {
	int code; // код клиента
	int year; // год 
	int month; // месяц
	int hour; // часы
};

void zadacha1();

// Задача 2
enum Klass { first = 1, second = 2, third = 3, fourth = 4 };

union DopInfo {
	short int read_speed; // скорость чтения для 1 класса
	short int estimation;// оценка для 2 и 3 класса
	float ball;// балл для 4 класса
};

struct student {
	string name;
	string surname;
	Klass klass;
	DopInfo info;
};

void zadacha2();

// Задача 3
struct book {
	string title;
	string author;
	int year;
};

void zadacha3();

#endif