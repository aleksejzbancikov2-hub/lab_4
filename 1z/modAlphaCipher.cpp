/**
 * @file modAlphaCipher.cpp
 * @brief Реализация класса шифрования методом Гронсвельда
 * @details Содержит реализацию всех методов класса modAlphaCipher.
 *          Включает преобразование текста, валидацию данных и 
 *          алгоритмы шифрования/расшифрования.
 * @author Жбанчиков
 * @date 2025
 * @version 1.0
 */

#include "modAlphaCipher.h"
#include <iostream>
#include <algorithm>

using namespace std;

/**
 * @brief Глобальный конвертер для преобразования между std::string и std::wstring
 * 
 * Используется для работы с русскими символами в UTF-8 кодировке.
 * Обеспечивает корректное преобразование между многобайтовыми и широкими строками.
 */
wstring_convert<codecvt_utf8<wchar_t>, wchar_t> codec;

/**
 * @brief Конструктор с установкой ключа шифрования
 * @param skey Ключ шифрования в виде wide string
 * @throw cipher_error Если ключ невалиден
 * 
 * Инициализирует таблицу соответствия символов и выполняет валидацию ключа.
 * 
 * @see getValidKey
 */
modAlphaCipher::modAlphaCipher(const wstring& skey)
{
    // Инициализация таблицы соответствия символов их позициям в алфавите
    for(unsigned i = 0; i < numAlpha.size(); i++)
        alphaNum[numAlpha[i]] = i;
    
    // Валидация и преобразование ключа
    key = convert(getValidKey(skey));
}

/**
 * @brief Шифрует открытый текст
 * @param open_text Текст для шифрования
 * @return Зашифрованная строка в верхнем регистре
 * @throw cipher_error Если текст пуст или не содержит русских букв
 * 
 * Выполняет преобразование текста через алгоритм Гронсвельда.
 * Ключ применяется циклически к каждому символу текста.
 * 
 * @see getValidOpenText
 * @see convert
 */
wstring modAlphaCipher::encrypt(const wstring& open_text)
{
    // Валидация и преобразование открытого текста
    vector<int> work = convert(getValidOpenText(open_text));
    
    // Применение ключа шифрования к каждому символу
    for(unsigned i = 0; i < work.size(); i++)
        work[i] = (work[i] + key[i % key.size()]) % alphaNum.size();
    
    return convert(work);
}

/**
 * @brief Расшифровывает зашифрованный текст
 * @param cipher_text Текст для расшифрования
 * @return Исходный открытый текст
 * @throw cipher_error Если текст пуст или содержит недопустимые символы
 * 
 * Выполняет обратное преобразование для восстановления исходного текста.
 * Использует модульную арифметику для корректного обратного сдвига.
 * 
 * @see getValidCipherText
 * @see convert
 */
wstring modAlphaCipher::decrypt(const wstring& cipher_text)
{
    // Валидация шифртекста
    vector<int> work = convert(getValidCipherText(cipher_text));
    
    // Применение обратного преобразования с ключом
    for(unsigned i = 0; i < work.size(); i++)
        work[i] = (work[i] + alphaNum.size() - key[i % key.size()]) % alphaNum.size();
    
    return convert(work);
}

/**
 * @brief Преобразует строку в вектор числовых позиций
 * @param s Входная строка для преобразования
 * @return Вектор целых чисел, представляющих позиции символов в алфавите
 * 
 * Каждый символ строки заменяется его позицией в алфавите.
 * Использует предварительно инициализированную таблицу alphaNum.
 */
vector<int> modAlphaCipher::convert(const wstring& s)
{
    vector<int> result;
    for(auto c : s)
        result.push_back(alphaNum[c]);
    return result;
}

/**
 * @brief Преобразует вектор числовых позиций обратно в строку
 * @param v Вектор позиций символов в алфавите
 * @return Строка, восстановленная из числовых позиций
 * 
 * Выполняет обратное преобразование - из числовых позиций в текстовые символы.
 * Использует строку numAlpha для обратного преобразования.
 */
