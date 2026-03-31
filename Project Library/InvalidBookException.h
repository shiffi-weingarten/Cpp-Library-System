#pragma once
#include <exception>
#include <string>
using namespace std;

class InvalidBookException : public exception {
private:
    string message;

public:
    InvalidBookException(const string& msg) : message(msg) {}

    // החזרת הודעת שגיאה
    const char* what() const noexcept override {
        return message.c_str();
    }
};
