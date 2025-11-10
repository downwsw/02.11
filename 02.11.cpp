#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <chrono>
#include <set>
#include <locale>
#ifdef _WIN32 // Додано для викликів API Windows
#include <windows.h>
#endif

using namespace std;
using namespace chrono;

// Функція для простого шифрування/дешифрування (XOR cipher)
string encryptDecrypt(const string& text, char key = 'K') {
    string result = text;
    for (size_t i = 0; i < text.length(); i++) {
        result[i] = text[i] ^ key;
    }
    return result;
}

// Функція для створення файлу зі словами (зашифрованими)
void createWordsFile(const string& filename) {
    vector<string> words = {
        "програмування", "комп'ютер", "алгоритм", "функція", "змінна",
        "масив", "клавіатура", "монітор", "інтернет", "байт",
        "Processor", "keyboard", "display", "software", "hardware"
    };

    ofstream file(filename, ios::binary);
    if (file.is_open()) {
        for (const string& word : words) {
            string encrypted = encryptDecrypt(word);
            file << encrypted << endl;
        }
        file.close();
    }
}

// Функція для завантаження слів з файлу
vector<string> loadWords(const string& filename) {
    vector<string> words;
    ifstream file(filename);

    if (!file.is_open()) {
        // Якщо файл не існує, створюємо його
        createWordsFile(filename);
        file.open(filename);
    }

    string line;
    while (getline(file, line)) {
        if (!line.empty()) {
            string decrypted = encryptDecrypt(line);
            words.push_back(decrypted);
        }
    }
    file.close();

    return words;
}

// Функція для малювання шибениці
void drawHangman(int attempts) {
    cout << "\n";
    switch (attempts) {
    case 0:
        cout << "  +---+\n";
        cout << "  |   |\n";
        cout << "      |\n";
        cout << "      |\n";
        cout << "      |\n";
        cout << "      |\n";
        cout << "=========\n";
        break;
    case 1:
        cout << "  +---+\n";
        cout << "  |   |\n";
        cout << "  O   |\n";
        cout << "      |\n";
        cout << "      |\n";
        cout << "      |\n";
        cout << "=========\n";
        break;
    case 2:
        cout << "  +---+\n";
        cout << "  |   |\n";
        cout << "  O   |\n";
        cout << "  |   |\n";
        cout << "      |\n";
        cout << "      |\n";
        cout << "=========\n";
        break;
    case 3:
        cout << "  +---+\n";
        cout << "  |   |\n";
        cout << "  O   |\n";
        cout << " /|   |\n";
        cout << "      |\n";
        cout << "      |\n";
        cout << "=========\n";
        break;
    case 4:
        cout << "  +---+\n";
        cout << "  |   |\n";
        cout << "  O   |\n";
        cout << " /|\\  |\n";
        cout << "      |\n";
        cout << "      |\n";
        cout << "=========\n";
        break;
    case 5:
        cout << "  +---+\n";
        cout << "  |   |\n";
        cout << "  O   |\n";
        cout << " /|\\  |\n";
        cout << " /    |\n";
        cout << "      |\n";
        cout << "=========\n";
        break;
    case 6:
        cout << "  +---+\n";
        cout << "  |   |\n";
        cout << "  O   |\n";
        cout << " /|\\  |\n";
        cout << " / \\  |\n";
        cout << "      |\n";
        cout << "=========\n";
        break;
    }
}

// Функція для відображення поточного стану слова
void displayWord(const string& word, const set<char>& guessedLetters) {
    cout << "\nСлово: ";
    for (char c : word) {
        if (guessedLetters.find(tolower(c)) != guessedLetters.end()) {
            cout << c << " ";
        }
        else {
            cout << "_ ";
        }
    }
    cout << endl;
}

// Функція для перевірки, чи слово вгадано повністю
bool isWordGuessed(const string& word, const set<char>& guessedLetters) {
    for (char c : word) {
        if (guessedLetters.find(tolower(c)) == guessedLetters.end()) {
            return false;
        }
    }
    return true;
}

