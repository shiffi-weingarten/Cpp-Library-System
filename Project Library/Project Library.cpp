#include <iostream>
#include "Library.h"
using namespace std;

int main() {
    Library library;

    // יצירת ספרים
    try {
        auto b1 = make_shared<Book>("The Little Prince", "Antoine de Saint-Exupery", 1943, "Reading", "Children");
        auto b2 = make_shared<Book>("Harry Potter", "J.K. Rowling", 1997, "Reading", "Children");
        auto b3 = make_shared<Book>("Calculus", "James Stewart", 2015, "Study", "Adults");
        auto pb1 = make_shared<PictureBook>("Maus", "Art Spiegelman", 1991, "Reading", "Adults", "Art Spiegelman", "Comics");
        auto pb2 = make_shared<PictureBook>("The Very Hungry Caterpillar", "Eric Carle", 1969, "Reading", "Toddlers", "Eric Carle", "Regular");

        library.addBook(b1);
        library.addBook(b2);
        library.addBook(b3);
        library.addBook(pb1);
        library.addBook(pb2);
    }
    catch (const InvalidBookException& e) {
        cout << "Invalid book: " << e.what() << endl;
    }

    // יצירת מגזינים
    auto mag1 = make_shared<Magazine>("National Geographic", 1, "2023-01", 3);
    mag1->addPublisher("National Geographic Society");
    mag1->addPublisher("Fox Corporation");

    auto mag2 = make_shared<Magazine>("Time", 5, "2023-05", 2);
    mag2->addPublisher("Time USA LLC");

    auto mag3 = make_shared<Magazine>("National Geographic", 2, "2023-02", 2);
    mag3->addPublisher("National Geographic Society");

    library.addMagazine(mag1);
    library.addMagazine(mag2);
    library.addMagazine(mag3);

    // הצגת כל האוסף
    cout << "\n--- Full Collection ---" << endl;
    library.ShowCollection();

    // הצגת ספרי תמונות
    cout << "\n--- Picture Books ---" << endl;
    library.ShowPictureBook();

    // הצגת ספרים משנה מסוימת
    cout << "\n--- Books from 1997 ---" << endl;
    vector<shared_ptr<Book>> booksFrom1997 = library.ShowBooksInYear(1997);
    for (const auto& b : booksFrom1997)
        b->display();

    // מחיקת מגזינים לפי שם
    cout << "\n--- Removing all National Geographic issues ---" << endl;
    library.RemoveMagazinesFromYear("National Geographic");

    // שמירה לקובץ
    cout << "\n--- Saving to file ---" << endl;
    try {
        library.SaveCollection("library.txt");
        cout << "Saved successfully!" << endl;
    }
    catch (const runtime_error& e) {
        cout << "Error saving file: " << e.what() << endl;
    }

    return 0;
}
