#include <iostream>
#include <vector>
#include <algorithm>
#include <chrono>
using namespace std;
using namespace std::chrono;

const int TABLE_SIZE = 10;

// -------- Student Structure --------
struct Student {
    string id;
    string name;
};

// -------- Hash Function (convert string → int) --------
int hashFunction(string key) {
    int sum = 0;
    for (char c : key)
        sum += c;
    return sum % TABLE_SIZE;
}

// -------- Linear Search --------
int linearSearch(vector<Student>& students, string key) {
    for (int i = 0; i < students.size(); i++) {
        if (students[i].id == key)
            return i;
    }
    return -1;
}

// -------- Binary Search --------
int binarySearch(vector<Student>& students, string key) {
    int left = 0, right = students.size() - 1;
    while (left <= right) {
        int mid = (left + right) / 2;
        if (students[mid].id == key)
            return mid;
        else if (students[mid].id < key)
            left = mid + 1;
        else
            right = mid - 1;
    }
    return -1;
}

// -------- Insert Hash --------
void insertHash(vector<vector<Student>>& hashTable, Student s) {
    int index = hashFunction(s.id);
    hashTable[index].push_back(s);
}

// -------- Hash Search --------
Student* hashSearch(vector<vector<Student>>& hashTable, string key) {
    int index = hashFunction(key);

    for (auto &s : hashTable[index]) {
        if (s.id == key)
            return &s;
    }
    return nullptr;
}

// -------- Delete from Hash --------
void deleteFromHash(vector<vector<Student>>& hashTable, string key) {
    int index = hashFunction(key);

    for (auto it = hashTable[index].begin(); it != hashTable[index].end(); it++) {
        if (it->id == key) {
            hashTable[index].erase(it);
            return;
        }
    }
}

// -------- Update Student --------
void updateStudent(vector<Student>& students, vector<vector<Student>>& hashTable, string id) {
    cout << "\n----- UPDATE STUDENT ------\n";

    for (auto &s : students) {
        if (s.id == id) {
            cout << "Enter new name: ";
            cin >> s.name;

            int index = hashFunction(id);
            for (auto &hs : hashTable[index]) {
                if (hs.id == id) {
                    hs.name = s.name;
                    break;
                }
            }

            cout << "Student updated successfully!\n";
            return;
        }
    }
    cout << "Student not found!\n";
}

// -------- Delete Student --------
void deleteStudent(vector<Student>& students, vector<vector<Student>>& hashTable, string id) {
    cout << "\n----- DELETE STUDENT ------\n";

    for (int i = 0; i < students.size(); i++) {
        if (students[i].id == id) {
            students.erase(students.begin() + i);
            deleteFromHash(hashTable, id);
            cout << "Student deleted successfully!\n";
            return;
        }
    }
    cout << "Student not found!\n";
}

// -------- Display Students --------
void displayStudents(vector<Student>& students) {
    cout << "\n----- STUDENT LIST ------\n";
    for (auto s : students)
        cout << "ID: " << s.id << ", Name: " << s.name << endl;
}

// -------- Time Comparison --------
void compareTimes(long long t1, long long t2, long long t3) {
    cout << "\n--- Time Comparison ---\n";

    if (t1 == t2 && t2 == t3) {
        cout << "All searches took the SAME time.\n";
        return;
    }

    long long minTime = min({t1, t2, t3});
    long long maxTime = max({t1, t2, t3});

    cout << "Fastest Method: ";
    if (minTime == t1) cout << "Linear Search\n";
    else if (minTime == t2) cout << "Binary Search\n";
    else cout << "Hashing\n";

    cout << "Slowest Method: ";
    if (maxTime == t1) cout << "Linear Search\n";
    else if (maxTime == t2) cout << "Binary Search\n";
    else cout << "Hashing\n";
}