// Основна функція гри
void playGame() {
    const int MAX_ATTEMPTS = 6;
    const string WORDS_FILE = "words.dat";

    // Завантаження слів
    vector<string> words = loadWords(WORDS_FILE);

    if (words.empty()) {
        cout << "Помилка: не вдалося завантажити слова!\n";
        return;
    }

    // Вибір випадкового слова
    srand(time(0));
    string secretWord = words[rand() % words.size()];

    // Змінні для гри
    set<char> guessedLetters;
    set<char> wrongLetters;
    int wrongAttempts = 0;
    int totalAttempts = 0;

    // Засікаємо час початку гри
    auto startTime = high_resolution_clock::now();

    cout << "\n=== ГРА \"ШИБЕНИЦЯ\" ===\n";
    cout << "Вгадайте слово! У вас є " << MAX_ATTEMPTS << " спроб.\n";

    // Ігровий цикл
    while (wrongAttempts < MAX_ATTEMPTS && !isWordGuessed(secretWord, guessedLetters)) {
        drawHangman(wrongAttempts);
        displayWord(secretWord, guessedLetters);

        // Відображення використаних літер
        if (!wrongLetters.empty()) {
            cout << "Невірні літери: ";
            for (char c : wrongLetters) {
                cout << c << " ";
            }
            cout << endl;
        }

        cout << "\nСпроб залишилось: " << (MAX_ATTEMPTS - wrongAttempts) << endl;
        cout << "Введіть літеру: ";

        char guess;
        cin >> guess;
        guess = tolower(guess);

        // Перевірка на повторне введення
        if (guessedLetters.find(guess) != guessedLetters.end() ||
            wrongLetters.find(guess) != wrongLetters.end()) {
            cout << "\nВи вже вводили цю літеру! Спробуйте іншу.\n";
            continue;
        }

        totalAttempts++;

        // Перевірка літери
        string lowerWord = secretWord;
        transform(lowerWord.begin(), lowerWord.end(), lowerWord.begin(), ::tolower);

        if (lowerWord.find(guess) != string::npos) {
            guessedLetters.insert(guess);
            cout << "\n✓ Правильно!\n";
        }
        else {
            wrongLetters.insert(guess);
            wrongAttempts++;
            cout << "\n✗ Немає такої літери!\n";
        }
    }

    // Засікаємо час закінчення гри
    auto endTime = high_resolution_clock::now();
    auto duration = duration_cast<seconds>(endTime - startTime);

    // Фінальний результат
    drawHangman(wrongAttempts);

    if (isWordGuessed(secretWord, guessedLetters)) {
        cout << "\n ВІТАЄМО! Ви вгадали слово: " << secretWord << "\n";
    }
    else {
        cout << "\n ГРА ЗАКІНЧЕНА! Слово було: " << secretWord << "\n";
    }

    // Статистика гри
    cout << "\n=== СТАТИСТИКА ГРИ ===\n";
    cout << "Час гри: " << duration.count() << " секунд\n";
    cout << "Кількість спроб: " << totalAttempts << endl;
    cout << "Шукане слово: " << secretWord << endl;
    cout << "Вгадані літери: ";
    for (char c : guessedLetters) {
        cout << c << " ";
    }
    cout << endl;
    cout << "Невірні літери: ";
    for (char c : wrongLetters) {
        cout << c << " ";
    }
    cout << endl;
    cout << "======================\n";
}

int main() {
#ifdef _WIN32
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
#endif
    setlocale(LC_ALL, "");

    char playAgain;
    do {
        playGame();

        cout << "\nХочете зіграти ще раз? (y/n): ";
        cin >> playAgain;

    } while (tolower(playAgain) == 'y');

    cout << "\nДякуємо за гру!\n";

    return 0;
}