wstring modAlphaCipher::convert(const vector<int>& v)
{
    wstring result;
    for(auto i : v)
        result.push_back(numAlpha[i]);
    return result;
}

/**
 * @brief Преобразует строку к верхнему регистру
 * @param s Исходная строка
 * @return Строка в верхнем регистре
 * 
 * Преобразует русские строчные буквы в прописные,
 * включая специальную обработку для буквы Ё.
 * Не-русские символы остаются без изменений.
 */
wstring modAlphaCipher::to_upper(const wstring& s)
{
    wstring result;
    for(auto c : s) {
        if(c >= L'а' && c <= L'я')
            result.push_back(c - 32); // строчные -> прописные
        else if(c == L'ё')
            result.push_back(L'Ё');   // строчная ё -> прописная Ё
        else
            result.push_back(c);      // остальные символы без изменений
    }
    return result;
}

/**
 * @brief Проверяет и нормализует ключ шифрования
 * @param s Исходный ключ
 * @return Валидный ключ в верхнем регистре
 * @throw cipher_error Если ключ пуст или содержит недопустимые символы
 * 
 * Выполняет следующие проверки:
 * - Наличие ключа (не пустая строка)
 * - Соответствие символов русскому алфавиту
 * - Автоматическое преобразование строчных букв в прописные
 */
wstring modAlphaCipher::getValidKey(const wstring& s)
{
    if(s.empty())
        throw cipher_error("Пустой ключ");
    
    // Преобразование к верхнему регистру
    wstring tmp = to_upper(s);
    
    // Проверка на русские буквы
    for(auto c : tmp) {
        if(c < L'А' || (c > L'Я' && c != L'Ё'))
            throw cipher_error("Неправильный ключ: содержит недопустимые символы");
    }
    return tmp;
}

/**
 * @brief Проверяет и нормализует открытый текст
 * @param s Исходный открытый текст
 * @return Валидный открытый текст в верхнем регистре
 * @throw cipher_error Если текст пуст или не содержит русских букв
 * 
 * Фильтрует текст, оставляя только русские буквы и преобразуя их
 * к верхнему регистру. Игнорирует не-русские символы.
 */
wstring modAlphaCipher::getValidOpenText(const wstring& s)
{
    wstring tmp;
    
    // Фильтрация: оставляем только русские буквы и преобразуем к верхнему регистру
    for(auto c : s) {
        if((c >= L'А' && c <= L'Я') || c == L'Ё' || 
           (c >= L'а' && c <= L'я') || c == L'ё') {
            if(c >= L'а' && c <= L'я')
                tmp.push_back(c - 32); // строчные -> прописные
            else if(c == L'ё')
                tmp.push_back(L'Ё');   // строчная ё -> прописная Ё
            else
                tmp.push_back(c);      // прописные остаются как есть
        }
    }
    
    if(tmp.empty())
        throw cipher_error("Отсутствует текст");
    
    return tmp;
}

/**
 * @brief Проверяет валидность зашифрованного текста
 * @param s Зашифрованный текст для проверки
 * @return Валидный зашифрованный текст
 * @throw cipher_error Если текст пуст или содержит недопустимые символы
 * 
 * Проверяет что шифртекст содержит только русские прописные буквы,
 * включая букву Ё. Не допускает наличие других символов.
 */
wstring modAlphaCipher::getValidCipherText(const wstring& s)
{
    if(s.empty())
        throw cipher_error("Пустой текст");
    
    // Преобразование к верхнему регистру
    wstring tmp = to_upper(s);
    
    // Проверка что все символы - русские прописные буквы (включая Ё)
    for(auto c : tmp) {
        if((c < L'А' || c > L'Я') && c != L'Ё')
            throw cipher_error("Неправильно зашифрованный текст: содержит недопустимые символы");
    }
    
    return tmp;
}