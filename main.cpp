#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

// 1.3 - считаем слова
int maxWords(std::vector<std::string> sentences) {
    int maxCount = 0;

    for (std::string s : sentences) {
        int count = 1;
        for (char c : s) {
            if (c == ' ') {
                count++;
            }
        }
        maxCount = std::max(maxCount, count);
    }
    return maxCount;
}

// 2.1 палиндромы
bool isPalindrome(std::string s) {
    std::string cleaned = "";
    // зачищаем пробелы
    for (char c : s) {
        if (c != ' ') {
            cleaned += c;
        }
    }

    int left = 0;
    int right = cleaned.size() - 1;
    while (left < right) {
        if (cleaned[left] != cleaned[right]) {
            return false;
        }
        left++;
        right--;
    }
    return true;
}

// 3 пипяо
// Подсчёт очков слова
// сопоставление буквы с индексом происходит как "с - 'a'" потому что в ascii буква друг за другом
int getScore(std::string word, std::vector<int>& score) {
    int total = 0;
    for (char c : word) {
        total += score[c - 'a'];
    }
    return total;
}

// проверяем можно ли составить слово из данных букв
bool canForm(std::string word, std::vector<int> lettersCount) {
    for (char c : word) {
        if (lettersCount[c - 'a'] == 0) {
            return false;
        }
        lettersCount[c - 'a']--;
    }
    return true;
}

// вычисляем максимальное количество очков
int maxScoreWords(std::vector<std::string> words, std::vector<char> letters, std::vector<int> score) {
    // Подсчёт доступных букв
    std::vector<int> lettersCount(26, 0);
    for (char c : letters) {
        lettersCount[c - 'a']++;
    }

    int maxScore = 0;

    // перебор всех слов
    for (std::string word : words) {
        if (canForm(word, lettersCount)) {
            int scr = getScore(word, score);
            maxScore = std::max(maxScore, scr);
        }
    }

    return maxScore;
}

int main() {
    // 1.3
    std::vector<std::string> sentences = {
        "lets count",
        "how many words",
        "are there actually hidden"
    };
    std::cout << "Sentences:" << std::endl;
    for (std::string i : sentences)
    {
        std::cout<< i << std::endl;
    }
    std::cout << "Max words in sentences: " << maxWords(sentences) << std::endl;
    std::cout << std::endl;

    // 2.1
    std::string s = "never odd or even";
    std::cout << "Words for palindrome:" << std::endl;
    std::cout << s << std::endl;
    if (isPalindrome(s)) {
        std::cout << "Palindrome: true" << std::endl;
    } else {
        std::cout << "Palindrome: false" << std::endl;
    }
    std::cout << std::endl;

    // 3
    std::vector<std::string> words = {"dog", "cat", "dad", "good"};
    std::vector<char> letters = {'a','a','c','d','d','d','g','o','o'};
    std::vector<int> score(26, 1); // каждая буква = 1 очко, можно ввести любую ценность

    std::cout << "Max score: " << maxScoreWords(words, letters, score);

    return 0;
}