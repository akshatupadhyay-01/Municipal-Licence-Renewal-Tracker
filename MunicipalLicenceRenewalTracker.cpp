
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <stdexcept>

using namespace std;

class Licence {
private:
    int licenceId;
    string ownerName;
    string issueDate;
    string expiryDate;

    const int validityPeriod;
    const double baseFee;

    static int renewedCount;

    // Validate date format YYYY-MM-DD
    bool isValidDate(const string& date) const {
        if (date.length() != 10 ||
            date[4] != '-' || date[7] != '-')
            return false;

        int year, month, day;
        char dash1, dash2;

        stringstream ss(date);
        ss >> year >> dash1 >> month >> dash2 >> day;

        if (ss.fail() || !ss.eof())
            return false;

        if (year < 1900 || month < 1 || month > 12)
            return false;

        int days[] = {
            31, 28, 31, 30, 31, 30,
            31, 31, 30, 31, 30, 31
        };

        bool leap = (year % 400 == 0) ||
                    (year % 4 == 0 && year % 100 != 0);

        if (leap)
            days[1] = 29;

        return day >= 1 && day <= days[month - 1];
    }

    // Compare two ISO-format dates
    bool isDateExpired(const string& date) const {
        time_t now = time(nullptr);
        tm* local = localtime(&now);

        char today[11];

        strftime(today, sizeof(today),
                 "%Y-%m-%d", local);

        return date < string(today);
    }

public:

    // Constructor
    Licence(int id, string name, string issue,
            int validity, double fee)
        : licenceId(id),
          ownerName(name),
          issueDate(issue),
          expiryDate(""),
          validityPeriod(validity),
          baseFee(fee) {

        if (!isValidDate(issueDate))
            throw invalid_argument("Invalid issue date!");

        if (validityPeriod <= 0 || baseFee <= 0)
            throw invalid_argument("Invalid licence details!");

        // Calculate expiry date
        int y, m, d;
        sscanf(issueDate.c_str(), "%d-%d-%d",
               &y, &m, &d);

        d += validityPeriod;

        while (true) {
            int days[] = {
                31, 28, 31, 30, 31, 30,
                31, 31, 30, 31, 30, 31
            };

            bool leap = (y % 400 == 0) ||
                        (y % 4 == 0 && y % 100 != 0);

            if (leap)
                days[1] = 29;

            if (d <= days[m - 1])
                break;

            d -= days[m - 1];
            m++;

            if (m > 12) {
                m = 1;
                y++;
            }
        }

        char buffer[20];
        sprintf(buffer, "%04d-%02d-%02d", y, m, d);
        expiryDate = buffer;
    }

    // Const function to display licence details
    void display() const {
        cout << "\nLicence ID: " << licenceId;
        cout << "\nOwner Name: " << ownerName;
        cout << "\nIssue Date: " << issueDate;
        cout << "\nExpiry Date: " << expiryDate;
        cout << "\nValidity: " << validityPeriod << " days";
        cout << "\nBase Fee: Rs. " << baseFee << endl;
    }

    // Const function to check expiry
    bool isExpired() const {
        return isDateExpired(expiryDate);
    }

    // Const function to calculate penalty
    double calculatePenalty() const {
        if (!isExpired())
            return 0;

        time_t now = time(nullptr);
        tm* local = localtime(&now);

        char today[11];
        strftime(today, sizeof(today),
                 "%Y-%m-%d", local);

        int y, m, d;
        sscanf(expiryDate.c_str(), "%d-%d-%d",
               &y, &m, &d);

        tm expiry = {};
        expiry.tm_year = y - 1900;
        expiry.tm_mon = m - 1;
        expiry.tm_mday = d;

        time_t expiryTime = mktime(&expiry);
        tm current = *local;
        current.tm_hour = 0;
        current.tm_min = 0;
        current.tm_sec = 0;

        time_t todayTime = mktime(&current);

        int daysLate =
            (todayTime - expiryTime) / (60 * 60 * 24);

        // Rs. 10 penalty per expired day
        return daysLate * 10.0;
    }

