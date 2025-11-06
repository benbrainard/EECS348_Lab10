#include <iostream>
#include <fstream>
#include <string>

bool isValidDouble(const std::string& str) {
    if (str.empty()) return false;

    int i = 0;
    int len = str.length();
    bool hasDigit = false;
    int decimalCount = 0;

    if (str[i] == '+' || str[i] == '-') i++;
    if (i >= len) return false; // only + or - is invalid

    for (; i < len; i++) {
        char c = str[i];
        if (c == '.') {
            decimalCount++;
            if (decimalCount > 1) return false;
            if (i == 0 || i == len - 1) return false; // no digits before or after dot
            if (!isdigit(str[i - 1]) || !isdigit(str[i + 1])) return false;
        }
        else if (c >= '0' && c <= '9') {
            hasDigit = true;
        }
        else {
            return false;
        }
    }
    return hasDigit;
}

std::string stripSign(const std::string& s, int& sign) {
    sign = 1;
    if (!s.empty() && (s[0] == '+' || s[0] == '-')) {
        if (s[0] == '-') sign = -1;
        return s.substr(1);
    }
    return s;
}

int maxLen(int a, int b) {
    return (a > b) ? a : b;
}

std::string addPositiveStrings(std::string a, std::string b) {
    while (a.length() < b.length()) a = '0' + a;
    while (b.length() < a.length()) b = '0' + b;

    std::string res = "";
    int carry = 0;

    for (int i = a.length() - 1; i >= 0; i--) {
        int sum = (a[i] - '0') + (b[i] - '0') + carry;
        carry = sum / 10;
        res = char('0' + (sum % 10)) + res;
    }
    if (carry) res = '1' + res;

    while (res.length() > 1 && res[0] == '0') res.erase(0, 1);
    return res;
}

std::string subtractPositiveStrings(std::string a, std::string b) {
    while (b.length() < a.length()) b = '0' + b;

    std::string res = "";
    int borrow = 0;

    for (int i = a.length() - 1; i >= 0; i--) {
        int diff = (a[i] - '0') - (b[i] - '0') - borrow;
        if (diff < 0) {
            diff += 10;
            borrow = 1;
        }
        else {
            borrow = 0;
        }
        res = char('0' + diff) + res;
    }

    while (res.length() > 1 && res[0] == '0') res.erase(0, 1);
    return res;
}

std::string addStringNumbers(std::string num1, std::string num2) {
    int sign1, sign2;
    num1 = stripSign(num1, sign1);
    num2 = stripSign(num2, sign2);

    size_t pos1 = num1.find('.');
    size_t pos2 = num2.find('.');
    std::string int1 = (pos1 != std::string::npos) ? num1.substr(0, pos1) : num1;
    std::string frac1 = (pos1 != std::string::npos) ? num1.substr(pos1 + 1) : "";

    std::string int2 = (pos2 != std::string::npos) ? num2.substr(0, pos2) : num2;
    std::string frac2 = (pos2 != std::string::npos) ? num2.substr(pos2 + 1) : "";

    int maxFrac = maxLen(frac1.length(), frac2.length());
    while (frac1.length() < (size_t)maxFrac) frac1 += '0';
    while (frac2.length() < (size_t)maxFrac) frac2 += '0';

    std::string whole1 = int1 + frac1;
    std::string whole2 = int2 + frac2;

    std::string result;
    int resultSign = 1;

    if (sign1 == sign2) {
        result = addPositiveStrings(whole1, whole2);
        resultSign = sign1;
    }
    else {
        if (whole1 == whole2) return "0";
        if (whole1.length() > whole2.length() || (whole1.length() == whole2.length() && whole1 > whole2)) {
            result = subtractPositiveStrings(whole1, whole2);
            resultSign = sign1;
        }
        else {
            result = subtractPositiveStrings(whole2, whole1);
            resultSign = sign2;
        }
    }

    if (maxFrac > 0) {
        if (result.length() <= (size_t)maxFrac) {
            while (result.length() < (size_t)maxFrac) result = '0' + result;
            result = "0." + result;
        }
        else {
            result.insert(result.length() - maxFrac, ".");
        }
    }

    if (result.find('.') != std::string::npos) {
        while (!result.empty() && result.back() == '0') result.pop_back();
        if (!result.empty() && result.back() == '.') result.pop_back();
    }

    if (resultSign < 0 && result != "0")
        result = "-" + result;

    return result;
}

void loadAndAddNumbers(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Failed to open file.\n";
        return;
    }

    std::string line;
    while (std::getline(file, line)) {
        while (!line.empty() && (line[0] == ' ' || line[0] == '\t')) line.erase(0, 1);
        while (!line.empty() && (line.back() == ' ' || line.back() == '\t')) line.pop_back();
        if (line.empty()) continue;

        size_t spacePos = line.find(' ');
        if (spacePos == std::string::npos) {
            std::cout << "Invalid input format: " << line << "\n";
            continue;
        }

        std::string num1 = line.substr(0, spacePos);
        std::string num2 = line.substr(spacePos + 1);

        if (!isValidDouble(num1) || !isValidDouble(num2)) {
            std::cout << "Invalid number format: " << line << "\n";
            continue;
        }

        std::string sum = addStringNumbers(num1, num2);
        std::cout << num1 << " + " << num2 << " = " << sum << "\n";
    }
}

int main() {
    std::string filename;
    std::cout << "Enter the filename: ";
    std::cin >> filename;
    loadAndAddNumbers(filename);
    return 0;
}
