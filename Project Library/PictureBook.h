#pragma once
#include "Book.h"

class PictureBook : public Book {
private:
    string illustratorName;
    string illustrationType;

public:
    PictureBook(const string& name, const string& author, int year, const string& category,
        const string& level, const string& illustratorName, const string& illustrationType)
        : Book(name, author, year, category, level),
        illustratorName(illustratorName), illustrationType(illustrationType) {}

    // הצגת פרטים נוספים
    void display() const override {
        Book::display();
        cout << "Illustrator: " << illustratorName << ", Type: " << illustrationType << endl;
    }
};
