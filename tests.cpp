#include "StudentResultsRegister.h"
#include <iostream>
#include <limits>
#include <string>

static int failures = 0;
static void check(const std::string& id, bool condition, const std::string& detail) {
    std::cout << id << ": " << (condition ? "PASS" : "FAIL") << " - " << detail << '\n';
    if (!condition) ++failures;
}

int main() {
    StudentResultsRegister<Student> reg;
    check("T1", reg.empty() && !reg.remove("missing") && reg.find("missing") == nullptr,
          "empty register rejects removal/search safely");

    Student a{"VU001", "Amina", 78.0};
    check("T2", reg.add(a) && reg.size() == 1, "one valid record is inserted");
    check("T3", !reg.add(a) && reg.size() == 1, "duplicate registration number rejected");
    check("T4", !reg.add(Student{"VU002", "Bad mark", 101.0}), "mark above 100 rejected");

    reg.add(Student{"VU002", "Brian", 61.0});
    reg.add(Student{"VU003", "Cathy", 91.0});
    check("T5", reg.remove("VU001") && reg.find("VU001") == nullptr,
          "first record removed");
    check("T6", reg.remove("VU003") && reg.size() == 1,
          "last record removed");

    reg.add(Student{"VU003", "Cathy", 91.0});
    reg.add(Student{"VU004", "Derrick", 61.0}); // duplicate marks for stability check
    auto byMark = [](const Student& x, const Student& y) { return x.mark < y.mark; };

    Student copyData[4] = {a, Student{"VU002", "Brian", 61.0},
                           Student{"VU003", "Cathy", 91.0},
                           Student{"VU004", "Derrick", 61.0}};
    Student insertionData[4];
    Student reverseData[4];
    for (int i = 0; i < 4; ++i) {
        insertionData[i] = copyData[i];
        reverseData[i] = copyData[3 - i];
    }
    insertionSort(insertionData, 4, byMark);
    check("T7", insertionData[0].mark <= insertionData[1].mark &&
                   insertionData[1].mark <= insertionData[2].mark &&
                   insertionData[2].mark <= insertionData[3].mark,
          "insertion sort orders mixed input");
    mergeSort(reverseData, 4, byMark);
    check("T8", reverseData[0].mark <= reverseData[1].mark &&
                   reverseData[1].mark <= reverseData[2].mark &&
                   reverseData[2].mark <= reverseData[3].mark,
          "merge sort orders reversed input");
    check("T9", insertionData[0].registrationNumber == "VU002" &&
                   insertionData[1].registrationNumber == "VU004",
          "insertion sort preserves order of equal marks");
    mergeSort(copyData, 4, byMark);
    check("T10", copyData[0].registrationNumber == "VU002" &&
                    copyData[1].registrationNumber == "VU004",
          "merge sort preserves order of equal marks");

    auto byReg = [](const Student& x, const Student& y) {
        return x.registrationNumber < y.registrationNumber;
    };
    Student searchData[3] = {Student{"VU001", "A", 50}, Student{"VU003", "C", 70},
                             Student{"VU002", "B", 60}};
    mergeSort(searchData, 3, byReg);
    const long long found = iterativeBinarySearch(searchData, 3, std::string("VU002"),
        [](const Student& x) { return x.registrationNumber; });
    const long long absent = iterativeBinarySearch(searchData, 3, std::string("VU999"),
        [](const Student& x) { return x.registrationNumber; });
    check("T11", found >= 0 && searchData[found].registrationNumber == "VU002",
          "binary search finds present key on sorted records");
    check("T12", absent == -1, "binary search reports absent key");

    DynamicArray<int> original;
    original.pushBack(10); original.pushBack(20);
    DynamicArray<int> deepCopy(original);
    original.at(0) = 99;
    check("T13", deepCopy.at(0) == 10 && original.at(0) == 99,
          "copy constructor performs an independent deep copy");
    int ignored = 0;
    check("T14", !original.tryGet(20, ignored), "out-of-range access is rejected safely");


    Student alreadySorted[3] = {Student{"VU010", "First", 10},
                                Student{"VU020", "Second", 20},
                                Student{"VU030", "Third", 30}};
    insertionSort(alreadySorted, 3, byMark);
    check("T15", alreadySorted[0].mark == 10 && alreadySorted[2].mark == 30,
          "insertion sort handles already-sorted input");
    mergeSort(alreadySorted, 3, byMark);
    check("T16", alreadySorted[0].mark == 10 && alreadySorted[2].mark == 30,
          "merge sort handles already-sorted input");

    StudentResultsRegister<Student> fileRegister;
    std::size_t loaded = 0, rejected = 0;
    const bool fileOpened = fileRegister.loadFromFile("students.txt", loaded, rejected);
    check("T17", fileOpened && loaded == 10 && rejected == 0 && fileRegister.size() == 10,
          "loads ten valid records from the supplied text file");
    check("T18", !reg.add(Student{"VU005", "Not a number", std::numeric_limits<double>::quiet_NaN()}),
          "non-finite mark rejected safely");

    std::cout << "\nTEST SUMMARY: " << (18 - failures) << "/18 passed; "
              << failures << " failed.\n";
    return failures == 0 ? 0 : 1;
}
