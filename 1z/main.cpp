/**
 * @file main.cpp
 * @brief Демонстрационная программа для тестирования шифра Гронсвельда
 * @details Содержит функции для тестирования работы класса modAlphaCipher
 *          с различными входными данными и обработкой исключений.
 * @author Жбанчиков
 * @date 2025
 * @version 1.0
 */

#include "modAlphaCipher.h"
#include <iostream>
#include <locale>
#include <codecvt>

using namespace std;

/**
 * @brief Преобразует std::string в std::wstring
 * @param str Строка для преобразования
 * @return Wide string в кодировке UTF-8
 * 
 * Используется для корректной работы с русскими символами.
 */
wstring string_to_wstring(const string& str) {
    wstring_convert<codecvt_utf8<wchar_t>> converter;
    return converter.from_bytes(str);
}

/**
 * @brief Преобразует std::wstring в std::string
 * @param wstr Wide string для преобразования
 * @return Строка в кодировке UTF-8
 * 
 * Используется для вывода wide string в стандартный поток.
 */
string wstring_to_string(const wstring& wstr) {
    wstring_convert<codecvt_utf8<wchar_t>> converter;
    return converter.to_bytes(wstr);
}

/**
 * @brief Тестирует работу шифра с заданными параметрами
 * @param Text Открытый текст для шифрования
 * @param key Ключ шифрования
 * @param destructCipherText Флаг для тестирования обработки ошибок (опционально)
 * 
 * Выполняет полный цикл шифрования и расшифрования:
 * 1. Проверяет входные данные
 * 2. Создает объект шифратора
 * 3. Шифрует текст
 * 4. При необходимости модифицирует шифртекст для тестирования ошибок
 * 5. Расшифровывает текст
 * 6. Выводит результаты
 * 
 * @note Если destructCipherText = true, модифицирует шифртекст для тестирования
 *       обработки некорректных данных при расшифровании.
 */
void check(const string& Text, const string& key, const bool destructCipherText = false)
{
    try {
        wstring cipherText;
        wstring decryptedText;
        wstring wText = string_to_wstring(Text);
        wstring wKey = string_to_wstring(key);
        
        // Проверка на пустые входные данные
        if (wText.empty() || wKey.empty()) {
            throw cipher_error("Текст или ключ не могут быть пустыми.");
        }

        // Создание шифратора и шифрование текста
        modAlphaCipher cipher(wKey);
        cipherText = cipher.encrypt(wText);
        
        // Модификация шифртекста для тестирования обработки ошибок
        if (destructCipherText && cipherText.length() > 1) {
            cipherText[1] = L'Я'; // Изменяем символ для теста
        }

        // Расшифрование текста
        decryptedText = cipher.decrypt(cipherText);
        
        // Вывод результатов
        cout << "Ключ = " << key << endl;
        cout << "Исходный текст: " << Text << endl;
        cout << "Зашифрованный текст: " << wstring_to_string(cipherText) << endl;
        cout << "Расшифрованный текст: " << wstring_to_string(decryptedText) << endl;
        cout << "---" << endl;
        
    } catch (const cipher_error& e) {
        // Обработка ошибок шифрования
        cerr << "Ошибка шифрования: " << e.what() << endl;
        cout << "---" << endl;
    } catch (const exception& e) {
        // Обработка общих исключений
        cerr << "Общая ошибка: " << e.what() << endl;
        cout << "---" << endl;
    }
}

/**
 * @brief Главная функция программы
 * @return Код возврата: 0 при успешном выполнении
 * 
 * Выполняет серию тестов шифра с различными входными данными:
 * - Корректные тексты и ключи
 * - Пустые ключи
 * - Тексты с цифрами и английскими буквами
 * - Намеренно испорченные шифртексты
 * 
 * Тестовые сценарии покрывают основные случаи использования
 * и обработку исключительных ситуаций.
 */
int main()
{
    try {
        // Установка локали для поддержки русского языка
        locale::global(locale(""));
    } catch (...) {
        // Игнорируем ошибки установки локали
    }
    
    cout << "Тестирование шифра:" << endl;
    cout << "===================" << endl;
    
    // Тест 1: Корректные данные
    check("ПРИВЕТ", "КЛЮЧ");
    
    // Тест 2: Длинный текст и ключ
    check("ЛАДАГРАНТА", "АВТОМОБИЛЬ");
    
    // Тест 3: Короткий ключ
    check("ШИФРОВАНИЕ", "КОД");
    
    // Тест 4: Пустой ключ (должен вызвать ошибку)
    check("ТЕСТ", "");
    
    // Тест 5: Текст с цифрами (должен вызвать ошибку)
    check("123", "КЛЮЧ");
    
    // Тест 6: Английский текст (должен вызвать ошибку)
    check("Hello", "KEY");
    
    // Тест 7: Намеренно испорченный шифртекст (должен вызвать ошибку)
    check("ТЕСТ", "КЛЮЧ", true);
    
    return 0;
}