#pragma once
#include <vector>
#include <memory>
#include <algorithm>
#include "Book.h"
#include "PictureBook.h"
#include "Magazine.h"
#include "FileHandler.h"
#include "InvalidBookException.h"
using namespace std;

class Library {
private:
    vector<shared_ptr<Book>> books;
    vector<shared_ptr<Magazine>> magazines;

public:
    // הוספה עם בדיקה
    void addBook(shared_ptr<Book> book) {
        if (book->getName().empty())
            throw InvalidBookException("Book name cannot be empty");
        if (book->getAuthor().empty())
            throw InvalidBookException("Author name cannot be empty");
        books.push_back(book);
    }

    void addMagazine(shared_ptr<Magazine> magazine) {
        magazines.push_back(magazine);
    }

    // הצגת כל האוסף
    void ShowCollection() const {
        cout << "=== Books ===" << endl;
        for (const auto& b : books)
            b->display();
        cout << "=== Magazines ===" << endl;
        for (const auto& m : magazines)
            m->ToString();
    }

    // סינון ספרי תמונות
    void ShowPictureBook() const {
        cout << "=== Picture Books ===" << endl;
        for (const auto& b : books) {
            const PictureBook* pb = dynamic_cast<const PictureBook*>(b.get());
            if (pb)
                pb->display();
        }
    }

    // סינון לפי שנה
    vector<shared_ptr<Book>> ShowBooksInYear(int year) const {
        vector<shared_ptr<Book>> result;
        copy_if(books.begin(), books.end(), back_inserter(result),
            [year](const shared_ptr<Book>& b) { return b->getYear() == year; });
        return result;
    }

    // מחיקה לפי שם
    void RemoveMagazinesFromYear(const string& magazineName) {
        magazines.erase(
            remove_if(magazines.begin(), magazines.end(),
                [&magazineName](const shared_ptr<Magazine>& m) {
                    return m->getName() == magazineName;
                }),
            magazines.end());
    }

    // שמירה לקובץ
    void SaveCollection(const string& filename) {
        FileHandler fh(filename);
        for (const auto& b : books)
            fh.write(b->getName());
        for (const auto& m : magazines)
            fh.write(m->getName());
    }
};