// -------- Main --------
int main() {
    vector<Student> students;
    vector<vector<Student>> hashTable(TABLE_SIZE);

    int choice;
    string id, name;

    do {
        cout << "\n===== STUDENT RECORD SYSTEM =====\n";
        cout << "1. Add Student\n";
        cout << "2. Display Students\n";
        cout << "3. Linear Search\n";
        cout << "4. Binary Search\n";
        cout << "5. Hashing Search\n";
        cout << "6. Compare All Searches\n";
        cout << "7. Update Student\n";
        cout << "8. Delete Student\n";
        cout << "9. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {

        case 1:
            cout << "Enter Student ID: ";
            cin >> id;
            cout << "Enter Student Name: ";
            cin >> name;
            students.push_back({id, name});
            insertHash(hashTable, {id, name});
            cout << "Student Added!\n";
            break;

        case 2:
            displayStudents(students);
            break;

        case 3: {
            cout << "Enter ID to search: ";
            cin >> id;

            auto start = high_resolution_clock::now();
            int index = linearSearch(students, id);
            auto stop = high_resolution_clock::now();

            long long time = duration_cast<nanoseconds>(stop - start).count();

            if (index != -1)
                cout << "Found: " << students[index].name << endl;
            else
                cout << "Not Found\n";

            cout << "Time: " << time << " ns\n";
            break;
        }

        case 4: {
            cout << "Enter ID to search: ";
            cin >> id;

            vector<Student> sortedStudents = students;
            sort(sortedStudents.begin(), sortedStudents.end(),
                 [](Student a, Student b) { return a.id < b.id; });

            auto start = high_resolution_clock::now();
            int index = binarySearch(sortedStudents, id);
            auto stop = high_resolution_clock::now();

            long long time = duration_cast<nanoseconds>(stop - start).count();

            if (index != -1)
                cout << "Found: " << sortedStudents[index].name << endl;
            else
                cout << "Not Found\n";

            cout << "Time: " << time << " ns\n";
            break;
        }

        case 5: {
            cout << "Enter ID to search: ";
            cin >> id;

            auto start = high_resolution_clock::now();
            Student* result = hashSearch(hashTable, id);
            auto stop = high_resolution_clock::now();

            long long time = duration_cast<nanoseconds>(stop - start).count();

            if (result)
                cout << "Found: " << result->name << endl;
            else
                cout << "Not Found\n";

            cout << "Time: " << time << " ns\n";
            break;
        }

        case 6: {
            cout << "Enter ID to search: ";
            cin >> id;

            vector<Student> sortedStudents = students;
            sort(sortedStudents.begin(), sortedStudents.end(),
                 [](Student a, Student b) { return a.id < b.id; });

            auto s1 = high_resolution_clock::now();
            linearSearch(students, id);
            auto e1 = high_resolution_clock::now();

            auto s2 = high_resolution_clock::now();
            binarySearch(sortedStudents, id);
            auto e2 = high_resolution_clock::now();

            auto s3 = high_resolution_clock::now();
            hashSearch(hashTable, id);
            auto e3 = high_resolution_clock::now();

            long long t1 = duration_cast<nanoseconds>(e1 - s1).count();
            long long t2 = duration_cast<nanoseconds>(e2 - s2).count();
            long long t3 = duration_cast<nanoseconds>(e3 - s3).count();

            cout << "\nLinear Time: " << t1 << " ns";
            cout << "\nBinary Time: " << t2 << " ns";
            cout << "\nHashing Time: " << t3 << " ns\n";

            compareTimes(t1, t2, t3);
            break;
        }

        case 7:
            cout << "Enter ID to update: ";
            cin >> id;
            updateStudent(students, hashTable, id);
            break;

        case 8:
            cout << "Enter ID to delete: ";
            cin >> id;
            deleteStudent(students, hashTable, id);
            break;

        case 9:
            cout << "Exiting...\n";
            break;

        default:
            cout << "Invalid choice!\n";
        }

    } while (choice != 9);

    return 0;
}