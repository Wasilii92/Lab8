#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale>
#include <iostream>
using namespace std;

// Объявляем структуру для хранения данных о спортивных командах.
struct SportsTeam {
    char name[20];
    char city[20];
    int players;
    int points;
};
// Функция заполнения данных о командах
void inputTeam(SportsTeam* team, int size) {
    for (int i = 0; i < size; i++) {
        cout << "Введите название команды";
        scanf("%s", team[i].name);
        printf("Введите город команды: ");
        scanf("%s", team[i].city);
        printf("Введите количество игроков: ");
        scanf("%d", &team[i].players);
        printf("Введите количество очков: ");
        scanf("%d", &team[i].points);
        printf("\n");
    }
}
// Функция добавления новых команд в файл
void inputNewTeams(SportsTeam* team, int size) {
    const char* fileName = "teams.bin";
    FILE* file = fopen(fileName, "r+b");
    if (file == NULL) {
        printf("Ошибка при открытии файла\n");
        return;
    }

    // Чтение существующих команд из файла в буферный массив
    SportsTeam buffer[100];
    fread(buffer, sizeof(SportsTeam), size, file);

    // Перенос команд в позиции i в позиции i+2
    for (int i = size - 1; i >= 0; i--) {
        team[i + 2] = team[i];
    }

    // Ввод новых команд в начало массива
    for (int i = 0; i < 2; i++) {
        printf("Введите название команды %d: ", i + 1);
        scanf("%s", team[i].name);
        printf("Введите город команды %d: ", i + 1);
        scanf("%s", team[i].city);
        printf("Введите количество игроков команды %d: ", i + 1);
        scanf("%d", &team[i].players);
        printf("Введите количество очков команды %d: ", i + 1);
        scanf("%d", &team[i].points);
        printf("\n");
    }

    // Установка указателя файла в начало
    rewind(file);

    // Запись буферных команд в файл
    fwrite(buffer, sizeof(SportsTeam), size, file);

    // Запись новых команд в начало файла
    fwrite(team, sizeof(SportsTeam), 2, file);

    fclose(file);
}
// Функция для записи данных о командах в файл
void writeTeamDataToFile(const char* fileName, SportsTeam* team, int size) {
    FILE* file = fopen(fileName, "wb");
    if (file == NULL) {
        printf("Ошибка при открытии файла\n");
        return;
    }

    for (int i = 0; i < size; i++) {
        fwrite(&team[i], sizeof(SportsTeam), 1, file);
    }

    fclose(file);
}
// Функция чтения данных команд из файла
// Определение функции с именем readTeamDataFromFile. Эта функция принимает три аргумента:
// указатель на имя файла (типа const char*), указатель на массив структур SportsTeam и указатель на целочисленную переменную.
void readTeamDataFromFile(const char* fileName, SportsTeam* team, int* size) {

    // Открытие файла в двоичном режиме для чтения.
    FILE* file = fopen(fileName, "rb");
    // Проверка, успешно ли был открыт файл. Если переменная file равна NULL, файл не был открыт.
    if (file == NULL) {
        printf("Ошибка при открытии файла\n");
        return;
    }

    // Инициализация значения по указателю на размер массива структур (количество прочитанных команд) нулем.
    *size = 0;

    // Цикл продолжается до тех пор, пока функция fread успешно считывает элементы размером структуры SportsTeam.
    // Функция fread помещает прочитанные данные в текущий элемент массива команд (team[*size]).
    // Параметры fread: адрес элемента массива для записи, размер элемента, количество элементов для чтения и файловый указатель.
    while (fread(&team[*size], sizeof(SportsTeam), 1, file)) {
        (*size)++;  // Увеличение счетчика количества прочитанных команд.
    }

    // Закрытие файла после окончания чтения.
    fclose(file);
}
// Функция удаления команд с заданным минимальным количеством очков
void removeTeamsWithLessPoints(SportsTeam* team, int* size, int minPoints) {
    int i;
    int j = 0;

    // Проходим по всем элементам массива
    for (i = 0; i < *size; i++) {
        // Если команда набрала достаточно очков
        if (team[i].points >= minPoints) {
            // то мы сохраняем ее в текущей позиции j
            team[j++] = team[i];
        }
        // Если команда набрала меньше очков, мы просто пропускаем ее,
        // и она "удаляется" путем перезаписи следующими командами, которые набрали достаточно очков
    }

    // В конце мы обновляем размер массива, чтобы он соответствовал количеству команд, которые остались
    *size = j;
}
// Функция печати данных о командах 
void printTeamData(SportsTeam* team, int size) {

    for (int i = 0; i < size; i++) {
        printf("Название команды: %s\n", team[i].name);
        printf("Город команды: %s\n", team[i].city);
        printf("Количество игроков: %d\n", team[i].players);
        printf("Количество очков: %d\n", team[i].points);
        printf("\n");
    }
}
int main() {
    setlocale(LC_ALL, "RUS");
    const char* fileName = "teams.bin";// Имя файла для хранения данных
    SportsTeam team[100];// Массив структур для хранения информации о командах
    int size = 0;// Счетчик количества команд
    int minPoints;// Переменная для хранения мин. количества очков

    printf("Введите количество команд (максимум 100): ");
    scanf("%d", &size);

    inputTeam(team, size);
    writeTeamDataToFile(fileName, team, size);

    printf("Введите минимальное количество очков для удаления команд: ");
    scanf("%d", &minPoints);
    removeTeamsWithLessPoints(team, &size, minPoints);
    writeTeamDataToFile(fileName, team, size);

    printf("Введите новые команды:\n");
    inputNewTeams(team, size);
    writeTeamDataToFile(fileName, team, size + 2);
    
   
    readTeamDataFromFile(fileName, team, &size);
    
    printf("После чтения данных из файла:\n");
    printTeamData(team, size);

    return 0;
}