#pragma once
#include <iostream>
#include <string>
using namespace std;

class Book {
protected:
    string name;
    string author;
    int year;
    string category;
    string level;

public:
    Book(const string& name, const string& author, int year, const string& category, const string& level)
        : name(name), author(author), year(year), category(category), level(level) {}

    // הצגת פרטי ספר
    virtual void display() const {
        cout << "Name: " << name << ", Author: " << author
            << ", Year: " << year << ", Category: " << category
            << ", Level: " << level << endl;
    }

    int getYear() const { return year; }
    string getName() const { return name; }
    string getAuthor() const { return author; }

    virtual ~Book() = default;
};
