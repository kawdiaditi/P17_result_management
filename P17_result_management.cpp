#include <iostream>
#include <fstream>
#include <string>
using namespace std;
struct Subject {
    string name;
    int internal, external, total, grace;
};
struct Student {
    int roll;
    string name;
    Subject sub[10];
    int total, failed;
    float percentage;
    string grade, division;
};
template <class T>
int topper(T a[], int n) {
    int m = 0;
    for (int i = 1; i < n; i++)
        if (a[i] > a[m]) m = i;
    return m;
}
class ResultProcessor {
public:
    int computeResult(Subject &s) {
        s.total = s.internal + s.external + s.grace;
        return s.total;
    }

    void computeResult(Student &s, int n) {
        s.total = 0;
        s.failed = 0;

        for (int i = 0; i < n; i++) {
            computeResult(s.sub[i]);
            if (s.sub[i].total < 40) s.failed++;
        }

        if (s.failed == 1) {
            for (int i = 0; i < n; i++) {
                int need = 40 - s.sub[i].total;
                if (s.sub[i].total < 40 && need <= 5) {
                    s.sub[i].grace = need;
                    computeResult(s.sub[i]);
                    s.failed = 0;
                }
            }
        }

        for (int i = 0; i < n; i++)
            s.total += s.sub[i].total;

        s.percentage = (float)s.total / n;

        if (s.failed > 0) {
            s.grade = "F";
            s.division = "Fail";
        }
        else if (s.percentage >= 75) {
            s.grade = "A"; s.division = "Distinction";
        }
        else if (s.percentage >= 60) {
            s.grade = "B"; s.division = "First";
        }
        else if (s.percentage >= 50) {
            s.grade = "C"; s.division = "Second";
        }
        else {
            s.grade = "D"; s.division = "Third";
        }
    }
         void computeResult(Student s[], int count, int n) {
        ofstream file("result.txt");
        int marks[10];
        float percent[10];

        for (int i = 0; i < count; i++) {
            computeResult(s[i], n);
            marks[i] = s[i].total;
            percent[i] = s[i].percentage;

            cout << "\nName: " << s[i].name;
            cout << "\nRoll: " << s[i].roll;
            cout << "\nTotal: " << s[i].total;
            cout << "\nPercentage: " << s[i].percentage;
            cout << "\nGrade: " << s[i].grade;
            cout << "\nDivision: " << s[i].division << "\n";
            file << s[i].name << " " << s[i].roll
                 << " " << s[i].total << " "
                 << s[i].percentage << " "
                 << s[i].grade << " " << s[i].division << "\n";
        }
        int t = topper(marks, count);
        int p = topper(percent, count);
        cout << "\nClass Topper: " << s[t].name;
        file << "\nClass Topper: " << s[t].name;
        file.close();
        cout << "\nResult saved in result.txt";
    }
};
int main() {
    Student s[10];
    int count, n;
    cout << "Enter students and subjects: ";
    cin >> count >> n;

    if (count < 1 || count > 10 || n < 1 || n > 10) {
        cout << "Invalid input!";
        return 0;
    }
       for (int i = 0; i < count; i++) {
        cout << "\nRoll and name: ";
        cin >> s[i].roll >> s[i].name;

        for (int j = 0; j < n; j++) {
            cout << "Subject name: ";
            cin >> s[i].sub[j].name;
            cout << "Internal and external marks: ";
            cin >> s[i].sub[j].internal
                 >> s[i].sub[j].external;
            s[i].sub[j].grace = 0;
        }
    }
    ResultProcessor r;
    r.computeResult(s, count, n);
    return 0;
}
