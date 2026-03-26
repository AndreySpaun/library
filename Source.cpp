#include <iostream>
#include <cstring>
#include <cstdio>

using namespace std;

#define MAX_TITLE 100
#define MAX_BOOKS 1000

#define _CRT_SECURE_NO_WARNINGS


struct Book
{
    char title[MAX_TITLE];
    char author[MAX_TITLE];
    int year;
};

Book library[MAX_BOOKS];
int bookCount = 0;

// додавання
void addBook()
{
    if (bookCount >= MAX_BOOKS)
    {
        cout << "Library is full!\n";
        return;
    }

    cin.ignore();

    cout << "Title: ";
    cin.getline(library[bookCount].title, MAX_TITLE);

    cout << "Author: ";
    cin.getline(library[bookCount].author, MAX_TITLE);

    cout << "Year: ";
    cin >> library[bookCount].year;

    bookCount++;
}

// вивод
void showBooks()
{
    if (bookCount == 0)
    {
        cout << "No books!\n";
        return;
    }

    for (int i = 0; i < bookCount; i++)
    {
        cout << i << ") "
            << library[i].title << " | "
            << library[i].author << " | "
            << library[i].year << endl;
    }
}

// видалення
void deleteBook(int index)
{
    if (index < 0 || index >= bookCount)
    {
        cout << "Wrong index!\n";
        return;
    }

    for (int i = index; i < bookCount - 1; i++)
    {
        library[i] = library[i + 1];
    }

    bookCount--;
}

// збереження
void saveToFile()
{
    FILE* f;
    fopen_s(&f, "library.dat", "wb");

    fwrite(&bookCount, sizeof(int), 1, f);
    fwrite(library, sizeof(Book), bookCount, f);

    fclose(f);
}

// завантаження
void loadFromFile()
{
    FILE* f;
    fopen_s(&f, "library.dat", "rb");

    if (!f)
    {
        cout << "File not found!\n";
        return;
    }

    fread(&bookCount, sizeof(int), 1, f);
    fread(library, sizeof(Book), bookCount, f);

    fclose(f);
}

// Меню
int main()
{
    int choice;

    do
    {
        cout << "\n1.Add\n2.Delete\n3.Show\n4.Save\n5.Load\n0.Exit\n";
        cin >> choice;

        switch (choice)
        {
        case 1:
            addBook();
            break;

        case 2:
        {
            int index;
            cout << "Index: ";
            cin >> index;
            deleteBook(index);
            break;
        }

        case 3:
            showBooks();
            break;

        case 4:
            saveToFile();
            break;

        case 5:
            loadFromFile();
            break;
        }

    } while (choice != 0);

    return 0;
}