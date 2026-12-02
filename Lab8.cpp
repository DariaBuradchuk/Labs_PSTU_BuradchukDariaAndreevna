#define _CRT_SECURE_NO_WARNINGS
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_NAME "people.bin"

struct Person
{
    char surname[50];
    char name[50];
    char patronymic[50];
    char address[100];
    char phone[20];
    int age;
};


void inputPerson(struct Person* p)
{
    printf("Фамилия: ");   scanf("%49s", p->surname);
    printf("Имя: ");       scanf("%49s", p->name);
    printf("Отчество: ");  scanf("%49s", p->patronymic);
    printf("Адрес: ");     scanf("%99s", p->address);
    printf("Телефон: ");   scanf("%19s", p->phone);
    printf("Возраст: ");   scanf("%d", &p->age);
}


void printPerson(struct Person* p, int num) {
    printf("%d) %s %s %s | %s | %s | %d лет\n",
        num, p->surname, p->name, p->patronymic,
        p->address, p->phone, p->age);
}


void createFile()
{
    FILE* f = fopen(FILE_NAME, "wb");
    if (!f)
    {
        printf("Ошибка открытия файла!\n"); return;
    }

    int n, i;
    struct Person p;

    printf("Сколько записей? ");
    scanf("%d", &n);

    for (i = 0; i < n; i++)
    {
        printf("\nЗапись %d:\n", i + 1);
        inputPerson(&p);
        fwrite(&p, sizeof(struct Person), 1, f);
    }
    fclose(f);
    printf("Файл создан.\n");
}


void printFile()
{
    FILE* f = fopen(FILE_NAME, "rb");
    if (!f)
    {
        printf("Ошибка открытия файла!\n"); return;
    }

    struct Person p;
    int i = 1;

    printf("\n--- Содержимое файла ---\n");
    while (fread(&p, sizeof(struct Person), 1, f) == 1)
    {
        printPerson(&p, i++);
    }
    if (i == 1) printf("Файл пуст.\n");
    fclose(f);
}

int findByAge(struct Person* p, int age)
{
    return p->age == age;
}


void deleteByAge()
{
    FILE* f = fopen(FILE_NAME, "rb");
    FILE* tmp = fopen("tmp.bin", "wb");
    if (!f || !tmp)
    {
        printf("Ошибка открытия файла!\n"); return;
    }

    int age, count = 0;
    struct Person p;

    printf("Какой возраст удалить? ");
    scanf("%d", &age);


    while (fread(&p, sizeof(struct Person), 1, f) == 1)
    {
        if (findByAge(&p, age))
        {
            count++;
        }
        else
        {
            fwrite(&p, sizeof(struct Person), 1, tmp);
        }
    }
    fclose(f);
    fclose(tmp);

    remove(FILE_NAME);
    rename("tmp.bin", FILE_NAME);

    printf("Удалено записей: %d\n", count);
}


int findByNumber(int currentNum, int number)
{
    return currentNum == number;
}

void addAfterNumber()
{
    FILE* f = fopen(FILE_NAME, "rb");
    FILE* tmp = fopen("tmp.bin", "wb");
    if (!f || !tmp)
    {
        printf("Ошибка открытия файла!\n"); return;
    }

    int number, i = 1, found = 0;
    struct Person p, newP;

    printf("После какого номера добавить? ");
    scanf("%d", &number);

    printf("Данные новой записи:\n");
    inputPerson(&newP);


    while (fread(&p, sizeof(struct Person), 1, f) == 1)
    {
        fwrite(&p, sizeof(struct Person), 1, tmp);
        if (findByNumber(i, number))
        {
            fwrite(&newP, sizeof(struct Person), 1, tmp);
            found = 1;
        }
        i++;
    }
    fclose(f);
    fclose(tmp);

    remove(FILE_NAME);
    rename("tmp.bin", FILE_NAME);

    if (found) printf("Запись добавлена.\n");
    else       printf("Номер %d не найден.\n", number);
}

int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    int choice;
    while (1)
    {
        printf("\n1-Создать  2-Печать  3-Удалить по возрасту"
            "  4-Добавить после номера  0 - Выход\nВыбор: ");
        scanf("%d", &choice);

        if (choice == 1) createFile();
        else if (choice == 2) printFile();
        else if (choice == 3) deleteByAge();
        else if (choice == 4) addAfterNumber();
        else if (choice == 0) break;
        else printf("Неверный выбор.\n");
    }
    return 0;
}