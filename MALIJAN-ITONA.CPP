#include <iostream>
#include <iomanip>
#include <string>
#include <cctype>
using namespace std;

int main() {

    const int CAPACITY = 20;
    const int TOTAL_WEEKS = 5;
    int count = 5;
    int option = 0;

    string athlete[CAPACITY] = {"Daniel Smith", "Dale Dela Cruz", "Jerud Wazowski",
                                "Cris Columbus", "Jhesriel Bieber"};
    string sport[CAPACITY] = {"Swimming", "Basketball", "Track", "Football", "Volleyball"};
    int age[CAPACITY] = {19, 21, 18, 22, 20};
    double average[CAPACITY];
    string level[CAPACITY];

    int weekly[CAPACITY][TOTAL_WEEKS] = {
        {82, 85, 88, 91, 94},
        {70, 72, 75, 74, 78},
        {88, 90, 93, 95, 96},
        {75, 72, 70, 68, 66},
        {65, 68, 72, 76, 79}
    };

    do {

        for (int i = 0; i < count; i++) {
            int sum = 0;
            for (int w = 0; w < TOTAL_WEEKS; w++) {
                sum += weekly[i][w];
            }
            average[i] = static_cast<double>(sum) / TOTAL_WEEKS;

            if (average[i] >= 90)       level[i] = "Elite";
            else if (average[i] >= 80)  level[i] = "Advanced";
            else if (average[i] >= 70)  level[i] = "Intermediate";
            else if (average[i] >= 60)  level[i] = "Developing";
            else                        level[i] = "Beginner";
        }

        cout << "\n==================================\n";
        cout << "   ATHLETE PERFORMANCE TRACKER\n";
        cout << "==================================\n";
        cout << " 1. Add athlete\n";
        cout << " 2. List all athletes\n";
        cout << " 3. Search by name\n";
        cout << " 4. Edit a weekly score\n";
        cout << " 5. Remove athlete\n";
        cout << " 6. Rankings and summary\n";
        cout << " 7. Quit\n";
        cout << "==================================\n";
        cout << "Choose an option: ";

        while (!(cin >> option)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Numbers only. Choose an option: ";
        }

        if (option == 1) {
            if (count >= CAPACITY) {
                cout << "The roster is full.\n";
            } else {
                cin.ignore(1000, '\n');
                cout << "Name: ";
                getline(cin, athlete[count]);
                cout << "Sport: ";
                getline(cin, sport[count]);

                cout << "Age (10-60): ";
                while (!(cin >> age[count]) || age[count] < 10 || age[count] > 60) {
                    cin.clear();
                    cin.ignore(1000, '\n');
                    cout << "Invalid age. Enter 10 to 60: ";
                }

                for (int w = 0; w < TOTAL_WEEKS; w++) {
                    cout << "Week " << w + 1 << " score (0-100): ";
                    while (!(cin >> weekly[count][w]) || weekly[count][w] < 0 || weekly[count][w] > 100) {
                        cin.clear();
                        cin.ignore(1000, '\n');
                        cout << "Invalid score. Enter 0 to 100: ";
                    }
                }
                count++;
                cout << "Athlete added.\n";
            }
        }
        else if (option == 2 || option == 3) {
            string keyword = "";
            bool anyShown = false;

            if (option == 3) {
                cin.ignore(1000, '\n');
                cout << "Name to search: ";
                getline(cin, keyword);
                for (size_t k = 0; k < keyword.size(); k++) {
                    keyword[k] = tolower(keyword[k]);
                }
            }

            for (int i = 0; i < count; i++) {

                string lowered = athlete[i];
                for (size_t k = 0; k < lowered.size(); k++) {
                    lowered[k] = tolower(lowered[k]);
                }

                if (lowered.find(keyword) != string::npos) {
                    if (!anyShown) {
                        cout << left << setw(4) << "ID" << setw(18) << "Name"
                             << setw(13) << "Sport" << setw(5) << "Age";
                        for (int w = 1; w <= TOTAL_WEEKS; w++) {
                            cout << setw(5) << "W" + to_string(w);
                        }
                        cout << setw(8) << "Avg" << "Level\n";
                        cout << string(82, '-') << "\n";
                        anyShown = true;
                    }
                    cout << left << setw(4) << i + 1 << setw(18) << athlete[i]
                         << setw(13) << sport[i] << setw(5) << age[i];
                    for (int w = 0; w < TOTAL_WEEKS; w++) {
                        cout << setw(5) << weekly[i][w];
                    }
                    cout << fixed << setprecision(1) << setw(8) << average[i] << level[i] << "\n";
                }
            }
            if (!anyShown) {
                cout << (option == 2 ? "No athletes on the roster.\n" : "No match found.\n");
            }
        }
        else if (option == 4) {
            int id, week;
            cout << "Athlete ID: ";
            if (!(cin >> id) || id < 1 || id > count) {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "Invalid ID.\n";
            } else {
                cout << "Week (1-" << TOTAL_WEEKS << "): ";
                if (!(cin >> week) || week < 1 || week > TOTAL_WEEKS) {
                    cin.clear();
                    cin.ignore(1000, '\n');
                    cout << "Invalid week.\n";
                } else {
                    cout << "New score (0-100): ";
                    while (!(cin >> weekly[id - 1][week - 1]) ||
                           weekly[id - 1][week - 1] < 0 || weekly[id - 1][week - 1] > 100) {
                        cin.clear();
                        cin.ignore(1000, '\n');
                        cout << "Invalid score. Enter 0 to 100: ";
                    }
                    cout << "Score updated.\n";
                }
            }
        }
        else if (option == 5) {
            int id;
            cout << "Athlete ID to remove: ";
            if (!(cin >> id) || id < 1 || id > count) {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "Invalid ID.\n";
            } else {

                for (int i = id - 1; i < count - 1; i++) {
                    athlete[i] = athlete[i + 1];
                    sport[i] = sport[i + 1];
                    age[i] = age[i + 1];
                    for (int w = 0; w < TOTAL_WEEKS; w++) {
                        weekly[i][w] = weekly[i + 1][w];
                    }
                }
                count--;
                cout << "Athlete removed.\n";
            }
        }
        else if (option == 6) {
            if (count == 0) {
                cout << "No athletes on the roster.\n";
            } else {
                int rank[CAPACITY];
                for (int i = 0; i < count; i++) rank[i] = i;

                for (int i = 0; i < count - 1; i++) {
                    int best = i;
                    for (int j = i + 1; j < count; j++) {
                        if (average[rank[j]] > average[rank[best]]) best = j;
                    }
                    int tmp = rank[i];
                    rank[i] = rank[best];
                    rank[best] = tmp;
                }

                cout << left << setw(6) << "Rank" << setw(18) << "Name"
                     << setw(10) << "Average" << "Level\n";
                cout << string(48, '-') << "\n";
                double grandTotal = 0;
                for (int i = 0; i < count; i++) {
                    int a = rank[i];
                    grandTotal += average[a];
                    cout << left << setw(6) << i + 1 << setw(18) << athlete[a]
                         << fixed << setprecision(1) << setw(10) << average[a] << level[a] << "\n";
                }

                int top = rank[0];
                int bottom = rank[count - 1];
                cout << "\nAthletes: " << count << "\n";
                cout << "Team average: " << grandTotal / count << "\n";
                cout << "Best: " << athlete[top] << " (" << average[top] << ")\n";
                cout << "Lowest: " << athlete[bottom] << " (" << average[bottom] << ")\n";
            }
        }
        else if (option == 7) {
            cout << "Goodbye!\n";
        }
        else {
            cout << "Invalid option.\n";
        }

    } while (option != 7);

    return 0;
}
