#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <unordered_map>
#include <locale>
#include <windows.h> // Для SetConsoleCP и SetConsoleOutputCP
using namespace std;

// Часть 1: АЛГОРИТМ КМП (С ПОДДЕРЖКОЙ КИРИЛЛИЦЫ)

// Построение префикс-функции
vector<int> prefix_function(const wstring& s) {
    int n = s.length();
    vector<int> pi(n, 0);
    for (int i = 1; i < n; ++i) {
        int j = pi[i - 1];
        while (j > 0 && s[i] != s[j]) {
            j = pi[j - 1];
        }
        if (s[i] == s[j]) {
            ++j;
        }
        pi[i] = j;
    }
    return pi;
}

// Поиск всех вхождений образца в текст (КМП)
vector<int> kmp_search(const wstring& text, const wstring& pattern) {
    vector<int> result;
    if (pattern.empty()) return result;

    // Формируем строку вида: pattern + разделитель + text
    // Разделитель (например, символ '#') не должен встречаться в строках
    wstring concat = pattern + L'#' + text;
    vector<int> pi = prefix_function(concat);
    int m = pattern.length();

    for (int i = 0; i < concat.length(); ++i) {
        // Если длина префикса равна длине образца, значит нашли вхождение
        if (pi[i] == m) {
            // Вычисляем позицию начала вхождения в исходном тексте
            int pos = i - 2 * m;
            result.push_back(pos);
        }
    }
    return result;
}


// Часть 2: STL (ЧАСТОТНЫЙ СЛОВАРЬ СИМВОЛОВ)

void print_char_frequency(const wstring& text) {
    // Используем unordered_map для подсчета частоты символов
    unordered_map<wchar_t, int> freq;

    for (wchar_t c : text) {
        // Пропускаем пробелы и знаки препинания (опционально)
        if (iswalpha(c)) {
            freq[c]++;
        }
    }

    wcout << L"\n Частотный словарь символов (STL unordered_map) " << endl;
    for (const auto& pair : freq) {
        wcout << L"'" << pair.first << L"' : " << pair.second << endl;
    }
}

int main() {
    // Настройка консоли Windows для корректного вывода и ввода кириллицы (UTF-16)
    SetConsoleCP(1251);         // Кодировка ввода
    SetConsoleOutputCP(1251);   // Кодировка вывода
    setlocale(LC_ALL, "Russian");

    wstring text, pattern;

    cout << "Выберите способ ввода текста:" << endl;
    cout << "1. С клавиатуры" << endl;
    cout << "2. Из файла (text.txt)" << endl;
    cout << "Ваш выбор: ";
    int choice;
    cin >> choice;
    cin.ignore(); // Очистка буфера после ввода числа

    if (choice == 1) {
        wcout << L"Введите текст: ";
        getline(wcin, text);
    }
    else {
        wifstream file("text.txt");
        if (!file.is_open()) {
            cerr << "Ошибка: не удалось открыть файл text.txt!" << endl;
            return 1;
        }
        // Считываем весь файл в строку
        text.assign((istreambuf_iterator<wchar_t>(file)), istreambuf_iterator<wchar_t>());
        wcout << L"Текст успешно считан из файла." << endl;
        file.close();
    }

    wcout << L"Введите образец для поиска: ";
    getline(wcin, pattern);

    // Часть 1: Поиск КМП ---
    wcout << L"\n Результаты поиска КМП " << endl;
    vector<int> positions = kmp_search(text, pattern);

    if (positions.empty()) {
        wcout << L"Вхождения не найдены." << endl;
    }
    else {
        wcout << L"Найдено вхождений: " << positions.size() << endl;
        wcout << L"Позиции (индексы) вхождений: ";
        for (int pos : positions) {
            wcout << pos << L" ";
        }
        wcout << endl;
    }

    // Часть 2 и 3: Обработка через STL 
    print_char_frequency(text);

    return 0;
}