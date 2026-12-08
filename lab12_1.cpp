// Лабораторна робота № 12.1. Бінарні файли
// Варіант 23
// Сформувати файл символів. Переписати в інший файл ті компоненти,
// які не входять у слово "геометрія". Вивести вміст результуючого файлу.

#include <iostream>
#include <fstream>
#include <string>
#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

// перетворює літеру (кодування Windows-1251) у малу
char toLowerLetter(char ch)
{
    unsigned char c = static_cast<unsigned char>(ch);
    if (c >= 'A' && c <= 'Z') return static_cast<char>(c + 32);
    if (c >= 0xC0 && c <= 0xDF) return static_cast<char>(c + 32); // А..Я -> а..я
    if (c == 0xB2) return static_cast<char>(0xB3);                 // І -> і
    return ch;
}

// перевіряє, чи входить символ у слово (без урахування регістру)
bool isInWord(char ch, const string& word)
{
    for (size_t i = 0; i < word.length(); i++)
        if (toLowerLetter(ch) == toLowerLetter(word[i]))
            return true;
    return false;
}

// вводить рядок символів з клавіатури
string inputText()
{
    string text;
    getline(cin, text);
    return text;
}

// записує кожен символ рядка як окрему компоненту бінарного файлу
bool createCharFile(const string& fileName, const string& text)
{
    ofstream f(fileName, ios::binary);
    if (!f)
        return false;
    for (size_t i = 0; i < text.length(); i++)
        f.write(&text[i], sizeof(char));
    return true;
}

// переписує з одного файлу в інший ті компоненти, які не входять у слово
bool copyCharsNotInWord(const string& srcName, const string& dstName, const string& word)
{
    ifstream src(srcName, ios::binary);
    ofstream dst(dstName, ios::binary);
    if (!src || !dst)
        return false;
    char c;
    while (src.read(&c, sizeof(char)))
        if (!isInWord(c, word))
            dst.write(&c, sizeof(char));
    return true;
}

// виводить вміст файлу символів на екран
bool printCharFile(const string& fileName)
{
    ifstream f(fileName, ios::binary);
    if (!f)
        return false;
    char c;
    while (f.read(&c, sizeof(char)))
        cout << c;
    cout << endl;
    return true;
}

int main()
{
#ifdef _WIN32
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
#endif
    const string word = "геометрія";
    string srcName, dstName;

    cout << "Ім'я вхідного файлу: ";
    cin >> srcName;
    cout << "Ім'я результуючого файлу: ";
    cin >> dstName;
    cin.ignore(); // прибираємо Enter після імені файлу

    cout << "Введіть рядок символів: ";
    string text = inputText();

    if (!createCharFile(srcName, text))
    {
        cout << "Помилка: не вдалося створити файл " << srcName << endl;
        return 1;
    }
    if (!copyCharsNotInWord(srcName, dstName, word))
    {
        cout << "Помилка: не вдалося опрацювати файли" << endl;
        return 1;
    }

    cout << "Вміст файлу " << dstName << ":" << endl;
    printCharFile(dstName);
    return 0;
}
