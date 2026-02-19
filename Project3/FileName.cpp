#include <iostream>
#include <fstream>
#include <string>
#include <thread>
#include <mutex>
using namespace std;
mutex fileMutex;

class Student {
private:
    string name;
    string surname;
    int age;
    string university;
    double grade;
public:
    Student() : age(0), grade(0.0) {}
    Student(string n, string s, int a, string u, double g)
        : name(n), surname(s), age(a), university(u), grade(g) {
    }
    void input() {
        cout << "Имя: ";
        cin >> name;
        cout << "Фамилия: ";
        cin >> surname;
        cout << "Возраст: ";
        cin >> age;
        cout << "ВУЗ: ";
        cin >> university;
        cout << "Оценка: ";
        cin >> grade;
    }
    void output() const {
        cout << "Имя: " << name << endl;
        cout << "Фамилия: " << surname << endl;
        cout << "Возраст: " << age << endl;
        cout << "ВУЗ: " << university << endl;
        cout << "Оценка: " << grade << endl;
    }
    string getName() const { return name; }
    string getSurname() const { return surname; }
    int getAge() const { return age; }
    string getUniversity() const { return university; }
    double getGrade() const { return grade; }
};
void writeToFile(const Student& s, const string& filename) {
    lock_guard<mutex> lock(fileMutex);

    ofstream fout(filename, ios::app);
    if (!fout) {
        cerr << "Ошибка открытия файла для записи\n";
        return;
    }

    fout << s.getName() << " "
        << s.getSurname() << " "
        << s.getAge() << " "
        << s.getUniversity() << " "
        << s.getGrade() << endl;

    fout.close();
}
void readFromFile(const string& filename) {
    lock_guard<mutex> lock(fileMutex);

    ifstream fin(filename);
    if (!fin) {
        cerr << "Ошибка открытия файла для чтения\n";
        return;
    }
    Student s;
    string name, surname, university;
    int age;
    double grade;

    while (fin >> name >> surname >> age >> university >> grade) {
        s = Student(name, surname, age, university, grade);
        cout << "\nПрочитан студент:\n";
        s.output();
    }

    fin.close();
}
int main() {
    setlocale(LC_ALL, "ru");
    Student s;
    s.input();
    string filename = "students.txt";
    thread writer(writeToFile, cref(s), filename);
    thread reader(readFromFile, filename);
    writer.join();
    reader.join();
}
