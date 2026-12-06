// Lab_12_1.cpp
// < Юнко Христина >
// Лабораторна робота № 12.1.
// Бінарні файли
// Варіант 30
// Сформувати файл даних, компонентами якого є цілі числа.
// Переписати в один файл даних парні компоненти, в інший – непарні.
// Вивести на екран вміст результуючих файлів.
 
#include <iostream>
#include <fstream>
 
using namespace std;
 
void CreateBIN(char* fname);  // створення файлу цілих чисел
void PrintBIN(char* fname);                   // виведення файлу на екран
bool IsEven(const int x);                     // чи є число парним
void ProcessBIN(char* fname, char* gname, char* hname);
                                             // розподіл на парні/непарні
 
#ifndef UNIT_TEST   // під час unit-тестування main не компілюється
int main()
{
   char fname[100];                    // ім'я першого файлу
   cout << "enter file name 1: "; cin >> fname;
 
   CreateBIN(fname);                   // ввели числа файлу з клавіатури
 
   char gname[100];                    // ім'я файлу парних чисел
   cout << "enter file name 2 (even): "; cin >> gname;
 
   char hname[100];                    // ім'я файлу непарних чисел
   cout << "enter file name 3 (odd): "; cin >> hname;
 
   ProcessBIN(fname, gname, hname);
 
   cout << "even:" << endl;
   PrintBIN(gname);                    // вивели вміст файлу парних чисел
   cout << "odd:" << endl;
   PrintBIN(hname);  // вивели вміст файлу непарних чисел
 
   return 0;
}
#endif
 
void CreateBIN(char* fname) // створення файлу цілих чисел з клавіатури
{
   ofstream fout(fname, ios::binary);   // відкрили файл для запису
 
   char ch;  // відповідь користувача – чи продовжувати введення
   int i;                    // введене число
   do
   {
       cout << "enter number: "; cin >> i;
       fout.write((char*)&i, sizeof(i));    // записали число у файл
       cout << "continue? (y/n): "; cin >> ch;
   }
   while (ch == 'y' || ch == 'Y');
   cout << endl;
}
 
void PrintBIN(char* fname)     // виведення файлу на екран
{
   ifstream fin(fname, ios::binary);  // відкрили файл для зчитування
   int i;                                   // прочитане число
   while (fin.read((char*)&i, sizeof(i)))   // поки можна прочитати число
   {
       cout << i << " ";                    // виводимо його на екран
   }
   cout << endl << endl;
}
 
bool IsEven(const int x)       // повертає true, якщо число парне
{
   return x % 2 == 0;
}
 
void ProcessBIN(char* fname, char* gname, char* hname)
{   // переписати із файлу f парні числа у файл g,
   // а непарні – у файл h
   ifstream f(fname, ios::binary);  // відкрили файл для зчитування
   ofstream g(gname, ios::binary);  // відкрили файл для запису парних
   ofstream h(hname, ios::binary);  // відкрили файл для запису непарних
 
   int x;                                   // прочитане число
   while (f.read((char*)&x, sizeof(x)))     // поки можна прочитати число
   {
       if (IsEven(x))                       // якщо число парне
           g.write((char*)&x, sizeof(x));   // записуємо його у файл g
       else                                 // інакше (число непарне)
           h.write((char*)&x, sizeof(x));   // записуємо його у файл h
   }
}
