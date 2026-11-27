#include "StudentResultsRegister.h"
#include <iostream>

int main() {
    StudentResultsRegister<Student> registerBook;
    std::size_t loaded = 0, rejected = 0;
    if (!registerBook.loadFromFile("students.txt", loaded, rejected)) {
        std::cerr << "ERROR: could not open students.txt\n";
        return 1;
    }

    std::cout << "Loaded records: " << loaded << "; rejected rows: " << rejected << '\n';
    const Student additional{"VU-DEMO-0001", "Sample New Student", 82.50};
    std::cout << "Adding demonstration record: "
              << (registerBook.add(additional) ? "SUCCESS" : "REJECTED") << '\n';

    auto byMark = [](const Student& a, const Student& b) { return a.mark < b.mark; };
    mergeSort(registerBook.records().data(), registerBook.size(), byMark);
    std::cout << "\nRecords sorted by mark (merge sort):\n";
    for (std::size_t i = 0; i < registerBook.size(); ++i) {
        const Student& s = registerBook.records().at(i);
        std::cout << s.registrationNumber << " | " << s.name << " | " << s.mark << '\n';
    }

    auto byRegistration = [](const Student& a, const Student& b) {
        return a.registrationNumber < b.registrationNumber;
    };
    insertionSort(registerBook.records().data(), registerBook.size(), byRegistration);
    const long long found = iterativeBinarySearch(
        registerBook.records().data(), registerBook.size(), std::string("VU-DEMO-0001"),
        [](const Student& s) { return s.registrationNumber; });
    std::cout << "\nBinary search for VU-DEMO-0001: "
              << (found >= 0 ? "FOUND" : "NOT FOUND") << '\n';

    if (!registerBook.saveToFile("students.txt")) {
        std::cerr << "ERROR: could not save students.txt\n";
        return 1;
    }
    std::cout << "Saved updated records to students.txt\n";
    return 0;
}