    // Renew licence
    void renew() {
        if (!isValidDate(expiryDate))
            throw invalid_argument("Invalid expiry date!");

        issueDate = expiryDate;
        expiryDate = "";

        int y, m, d;
        sscanf(issueDate.c_str(), "%d-%d-%d",
               &y, &m, &d);

        d += validityPeriod;

        while (true) {
            int days[] = {
                31, 28, 31, 30, 31, 30,
                31, 31, 30, 31, 30, 31
            };

            bool leap = (y % 400 == 0) ||
                        (y % 4 == 0 && y % 100 != 0);

            if (leap)
                days[1] = 29;

            if (d <= days[m - 1])
                break;

            d -= days[m - 1];
            m++;

            if (m > 12) {
                m = 1;
                y++;
            }
        }

        char buffer[20];
        sprintf(buffer, "%04d-%02d-%02d", y, m, d);
        expiryDate = buffer;

        renewedCount++;

        // Append renewal details to file
        ofstream file("renewals.txt", ios::app);

        if (!file)
            throw runtime_error("Unable to open renewal file!");

        file << licenceId << ","
             << ownerName << ","
             << issueDate << ","
             << expiryDate << ","
             << baseFee << endl;

        file.close();

        cout << "\nLicence renewed successfully!\n";
    }

    // Static function
    static int getRenewedCount() {
        return renewedCount;
    }

    int getId() const {
        return licenceId;
    }

    string getOwner() const {
        return ownerName;
    }
};

// Initialize static member
int Licence::renewedCount = 0;


// Main Function
int main() {

    vector<Licence> licences;

    int choice;

    do {
        cout << "\n===== MUNICIPAL LICENCE RENEWAL TRACKER =====";
        cout << "\n1. Add New Licence";
        cout << "\n2. Display All Licences";
        cout << "\n3. Renew Licence";
        cout << "\n4. Show Expired Licences";
        cout << "\n5. Show Total Renewals";
        cout << "\n6. Exit";
        cout << "\nEnter your choice: ";

        cin >> choice;

        try {

            if (choice == 1) {

                int id, validity;
                double fee;
                string name, date;

                cout << "Enter Licence ID: ";
                cin >> id;

                cout << "Enter Owner Name: ";
                cin.ignore();
                getline(cin, name);

                cout << "Enter Issue Date (YYYY-MM-DD): ";
                cin >> date;

                cout << "Enter Validity (days): ";
                cin >> validity;

                cout << "Enter Base Fee: ";
                cin >> fee;

                licences.emplace_back(
                    id, name, date, validity, fee
                );

                cout << "\nLicence added successfully!\n";
            }

            else if (choice == 2) {

                if (licences.empty()) {
                    cout << "\nNo licences available.\n";
                }

                for (const auto& licence : licences) {
                    licence.display();
                }
            }

            else if (choice == 3) {

                int id;
                cout << "Enter Licence ID to renew: ";
                cin >> id;

                bool found = false;

                for (auto& licence : licences) {
                    if (licence.getId() == id) {

                        if (licence.isExpired())
                            cout << "Expired licence. Penalty: Rs. "
                                 << licence.calculatePenalty()
                                 << endl;

                        licence.renew();
                        found = true;
                        break;
                    }
                }

                if (!found)
                    cout << "\nLicence not found!\n";
            }

            else if (choice == 4) {

                bool found = false;

                cout << "\n===== EXPIRED LICENCES =====\n";

                for (const auto& licence : licences) {

                    if (licence.isExpired()) {

                        licence.display();

                        cout << "Penalty Due: Rs. "
                             << licence.calculatePenalty()
                             << endl;

                        found = true;
                    }
                }

                if (!found)
                    cout << "No expired licences found.\n";
            }

            else if (choice == 5) {

                cout << "\nTotal Renewals: "
                     << Licence::getRenewedCount()
                     << endl;
            }

            else if (choice == 6) {
                cout << "\nThank you for using the system!\n";
            }

            else {
                cout << "\nInvalid choice!\n";
            }

        }
        catch (const exception& e) {
            cout << "\nError: " << e.what() << endl;
        }

    } while (choice != 6);

    return 0;
}
