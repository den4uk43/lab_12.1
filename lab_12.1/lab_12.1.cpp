// Lab 12.1
// Бінарні файли
// Варіант 15
#include <iostream>
#include <fstream>
#include <string>
#include <limits>
using namespace std;

bool CreateBIN(const char* fname);
void PrintBIN(const char* fname);
bool ProcessBIN(const char* fname, const char* gname);

int main()
{
	char fname[101];
	char gname[101];

	cout << "Enter name of source file: ";
	cin >> fname;
	cout << "Enter name of result file: ";
	cin >> gname;

	if (!CreateBIN(fname))
	{
		cout << "Error: file was not created." << endl;
		return 1;
	}

	cout << "Source file:" << endl;
	PrintBIN(fname);

	if (!ProcessBIN(fname, gname))
	{
		cout << "Error: file was not processed." << endl;
		return 1;
	}

	cout << "Result file (average of negative, average of positive):" << endl;
	PrintBIN(gname);

	return 0;
}

// Формування бінарного файлу з числами, які вводяться з клавіатури
bool CreateBIN(const char* fname)
{
	ofstream fout(fname, ios::binary);
	if (!fout)
		return false;

	int N;
	cout << "Enter number of components: ";
	while (!(cin >> N) || N < 0)
	{
		if (cin.eof())
			return false;
		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
		cout << "Invalid input. Enter number of components: ";
	}

	for (int i = 0; i < N; i++)
	{
		double x;
		cout << "Component [" << i + 1 << "]: ";
		while (!(cin >> x))
		{
			if (cin.eof())
				return false;
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << "Invalid input. Component [" << i + 1 << "]: ";
		}
		fout.write((char*)&x, sizeof(x));
	}
	return true;
}

// Виведення вмісту бінарного файлу на екран
void PrintBIN(const char* fname)
{
	ifstream fin(fname, ios::binary);
	if (!fin)
	{
		cout << "Error: cannot open file." << endl;
		return;
	}

	double x;
	while (fin.read((char*)&x, sizeof(x)))
		cout << x << " ";
	cout << endl;
}

// Запис у результуючий файл середнього арифметичного від'ємних
// і середнього арифметичного додатних компонент вхідного файлу
bool ProcessBIN(const char* fname, const char* gname)
{
	ifstream fin(fname, ios::binary);
	if (!fin)
		return false;

	ofstream fout(gname, ios::binary);
	if (!fout)
		return false;

	double x;
	double sumNeg = 0, sumPos = 0;
	int kNeg = 0, kPos = 0;

	while (fin.read((char*)&x, sizeof(x)))
	{
		if (x < 0)
		{
			sumNeg += x;
			kNeg++;
		}
		else if (x > 0)
		{
			sumPos += x;
			kPos++;
		}
	}

	// якщо компонент відповідного знака немає, середнє вважаємо рівним 0
	double avgNeg = 0, avgPos = 0;
	if (kNeg > 0)
		avgNeg = sumNeg / kNeg;
	if (kPos > 0)
		avgPos = sumPos / kPos;

	fout.write((char*)&avgNeg, sizeof(avgNeg));
	fout.write((char*)&avgPos, sizeof(avgPos));
	return true;
}