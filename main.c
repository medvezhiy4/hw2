/*
• ДЗ 2. Журнал результатов.
• Автор: Белов Михаил Александрович, группа ПИ 1-1
• Вар 5: Чётные коды - выводим записи с чётным id (исходный массив не меняем)
• Компиляция: gcc -std=c11 -Wall -Wextra -Wpedantic main.c -o homework2.exe
• Запуск: .\homework2.exe (файл results.txt должен лежать в папке запуска)
*/

#include <stdio.h> // printf, scanf, fopen, fscanf, fprintf, fclose

#define MAX_SIZE 100 // макс колво записей по условию
#define MIN_ID 1 // мин допустимый код
#define MAX_ID 9999 // макс допустимый код
#define MIN_SCORE 0 // мин допустимый балл
#define MAX_SCORE 100 // макс допустимый балл
#define PASS_SCORE 60 // с этого балла зачёт
#define INPUT_FILE "results.txt" // откуда загружаем записи
#define REPORT_FILE "report.txt" // куда сохраняем (файл перезаписывается)

// структура - одна запись журнала
typedef struct
{
int id; // учебный код (уникальный)
int score; // балл
} Result;

// Прототипы функций
int loadResults(Result data[]); // загрузка из файла
void printMenu(void); // вывод меню
void printRecord(Result record); // вывод одной записи
void showResults(const Result data[], int size); // команда 1 - все записи
int findById(const Result data[], int size, int id); // индекс записи по коду
int findMinIndex(const Result data[], int size); // индекс мин балла
int findMaxIndex(const Result data[], int size); // индекс макс балла
double calculateAverage(const Result data[], int size); // средний балл
int countPassed(const Result data[], int size); // скок зачтено
void showStatistics(const Result data[], int size); // команда 2 - статистика
void performIndividualTask(const Result data[], int size); // команда 4 - вар 5
int saveResults(const Result data[], int size); // команда 5 - сохранение

int main(void)
{
Result data[MAX_SIZE]; // массив записей (локальный, глобальных переменных нет)
int size; // скок записей реально загружено
int command; // номер команды из меню
int id; // код который ищем
int index; // индекс найденной записи

// 1. загружаем данные, при любой ошибке выходим ещё до меню
size = loadResults(data);
if (size < 0) // -1 значит загрузка не удалась
{
printf("Load error\n");
return 1; // с частично загруженными данными не работаем
}

// 2. меню крутится пока не введут 0
while (1) // бесконечный цикл, выходим из него через return
{
printMenu();

// если вместо числа ввели буквы (или ввод закончился) - выходим
if (scanf("%d", &command) != 1)
{
printf("Input error\n");
return 1;
}

// выбираем действие по номеру команды
switch (command)
{
case 0: // завершить прогу
return 0; // успешный выход

case 1: // показать все записи
showResults(data, size);
break; // break - выходим из switch и снова показываем меню

case 2: // статистика
showStatistics(data, size);
break;

case 3: // поиск по коду
printf("Введите id: ");
if (scanf("%d", &id) != 1) // вместо кода ввели не число
{
printf("Input error\n");
return 1;
}

index = findById(data, size, id); // ищем запись
if (index == -1) // -1 значит такого кода нет
{
printf("Not found\n");
}
else
{
printRecord(data[index]); // выводим найденную запись
}
break;

case 4: // индивидуальный вариант
performIndividualTask(data, size);
break;

case 5: // сохранить в report.txt
if (saveResults(data, size)) // 1 - всё ок, 0 - ошибка
{
printf("Сохранено в %s\n", REPORT_FILE);
}
else
{
printf("Save error\n");
}
break;

default: // любое другое число
printf("Unknown command\n");
break;
}
}
}

// Загрузка

/*
• Читает пары "id score" из файла в массив data
• Возвращает колво записей (0 для пустого файла) или -1 при ошибке
*/
int loadResults(Result data[])
{
FILE *file; // указатель на открытый файл
int size = 0; // скок записей уже загружено
int id; // прочитанный код
int score; // прочитанный балл
int status; // что вернул fscanf
int isCorrect = 1; // 1 - ошибок нет, 0 - нашли ошибку

file = fopen(INPUT_FILE, "r"); // "r" - открываем на чтение
if (file == NULL) // файла нет или он не открылся
{
return -1;
}

// fscanf с %d сам пропускает пробелы и переводы строк
// EOF - числа закончились, значит файл дочитан
while (isCorrect && (status = fscanf(file, "%d", &id)) != EOF)
{
// status != 1 - вместо кода не число
// второй fscanf != 1 - у кода нет балла или балл не число
if (status != 1 || fscanf(file, "%d", &score) != 1)
{
isCorrect = 0;
}
// уже есть 100 записей, а в файле ещё одна - места нет
else if (size >= MAX_SIZE)
{
isCorrect = 0;
}
// код или балл вне допустимого диапазона
else if (id < MIN_ID || id > MAX_ID || score < MIN_SCORE || score > MAX_SCORE)
{
isCorrect = 0;
}
// такой код уже загружали - повтор
else if (findById(data, size, id) != -1)
{
isCorrect = 0;
}
else // все проверки пройдены
{
data[size].id = id; // записываем код
data[size].score = score; // записываем балл
size++; // записей стало на одну больше
}
}

if (ferror(file)) // была ошибка самого чтения файла
{
isCorrect = 0;
}

fclose(file); // закрываем файл в любом случае

if (!isCorrect) // нашли ошибку - данные не используем
{
return -1;
}

return size;
}

