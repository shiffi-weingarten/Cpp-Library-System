#pragma once
#include <iostream>
#include <string>
using namespace std;

class Magazine {
private:
    string name;
    int issueNumber;
    string publishDate;
    string* publishers;
    int maxSize;
    int currentSize;

public:
    Magazine(const string& name, int issueNumber, const string& publishDate, int maxSize)
        : name(name), issueNumber(issueNumber), publishDate(publishDate),
        maxSize(maxSize), currentSize(0) {
        publishers = new string[maxSize];
    }

    // שחרור זיכרון
    ~Magazine() { delete[] publishers; }

    // העתקה עמוקה
    Magazine(const Magazine& other)
        : name(other.name), issueNumber(other.issueNumber), publishDate(other.publishDate),
        maxSize(other.maxSize), currentSize(other.currentSize) {
        publishers = new string[maxSize];
        for (int i = 0; i < currentSize; i++)
            publishers[i] = other.publishers[i];
    }

    // השמת העתקה
    Magazine& operator=(const Magazine& other) {
        if (this == &other) return *this;
        delete[] publishers;
        name = other.name;
        issueNumber = other.issueNumber;
        publishDate = other.publishDate;
        maxSize = other.maxSize;
        currentSize = other.currentSize;
        publishers = new string[maxSize];
        for (int i = 0; i < currentSize; i++)
            publishers[i] = other.publishers[i];
        return *this;
    }

    // העברת בעלות
    Magazine(Magazine&& other) noexcept
        : name(move(other.name)), issueNumber(other.issueNumber),
        publishDate(move(other.publishDate)), publishers(other.publishers),
        maxSize(other.maxSize), currentSize(other.currentSize) {
        other.publishers = nullptr;
        other.currentSize = 0;
    }

    // השמת העברה
    Magazine& operator=(Magazine&& other) noexcept {
        if (this == &other) return *this;
        delete[] publishers;
        name = move(other.name);
        issueNumber = other.issueNumber;
        publishDate = move(other.publishDate);
        publishers = other.publishers;
        maxSize = other.maxSize;
        currentSize = other.currentSize;
        other.publishers = nullptr;
        other.currentSize = 0;
        return *this;
    }

    // הוספה עם הרחבה
    void addPublisher(const string& publisher) {
        if (currentSize == maxSize) {
            maxSize *= 2;
            string* temp = new string[maxSize];
            for (int i = 0; i < currentSize; i++)
                temp[i] = publishers[i];
            delete[] publishers;
            publishers = temp;
        }
        publishers[currentSize++] = publisher;
    }

    string* getPublishers() const { return publishers; }
    int getPublishersCount() const { return currentSize; }
    string getName() const { return name; }

    // הדפסת פרטי מגזין
    void ToString() const {
        cout << "Magazine: " << name << ", Issue: " << issueNumber
            << ", Date: " << publishDate << endl;
        cout << "Publishers: ";
        for (int i = 0; i < currentSize; i++)
            cout << publishers[i] << (i < currentSize - 1 ? ", " : "");
        cout << endl;
    }
};