// Вывод

/* Печатает список команд */
void printMenu(void)
{
printf("\n1 - показать все записи\n");
printf("2 - статистика\n");
printf("3 - найти по id\n");
printf("4 - записи с чётным id\n");
printf("5 - сохранить в %s\n", REPORT_FILE);
printf("0 - выход\n");
printf("Команда: ");
}

/* Печатает одну запись в виде "id score" */
void printRecord(Result record)
{
printf("%d %d\n", record.id, record.score); // через точку берём поля структуры
}

/* Команда 1: выводит все записи в исходном порядке */
void showResults(const Result data[], int size)
{
int i; // индекс выводимой записи

if (size == 0) // файл был пустой
{
printf("No data\n");
return; // выходим из функции, выводить нечего
}

for (i = 0; i < size; i++) // идём по всем записям слева направо
{
printRecord(data[i]);
}
}

// Поиск и статистика

/*
• Возвращает индекс записи с кодом id
• Если такой записи нет - возвращает -1
*/
int findById(const Result data[], int size, int id)
{
int i; // индекс проверяемой записи

for (i = 0; i < size; i++)
{
if (data[i].id == id)
{
return i; // нашли - сразу возвращаем индекс
}
}

return -1; // не нашли
}

/* Возвращает индекс записи с мин баллом (size >= 1) */
int findMinIndex(const Result data[], int size)
{
int minIndex = 0; // пока считаем что мин у первой записи
int i; // индекс сравниваемой записи

for (i = 1; i < size; i++) // начинаем со второй
{
// строго меньше, поэтому при равенстве остаётся первая
if (data[i].score < data[minIndex].score)
{
minIndex = i; // запоминаем новый мин
}
}

return minIndex;
}

/* Возвращает индекс записи с макс баллом (size >= 1) */
int findMaxIndex(const Result data[], int size)
{
int maxIndex = 0; // пока считаем что макс у первой записи
int i; // индекс сравниваемой записи

for (i = 1; i < size; i++) // начинаем со второй
{
// строго больше, поэтому при равенстве остаётся первая
if (data[i].score > data[maxIndex].score)
{
maxIndex = i; // запоминаем новый макс
}
}

return maxIndex;
}

/* Возвращает средний балл (size >= 1, деления на ноль нет) */
double calculateAverage(const Result data[], int size)
{
int sum = 0; // сумма баллов (не больше 100 * 100, int хватает)
int i; // индекс прибавляемой записи

for (i = 0; i < size; i++)
{
sum += data[i].score; // прибавляем очередной балл
}

// double делает деление вещ, иначе дробная часть потерялась бы
return (double)sum / size;
}

/* Считает скок записей с баллом не ниже 60 */
int countPassed(const Result data[], int size)
{
int count = 0; // счётчик зачтённых
int i; // индекс проверяемой записи

for (i = 0; i < size; i++)
{
if (data[i].score >= PASS_SCORE) // 60 тоже считается
{
count++;
}
}

return count;
}

/* Команда 2: выводит колво, среднее, зачтённых, мин и макс */
void showStatistics(const Result data[], int size)
{
if (size == 0) // пустой набор: не делим на ноль и не трогаем data[0]
{
printf("No data\n");
return;
}

printf("Количество: %d\n", size);
printf("Среднее: %.2f\n", calculateAverage(data, size)); // %.2f - два знака
printf("Зачтено: %d\n", countPassed(data, size));
printf("Минимум: ");
printRecord(data[findMinIndex(data, size)]); // запись по индексу мин
printf("Максимум: ");
printRecord(data[findMaxIndex(data, size)]); // запись по индексу макс
}

// задание вариант 5

/*
• Выводит записи с чётным id в исходном порядке
• const - массив только читаем, изменить его нельзя
*/
void performIndividualTask(const Result data[], int size)
{
int count = 0; // скок записей подошло
int i; // индекс проверяемой записи

if (size == 0) // записей вообще нет
{
printf("No data\n");
return;
}

for (i = 0; i < size; i++)
{
// остаток от деления на 2 равен 0 - код чётный
if (data[i].id % 2 == 0)
{
printRecord(data[i]);
count++; // запоминаем что хотя бы одна нашлась
}
}

if (count == 0) // записи есть, но все коды нечётные
{
printf("No matches\n");
}
}

// Сохранение

/*
• Сохраняет все записи в report.txt, по паре в строке
• Возвращает 1 если всё получилось и 0 при ошибке
*/
int saveResults(const Result data[], int size)
{
FILE *file; // указатель на открытый файл
int i; // индекс сохраняемой записи
int isCorrect = 1; // 1 - ошибок нет

// "w" - открываем на запись, старое содержимое стирается
// поэтому при повторном сохранении строки не дублируются
file = fopen(REPORT_FILE, "w");
if (file == NULL) // не удалось открыть
{
return 0;
}

// при size == 0 цикл не выполнится и получится пустой файл
for (i = 0; i < size && isCorrect; i++)
{
// fprintf возвращает отриц число если записать не удалось
if (fprintf(file, "%d %d\n", data[i].id, data[i].score) < 0)
{
isCorrect = 0;
}
}

// fclose возвращает не 0 если файл закрылся с ошибкой
if (fclose(file) != 0)
{
isCorrect = 0;
}

return isCorrect;
}
