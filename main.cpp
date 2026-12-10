#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <sstream>
#include <ctime>
#include <cmath>
using namespace std;
const int MAX = 100;
const int MAX_TESTS_PER_REQUEST = 5;
const int MAX_TEXT_LENGTH = 10000;
string lowerText(string value) {
    for (int i = 0; i < static_cast<int>(value.length()); i++) {
        if (value[i] >= 'A' && value[i] <= 'Z') value[i] = static_cast<char>(value[i] + 32);
    }
    return value;
}
bool isBlank(const string &value) {
    for (int i = 0; i < static_cast<int>(value.length()); i++) {
        if (value[i] != ' ' && value[i] != '\t' && value[i] != '\r') return false;
    }
    return true;
}
string readText(const string &prompt) {
    string value;
    cout << prompt;
    getline(cin, value);
    if (cin.eof()) throw "Input ended unexpectedly";
    if (isBlank(value)) throw "Mandatory field cannot be left blank";
    return value;
}
int readInt(const string &prompt, int minimum = 0, int maximum = 1000000000) {
    int value;
    cout << prompt;
    if (!(cin >> value)) {
        if (cin.eof()) throw "Input ended unexpectedly";
        cin.clear();
        cin.ignore(1000, '\n');
        throw "Enter a valid whole number";
    }
    cin.ignore(1000, '\n');
    if (value < minimum || value > maximum) throw "Number is outside the allowed range";
    return value;
}
double readMoney(const string &prompt, double minimum = 0.0, double maximum = 1000000000.0) {
    double value;
    cout << prompt;
    if (!(cin >> value)) {
        if (cin.eof()) throw "Input ended unexpectedly";
        cin.clear();
        cin.ignore(1000, '\n');
        throw "Enter a valid numeric amount";
    }
    cin.ignore(1000, '\n');
    if (!isfinite(value) || value < minimum || value > maximum) throw "Amount is outside the allowed range";
    return value;
}
int readMenuChoice(const string &prompt, int minimum, int maximum) {
    int value;
    while (true) {
        cout << prompt;
        if (!(cin >> value)) {
            if (cin.eof()) return -1;
            cout << "Invalid menu selection. Enter a whole number.\n";
            cin.clear();
            cin.ignore(1000, '\n');
            continue;
        }
        cin.ignore(1000, '\n');
        if (value < minimum || value > maximum) {
            cout << "Invalid menu selection. Choose from " << minimum << " to " << maximum << ".\n";
            continue;
        }
        return value;
    }
}
bool validDate(const string &date) {
    if (date.length() != 10 || date[2] != '-' || date[5] != '-') return false;
    for (int i = 0; i < 10; i++) {
        if (i == 2 || i == 5) continue;
        if (date[i] < '0' || date[i] > '9') return false;
    }
    int day = (date[0] - '0') * 10 + date[1] - '0';
    int month = (date[3] - '0') * 10 + date[4] - '0';
    int year = (date[6] - '0') * 1000 + (date[7] - '0') * 100 + (date[8] - '0') * 10 + date[9] - '0';
    if (year < 1900 || month < 1 || month > 12 || day < 1 || day > 31) return false;
    tm dateValue = {};
    dateValue.tm_mday = day;
    dateValue.tm_mon = month - 1;
    dateValue.tm_year = year - 1900;
    dateValue.tm_isdst = -1;
    mktime(&dateValue);
    return dateValue.tm_mday == day && dateValue.tm_mon == month - 1 && dateValue.tm_year == year - 1900;
}
string readDate(const string &prompt) {
    string value = readText(prompt);
    if (!validDate(value)) throw "Enter a valid date in DD-MM-YYYY format";
    return value;
}
bool validCollectionDateTime(const string &value) {
    if (value.length() == 10) return validDate(value);
    if (value.length() != 16 || value[10] != ' ' || value[13] != ':') return false;
    if (!validDate(value.substr(0, 10))) return false;
    if (value[11] < '0' || value[11] > '9' || value[12] < '0' || value[12] > '9' ||
        value[14] < '0' || value[14] > '9' || value[15] < '0' || value[15] > '9') return false;
    int hour = (value[11] - '0') * 10 + value[12] - '0';
    int minute = (value[14] - '0') * 10 + value[15] - '0';
    return hour >= 0 && hour <= 23 && minute >= 0 && minute <= 59;
}
long long dateNumber(const string &date) {
    if (!validDate(date)) return -1;
    int day = (date[0] - '0') * 10 + date[1] - '0';
    int month = (date[3] - '0') * 10 + date[4] - '0';
    int year = (date[6] - '0') * 1000 + (date[7] - '0') * 100 + (date[8] - '0') * 10 + date[9] - '0';
    tm dateValue = {};
    dateValue.tm_mday = day;
    dateValue.tm_mon = month - 1;
    dateValue.tm_year = year - 1900;
    dateValue.tm_isdst = -1;
    time_t result = mktime(&dateValue);
    return static_cast<long long>(result / 86400);
}
string currentDate() {
    time_t now = time(0);
    tm *local = localtime(&now);
    char buffer[20];
    strftime(buffer, sizeof(buffer), "%d-%m-%Y", local);
    return buffer;
}
void writeBinaryInt(ofstream &file, int value) {
    file.write(reinterpret_cast<const char *>(&value), sizeof(value));
    if (!file) throw "Binary file write failed";
}
int readBinaryInt(ifstream &file) {
    int value;
    file.read(reinterpret_cast<char *>(&value), sizeof(value));
    if (!file) throw "Binary file read failed or file is incomplete";
    return value;
}
void writeBinaryDouble(ofstream &file, double value) {
    file.write(reinterpret_cast<const char *>(&value), sizeof(value));
    if (!file) throw "Binary file write failed";
}
double readBinaryDouble(ifstream &file) {
    double value;
    file.read(reinterpret_cast<char *>(&value), sizeof(value));
    if (!file || !isfinite(value)) throw "Binary file contains invalid numeric data";
    return value;
}
void writeBinaryString(ofstream &file, const string &value) {
    if (value.length() > MAX_TEXT_LENGTH) throw "Text field is too long for binary storage";
    int length = static_cast<int>(value.length());
    writeBinaryInt(file, length);
    if (length > 0) file.write(value.c_str(), length);
    if (!file) throw "Binary file write failed";
}
string readBinaryString(ifstream &file) {
    int length = readBinaryInt(file);
    if (length < 0 || length > MAX_TEXT_LENGTH) throw "Invalid text length in binary file";
    string value;
    value.resize(length);
    if (length > 0) file.read(&value[0], length);
    if (!file) throw "Binary file read failed or file is incomplete";
    return value;
}
void checkTextFile(ofstream &file, const char *name) {
    if (!file) throw name;
}
class Patient {
public:
    int id, age;
    string name, phone, gender, address, problem;
    Patient() : id(0), age(0) {}
    void display() const {
        cout << "\nPatient ID: " << id << "\nName: " << name << "\nAge: " << age
             << "\nContact: " << phone << "\nGender: " << gender
             << "\nAddress: " << address << "\nAdministrative information: " << problem << "\n";
    }
};
class Test {
public:
    int id, turnaroundHours;
    double price;
    string name, department, sampleType;
    Test() : id(0), turnaroundHours(0), price(0.0) {}
    void display() const {
        cout << "\nTest ID: " << id << "\nName: " << name << "\nDepartment: " << department
             << "\nPrice: Rs." << fixed << setprecision(2) << price
             << "\nSample type: " << sampleType
             << "\nTurnaround time: " << turnaroundHours << " hours\n";
    }
};
class TestRequest {
public:
    int id, patientId, testCount, testIds[MAX_TESTS_PER_REQUEST];
    string date, provider, status;
    TestRequest() : id(0), patientId(0), testCount(0), status("Pending") {}
    void display() const {
        cout << "\nRequest ID: " << id << "\nPatient ID: " << patientId
             << "\nDate: " << date << "\nReferring provider: " << provider
             << "\nStatus: " << status << "\nTest codes: ";
        for (int i = 0; i < testCount; i++) cout << testIds[i] << (i + 1 == testCount ? "" : ", ");
        cout << "\n";
    }
};
class SampleTracking {
public:
    int id, requestId;
    string collectionTime, condition, section, status;
    SampleTracking() : id(0), requestId(0), status("Collected") {}
    void display() const {
        cout << "\nSample ID: " << id << "\nRequest ID: " << requestId
             << "\nCollection date/time: " << collectionTime << "\nCondition: " << condition
             << "\nLaboratory section: " << section << "\nStatus: " << status << "\n";
    }
};
class ResultRecord {
public:
    int id, sampleId, requestId, testId;
    string value, unit, reference, enteredBy;
    ResultRecord() : id(0), sampleId(0), requestId(0), testId(0) {}
    void display() const {
        cout << "\nResult ID: " << id << "\nSample ID: " << sampleId << "\nRequest ID: " << requestId
             << "\nTest ID: " << testId << "\nResult: " << value << " " << unit
             << "\nReference information: " << reference << "\nEntered by: " << enteredBy << "\n";
    }
};
class ReportRecord {
public:
    int id, requestId, turnaroundHours;
    string date, status, verifiedBy;
    ReportRecord() : id(0), requestId(0), turnaroundHours(0), status("Draft") {}
    void display() const {
        cout << "\nReport ID: " << id << "\nRequest ID: " << requestId
             << "\nReport date: " << date << "\nStatus: " << status
             << "\nVerified by: " << verifiedBy << "\nTurnaround time: " << turnaroundHours << " hours\n";
    }
};
class Payment {
public:
    int id, requestId;
    double total, paid, balance, refunded;
    Payment() : id(0), requestId(0), total(0.0), paid(0.0), balance(0.0), refunded(0.0) {}
    void display() const {
        cout << fixed << setprecision(2)
             << "\nReceipt ID: " << id << "\nRequest ID: " << requestId
             << "\nTotal: Rs." << total << "\nAmount received: Rs." << paid
             << "\nAmount refunded: Rs." << refunded
             << "\nNet amount received: Rs." << paid - refunded
             << "\nBalance: Rs." << balance << "\nPayment status: ";
        if (refunded > 0.0 && refunded >= paid) cout << "Refunded\n";
        else if (balance == 0.0) cout << "Paid\n";
        else if (paid > refunded) cout << "Partially paid\n";
        else cout << "Pending\n";
    }
};
class LaboratorySystem {
private:
    Patient patients[MAX];
    Test tests[MAX];
    TestRequest requests[MAX];
    SampleTracking samples[MAX];
    ResultRecord results[MAX];
    ReportRecord reports[MAX];
    Payment payments[MAX];
    int patientCount, testCount, requestCount, sampleCount, resultCount, reportCount, paymentCount;
    int patientIndex(int id) const {
        for (int i = 0; i < patientCount; i++) if (patients[i].id == id) return i;
        return -1;
    }
    int testIndex(int id) const {
        for (int i = 0; i < testCount; i++) if (tests[i].id == id) return i;
        return -1;
    }
    int requestIndex(int id) const {
        for (int i = 0; i < requestCount; i++) if (requests[i].id == id) return i;
        return -1;
    }
    int sampleIndex(int id) const {
        for (int i = 0; i < sampleCount; i++) if (samples[i].id == id) return i;
        return -1;
    }
    int resultIndex(int id) const {
        for (int i = 0; i < resultCount; i++) if (results[i].id == id) return i;
        return -1;
    }
    int reportIndex(int requestId) const {
        for (int i = 0; i < reportCount; i++) if (reports[i].requestId == requestId) return i;
        return -1;
    }
    int paymentIndex(int requestId) const {
        for (int i = 0; i < paymentCount; i++) if (payments[i].requestId == requestId) return i;
        return -1;
    }
    bool hasResult(int sampleId, int testId) const {
        for (int i = 0; i < resultCount; i++) if (results[i].sampleId == sampleId && results[i].testId == testId) return true;
        return false;
    }
    int nextResultId() const {
        int largest = 0;
        for (int i = 0; i < resultCount; i++) if (results[i].id > largest) largest = results[i].id;
        return largest + 1;
    }
    int nextReportId() const {
        int largest = 0;
        for (int i = 0; i < reportCount; i++) if (reports[i].id > largest) largest = reports[i].id;
        return largest + 1;
    }
    int nextPaymentId() const {
        int largest = 0;
        for (int i = 0; i < paymentCount; i++) if (payments[i].id > largest) largest = payments[i].id;
        return largest + 1;
    }
    bool requestHasAllResults(int requestPosition, int sampleId) const {
        for (int j = 0; j < requests[requestPosition].testCount; j++) {
            if (!hasResult(sampleId, requests[requestPosition].testIds[j])) return false;
        }
        return true;
    }
    double requestTotal(int requestPosition) const {
        double total = 0.0;
        for (int j = 0; j < requests[requestPosition].testCount; j++) {
            int ti = testIndex(requests[requestPosition].testIds[j]);
            if (ti >= 0) total += tests[ti].price;
        }
        return total;
    }
    int requestTurnaround(int requestPosition) const {
        int hours = 0;
        for (int j = 0; j < requests[requestPosition].testCount; j++) {
            int ti = testIndex(requests[requestPosition].testIds[j]);
            if (ti >= 0 && tests[ti].turnaroundHours > hours) hours = tests[ti].turnaroundHours;
        }
        return hours;
    }
    void appendHistory(const string &fileName, const string &message) const {
        ofstream file(fileName.c_str(), ios::app);
        if (!file) throw "Unable to open history file";
        file << message << '\n';
        file.close();
        if (!file) throw "Unable to write history file";
    }
    void savePatients() const {
        ofstream file("patients.txt");
        if (!file) throw "Cannot write patients.txt";
        for (int i = 0; i < patientCount; i++) {
            file << patients[i].id << '\n' << quoted(patients[i].name) << '\n' << patients[i].age << '\n'
                 << quoted(patients[i].phone) << '\n' << quoted(patients[i].gender) << '\n'
                 << quoted(patients[i].address) << '\n' << quoted(patients[i].problem) << '\n';
        }
        file.close();
        if (!file) throw "Error while saving patients.txt";
    }
    void saveTests() const {
        ofstream file("tests.txt");
        if (!file) throw "Cannot write tests.txt";
        for (int i = 0; i < testCount; i++) {
            file << tests[i].id << '\n' << quoted(tests[i].name) << '\n' << quoted(tests[i].department) << '\n'
                 << setprecision(15) << tests[i].price << '\n' << quoted(tests[i].sampleType) << '\n'
                 << tests[i].turnaroundHours << '\n';
        }
        file.close();
        if (!file) throw "Error while saving tests.txt";
    }
    void saveRequests() const {
        ofstream file("requests.txt");
        if (!file) throw "Cannot write requests.txt";
        for (int i = 0; i < requestCount; i++) {
            file << requests[i].id << ' ' << requests[i].patientId << ' ' << requests[i].testCount << '\n'
                 << quoted(requests[i].date) << '\n' << quoted(requests[i].provider) << '\n'
                 << quoted(requests[i].status) << '\n';
            for (int j = 0; j < requests[i].testCount; j++) file << requests[i].testIds[j] << (j + 1 == requests[i].testCount ? '\n' : ' ');
        }
        file.close();
        if (!file) throw "Error while saving requests.txt";
    }
    void saveSamples() const {
        ofstream file("samples.txt");
        if (!file) throw "Cannot write samples.txt";
        for (int i = 0; i < sampleCount; i++) {
            file << samples[i].id << ' ' << samples[i].requestId << '\n'
                 << quoted(samples[i].collectionTime) << '\n' << quoted(samples[i].condition) << '\n'
                 << quoted(samples[i].section) << '\n' << quoted(samples[i].status) << '\n';
        }
        file.close();
        if (!file) throw "Error while saving samples.txt";
    }
    void saveResults() const {
        ofstream file("results.txt");
        if (!file) throw "Cannot write results.txt";
        for (int i = 0; i < resultCount; i++) {
            file << results[i].id << ' ' << results[i].sampleId << ' ' << results[i].requestId << ' ' << results[i].testId << '\n'
                 << quoted(results[i].value) << '\n' << quoted(results[i].unit) << '\n'
                 << quoted(results[i].reference) << '\n' << quoted(results[i].enteredBy) << '\n';
        }
        file.close();
        if (!file) throw "Error while saving results.txt";
    }
    void saveReports() const {
        ofstream file("reports.txt");
        if (!file) throw "Cannot write reports.txt";
        for (int i = 0; i < reportCount; i++) {
            file << reports[i].id << ' ' << reports[i].requestId << ' ' << reports[i].turnaroundHours << '\n'
                 << quoted(reports[i].date) << '\n' << quoted(reports[i].status) << '\n'
                 << quoted(reports[i].verifiedBy) << '\n';
        }
        file.close();
        if (!file) throw "Error while saving reports.txt";
    }
    void savePayments() const {
        ofstream file("payments.txt");
        if (!file) throw "Cannot write payments.txt";
        for (int i = 0; i < paymentCount; i++) {
            file << payments[i].id << ' ' << payments[i].requestId << ' '
                 << setprecision(15) << payments[i].total << ' ' << payments[i].paid << ' '
                 << payments[i].balance << ' ' << payments[i].refunded << '\n';
        }
        file.close();
        if (!file) throw "Error while saving payments.txt";
    }
    bool loadPatients() {
        ifstream file("patients.txt");
        if (!file) return false;
        patientCount = 0;
        while (patientCount < MAX) {
            Patient item;
            if (!(file >> item.id)) break;
            if (!(file >> quoted(item.name) >> item.age >> quoted(item.phone) >> quoted(item.gender)
                       >> quoted(item.address) >> quoted(item.problem))) throw "Invalid data in patients.txt";
            if (item.id <= 0 || item.age < 1 || item.age > 120 || patientIndex(item.id) >= 0) throw "Invalid or duplicate patient data in patients.txt";
            patients[patientCount++] = item;
        }
        return true;
    }
    bool loadTests() {
        ifstream file("tests.txt");
        if (!file) return false;
        testCount = 0;
        while (testCount < MAX) {
            Test item;
            if (!(file >> item.id)) break;
            if (!(file >> quoted(item.name) >> quoted(item.department) >> item.price
                       >> quoted(item.sampleType) >> item.turnaroundHours)) throw "Invalid data in tests.txt";
            if (item.id <= 0 || item.price < 0 || item.turnaroundHours < 1 || testIndex(item.id) >= 0) throw "Invalid or duplicate test data in tests.txt";
            tests[testCount++] = item;
        }
        return true;
    }
    bool loadRequests() {
        ifstream file("requests.txt");
        if (!file) return false;
        requestCount = 0;
        while (requestCount < MAX) {
            TestRequest item;
            if (!(file >> item.id)) break;
            if (!(file >> item.patientId >> item.testCount >> quoted(item.date) >> quoted(item.provider) >> quoted(item.status))) throw "Invalid data in requests.txt";
            if (item.id <= 0 || item.testCount < 1 || item.testCount > MAX_TESTS_PER_REQUEST || requestIndex(item.id) >= 0) throw "Invalid or duplicate request data in requests.txt";
            for (int j = 0; j < item.testCount; j++) {
                if (!(file >> item.testIds[j])) throw "Invalid test list in requests.txt";
            }
            requests[requestCount++] = item;
        }
        return true;
    }
    bool loadSamples() {
        ifstream file("samples.txt");
        if (!file) return false;
        sampleCount = 0;
        while (sampleCount < MAX) {
            SampleTracking item;
            if (!(file >> item.id)) break;
            if (!(file >> item.requestId >> quoted(item.collectionTime) >> quoted(item.condition)
                       >> quoted(item.section) >> quoted(item.status))) throw "Invalid data in samples.txt";
            if (item.id <= 0 || item.requestId <= 0 || sampleIndex(item.id) >= 0) throw "Invalid or duplicate sample data in samples.txt";
            samples[sampleCount++] = item;
        }
        return true;
    }
    bool loadResults() {
        ifstream file("results.txt");
        if (!file) return false;
        resultCount = 0;
        while (resultCount < MAX) {
            ResultRecord item;
            if (!(file >> item.id)) break;
            if (!(file >> item.sampleId >> item.requestId >> item.testId >> quoted(item.value)
                       >> quoted(item.unit) >> quoted(item.reference) >> quoted(item.enteredBy))) throw "Invalid data in results.txt";
            if (item.id <= 0 || resultIndex(item.id) >= 0) throw "Invalid or duplicate result data in results.txt";
            results[resultCount++] = item;
        }
        return true;
    }
    bool loadReports() {
        ifstream file("reports.txt");
        if (!file) return false;
        reportCount = 0;
        while (reportCount < MAX) {
            ReportRecord item;
            if (!(file >> item.id)) break;
            if (!(file >> item.requestId >> item.turnaroundHours >> quoted(item.date)
                       >> quoted(item.status) >> quoted(item.verifiedBy))) throw "Invalid data in reports.txt";
            if (item.id <= 0 || reportIndex(item.requestId) >= 0) throw "Invalid or duplicate report data in reports.txt";
            reports[reportCount++] = item;
        }
        return true;
    }
    bool loadPayments() {
        ifstream file("payments.txt");
        if (!file) return false;
        paymentCount = 0;
        while (paymentCount < MAX) {
            Payment item;
            if (!(file >> item.id)) break;
            if (!(file >> item.requestId >> item.total >> item.paid >> item.balance)) throw "Invalid data in payments.txt";
            item.refunded = 0.0;
            if (file.peek() == ' ') file >> item.refunded;
            file.ignore(1000, '\n');
            if (item.id <= 0 || item.total < 0 || item.paid < 0 || item.balance < 0 || item.refunded < 0 || paymentIndex(item.requestId) >= 0) throw "Invalid or duplicate payment data in payments.txt";
            paymentCount++;
            payments[paymentCount - 1] = item;
        }
        return true;
    }
    void loadAll() {
        bool missing = false;
        if (!loadPatients()) missing = true;
        if (!loadTests()) missing = true;
        if (!loadRequests()) missing = true;
        if (!loadSamples()) missing = true;
        if (!loadResults()) missing = true;
        if (!loadReports()) missing = true;
        if (!loadPayments()) missing = true;
        if (missing) cout << "One or more data files were not found. Missing files are treated as empty records.\n";
        validateLoadedReferences();
    }
    void validateLoadedReferences() const {
        for (int i = 0; i < requestCount; i++) {
            if (patientIndex(requests[i].patientId) < 0) throw "A request refers to a patient that is not in the data files";
            for (int j = 0; j < requests[i].testCount; j++) if (testIndex(requests[i].testIds[j]) < 0) throw "A request refers to a test that is not in the data files";
        }
        for (int i = 0; i < sampleCount; i++) if (requestIndex(samples[i].requestId) < 0) throw "A sample refers to a request that is not in the data files";
        for (int i = 0; i < resultCount; i++) {
            if (sampleIndex(results[i].sampleId) < 0 || requestIndex(results[i].requestId) < 0 || testIndex(results[i].testId) < 0) throw "A result refers to a missing related record";
        }
        for (int i = 0; i < reportCount; i++) if (requestIndex(reports[i].requestId) < 0) throw "A report refers to a missing request";
        for (int i = 0; i < paymentCount; i++) if (requestIndex(payments[i].requestId) < 0) throw "A payment refers to a missing request";
    }
    void saveBinaryPatients() const {
        ofstream file("patients.dat", ios::binary);
        if (!file) throw "Cannot create patients.dat";
        writeBinaryInt(file, patientCount);
        for (int i = 0; i < patientCount; i++) {
            writeBinaryInt(file, patients[i].id);
            writeBinaryString(file, patients[i].name);
            writeBinaryInt(file, patients[i].age);
            writeBinaryString(file, patients[i].phone);
            writeBinaryString(file, patients[i].gender);
            writeBinaryString(file, patients[i].address);
            writeBinaryString(file, patients[i].problem);
        }
        file.close();
        if (!file) throw "Error closing patients.dat";
    }
    void saveBinaryTests() const {
        ofstream file("tests.dat", ios::binary);
        if (!file) throw "Cannot create tests.dat";
        writeBinaryInt(file, testCount);
        for (int i = 0; i < testCount; i++) {
            writeBinaryInt(file, tests[i].id);
            writeBinaryString(file, tests[i].name);
            writeBinaryString(file, tests[i].department);
            writeBinaryDouble(file, tests[i].price);
            writeBinaryString(file, tests[i].sampleType);
            writeBinaryInt(file, tests[i].turnaroundHours);
        }
        file.close();
        if (!file) throw "Error closing tests.dat";
    }
    void saveBinaryRequests() const {
        ofstream file("requests.dat", ios::binary);
        if (!file) throw "Cannot create requests.dat";
        writeBinaryInt(file, requestCount);
        for (int i = 0; i < requestCount; i++) {
            writeBinaryInt(file, requests[i].id);
            writeBinaryInt(file, requests[i].patientId);
            writeBinaryInt(file, requests[i].testCount);
            for (int j = 0; j < requests[i].testCount; j++) writeBinaryInt(file, requests[i].testIds[j]);
            writeBinaryString(file, requests[i].date);
            writeBinaryString(file, requests[i].provider);
            writeBinaryString(file, requests[i].status);
        }
        file.close();
        if (!file) throw "Error closing requests.dat";
    }
    void saveBinarySamples() const {
        ofstream file("samples.dat", ios::binary);
        if (!file) throw "Cannot create samples.dat";
        writeBinaryInt(file, sampleCount);
        for (int i = 0; i < sampleCount; i++) {
            writeBinaryInt(file, samples[i].id);
            writeBinaryInt(file, samples[i].requestId);
            writeBinaryString(file, samples[i].collectionTime);
            writeBinaryString(file, samples[i].condition);
            writeBinaryString(file, samples[i].section);
            writeBinaryString(file, samples[i].status);
        }
        file.close();
        if (!file) throw "Error closing samples.dat";
    }
    void saveBinaryResults() const {
        ofstream file("results.dat", ios::binary);
        if (!file) throw "Cannot create results.dat";
        writeBinaryInt(file, resultCount);
        for (int i = 0; i < resultCount; i++) {
            writeBinaryInt(file, results[i].id);
            writeBinaryInt(file, results[i].sampleId);
            writeBinaryInt(file, results[i].requestId);
            writeBinaryInt(file, results[i].testId);
            writeBinaryString(file, results[i].value);
            writeBinaryString(file, results[i].unit);
            writeBinaryString(file, results[i].reference);
            writeBinaryString(file, results[i].enteredBy);
        }
        file.close();
        if (!file) throw "Error closing results.dat";
    }
    void saveBinaryReports() const {
        ofstream file("reports.dat", ios::binary);
        if (!file) throw "Cannot create reports.dat";
        writeBinaryInt(file, reportCount);
        for (int i = 0; i < reportCount; i++) {
            writeBinaryInt(file, reports[i].id);
            writeBinaryInt(file, reports[i].requestId);
            writeBinaryInt(file, reports[i].turnaroundHours);
            writeBinaryString(file, reports[i].date);
            writeBinaryString(file, reports[i].status);
            writeBinaryString(file, reports[i].verifiedBy);
        }
        file.close();
        if (!file) throw "Error closing reports.dat";
    }
    void saveBinaryPayments() const {
        ofstream file("payments.dat", ios::binary);
        if (!file) throw "Cannot create payments.dat";
        writeBinaryInt(file, paymentCount);
        for (int i = 0; i < paymentCount; i++) {
            writeBinaryInt(file, payments[i].id);
            writeBinaryInt(file, payments[i].requestId);
            writeBinaryDouble(file, payments[i].total);
            writeBinaryDouble(file, payments[i].paid);
            writeBinaryDouble(file, payments[i].balance);
            writeBinaryDouble(file, payments[i].refunded);
        }
        file.close();
        if (!file) throw "Error closing payments.dat";
    }
    void saveBinaryAll() const {
        saveBinaryPatients();
        saveBinaryTests();
        saveBinaryRequests();
        saveBinarySamples();
        saveBinaryResults();
        saveBinaryReports();
        saveBinaryPayments();
    }
    void loadBinaryPatients() {
        ifstream file("patients.dat", ios::binary);
        if (!file) throw "Missing patients.dat binary backup";
        patientCount = readBinaryInt(file);
        if (patientCount < 0 || patientCount > MAX) throw "Invalid patient count in binary backup";
        for (int i = 0; i < patientCount; i++) {
            patients[i].id = readBinaryInt(file);
            patients[i].name = readBinaryString(file);
            patients[i].age = readBinaryInt(file);
            patients[i].phone = readBinaryString(file);
            patients[i].gender = readBinaryString(file);
            patients[i].address = readBinaryString(file);
            patients[i].problem = readBinaryString(file);
        }
    }
    void loadBinaryTests() {
        ifstream file("tests.dat", ios::binary);
        if (!file) throw "Missing tests.dat binary backup";
        testCount = readBinaryInt(file);
        if (testCount < 0 || testCount > MAX) throw "Invalid test count in binary backup";
        for (int i = 0; i < testCount; i++) {
            tests[i].id = readBinaryInt(file);
            tests[i].name = readBinaryString(file);
            tests[i].department = readBinaryString(file);
            tests[i].price = readBinaryDouble(file);
            tests[i].sampleType = readBinaryString(file);
            tests[i].turnaroundHours = readBinaryInt(file);
        }
    }
    void loadBinaryRequests() {
        ifstream file("requests.dat", ios::binary);
        if (!file) throw "Missing requests.dat binary backup";
        requestCount = readBinaryInt(file);
        if (requestCount < 0 || requestCount > MAX) throw "Invalid request count in binary backup";
        for (int i = 0; i < requestCount; i++) {
            requests[i].id = readBinaryInt(file);
            requests[i].patientId = readBinaryInt(file);
            requests[i].testCount = readBinaryInt(file);
            if (requests[i].testCount < 1 || requests[i].testCount > MAX_TESTS_PER_REQUEST) throw "Invalid test count in binary request";
            for (int j = 0; j < requests[i].testCount; j++) requests[i].testIds[j] = readBinaryInt(file);
            requests[i].date = readBinaryString(file);
            requests[i].provider = readBinaryString(file);
            requests[i].status = readBinaryString(file);
        }
    }
    void loadBinarySamples() {
        ifstream file("samples.dat", ios::binary);
        if (!file) throw "Missing samples.dat binary backup";
        sampleCount = readBinaryInt(file);
        if (sampleCount < 0 || sampleCount > MAX) throw "Invalid sample count in binary backup";
        for (int i = 0; i < sampleCount; i++) {
            samples[i].id = readBinaryInt(file);
            samples[i].requestId = readBinaryInt(file);
            samples[i].collectionTime = readBinaryString(file);
            samples[i].condition = readBinaryString(file);
            samples[i].section = readBinaryString(file);
            samples[i].status = readBinaryString(file);
        }
    }
    void loadBinaryResults() {
        ifstream file("results.dat", ios::binary);
        if (!file) throw "Missing results.dat binary backup";
        resultCount = readBinaryInt(file);
        if (resultCount < 0 || resultCount > MAX) throw "Invalid result count in binary backup";
        for (int i = 0; i < resultCount; i++) {
            results[i].id = readBinaryInt(file);
            results[i].sampleId = readBinaryInt(file);
            results[i].requestId = readBinaryInt(file);
            results[i].testId = readBinaryInt(file);
            results[i].value = readBinaryString(file);
            results[i].unit = readBinaryString(file);
            results[i].reference = readBinaryString(file);
            results[i].enteredBy = readBinaryString(file);
        }
    }
    void loadBinaryReports() {
        ifstream file("reports.dat", ios::binary);
        if (!file) throw "Missing reports.dat binary backup";
        reportCount = readBinaryInt(file);
        if (reportCount < 0 || reportCount > MAX) throw "Invalid report count in binary backup";
        for (int i = 0; i < reportCount; i++) {
            reports[i].id = readBinaryInt(file);
            reports[i].requestId = readBinaryInt(file);
            reports[i].turnaroundHours = readBinaryInt(file);
            reports[i].date = readBinaryString(file);
            reports[i].status = readBinaryString(file);
            reports[i].verifiedBy = readBinaryString(file);
        }
    }
    void loadBinaryPayments() {
        ifstream file("payments.dat", ios::binary);
        if (!file) throw "Missing payments.dat binary backup";
        paymentCount = readBinaryInt(file);
        if (paymentCount < 0 || paymentCount > MAX) throw "Invalid payment count in binary backup";
        for (int i = 0; i < paymentCount; i++) {
            payments[i].id = readBinaryInt(file);
            payments[i].requestId = readBinaryInt(file);
            payments[i].total = readBinaryDouble(file);
            payments[i].paid = readBinaryDouble(file);
            payments[i].balance = readBinaryDouble(file);
            payments[i].refunded = readBinaryDouble(file);
        }
    }
    void loadBinaryAll() {
        loadBinaryPatients();
        loadBinaryTests();
        loadBinaryRequests();
        loadBinarySamples();
        loadBinaryResults();
        loadBinaryReports();
        loadBinaryPayments();
        validateLoadedReferences();
    }
    void saveAll() const {
        savePatients();
        saveTests();
        saveRequests();
        saveSamples();
        saveResults();
        saveReports();
        savePayments();
    }
public:
    LaboratorySystem() : patientCount(0), testCount(0), requestCount(0), sampleCount(0), resultCount(0), reportCount(0), paymentCount(0) {
        loadAll();
    }
    void registerPatient() {
        if (patientCount >= MAX) throw "Patient storage capacity is full";
        Patient item;
        item.id = readInt("Enter unique patient ID: ", 1);
        if (patientIndex(item.id) >= 0) throw "Duplicate patient ID. Registration rejected";
        item.name = readText("Enter patient name: ");
        item.age = readInt("Enter age (1-120): ", 1, 120);
        item.phone = readText("Enter contact number: ");
        item.gender = readText("Enter gender: ");
        item.address = readText("Enter address: ");
        item.problem = readText("Enter administrative information: ");
        patients[patientCount++] = item;
        saveAll();
        cout << "Patient registered successfully. Patient ID: " << item.id << "\n";
    }
    void searchPatient() const {
        int id = readInt("Enter patient ID to search: ", 1);
        int position = patientIndex(id);
        if (position < 0) cout << "Patient not found.\n";
        else patients[position].display();
    }
    void updatePatient() {
        int id = readInt("Enter patient ID to update: ", 1);
        int position = patientIndex(id);
        if (position < 0) throw "Patient not found";
        cout << "Enter the updated patient details.\n";
        patients[position].name = readText("Name: ");
        patients[position].age = readInt("Age (1-120): ", 1, 120);
        patients[position].phone = readText("Contact number: ");
        patients[position].gender = readText("Gender: ");
        patients[position].address = readText("Address: ");
        patients[position].problem = readText("Administrative information: ");
        saveAll();
        cout << "Patient details updated successfully.\n";
    }
    void listPatients() const {
        if (patientCount == 0) { cout << "No patient records.\n"; return; }
        for (int i = 0; i < patientCount; i++) patients[i].display();
    }
    void addTest() {
        if (testCount >= MAX) throw "Test catalogue capacity is full";
        Test item;
        item.id = readInt("Enter unique test ID/code: ", 1);
        if (testIndex(item.id) >= 0) throw "Duplicate test ID. Registration rejected";
        item.name = readText("Test name: ");
        item.department = readText("Department/section: ");
        item.price = readMoney("Test price (Rs.): ");
        item.sampleType = readText("Sample type: ");
        item.turnaroundHours = readInt("Estimated turnaround time in hours: ", 1, 8760);
        tests[testCount++] = item;
        saveAll();
        cout << "Test added to catalogue successfully.\n";
    }
    void listTests() const {
        if (testCount == 0) { cout << "No tests in catalogue.\n"; return; }
        for (int i = 0; i < testCount; i++) tests[i].display();
    }
    void createRequest() {
        if (requestCount >= MAX) throw "Request storage capacity is full";
        TestRequest item;
        item.id = readInt("Enter unique request ID: ", 1);
        if (requestIndex(item.id) >= 0) throw "Duplicate request ID. Request rejected";
        item.patientId = readInt("Enter registered patient ID: ", 1);
        if (patientIndex(item.patientId) < 0) throw "Unknown patient ID. Request rejected";
        item.date = readDate("Request date (DD-MM-YYYY): ");
        item.provider = readText("Referring provider: ");
        item.testCount = readInt("Number of tests (1-5): ", 1, MAX_TESTS_PER_REQUEST);
        for (int j = 0; j < item.testCount; j++) {
            item.testIds[j] = readInt("Enter test code: ", 1);
            if (testIndex(item.testIds[j]) < 0) throw "Unknown test code. Request rejected";
            for (int k = 0; k < j; k++) if (item.testIds[k] == item.testIds[j]) throw "A test cannot be repeated in the same request";
        }
        item.status = "Pending";
        requests[requestCount++] = item;
        saveAll();
        cout << "Test request created successfully. Request ID: " << item.id << "\n";
    }
    void listRequests() const {
        if (requestCount == 0) { cout << "No test requests.\n"; return; }
        for (int i = 0; i < requestCount; i++) requests[i].display();
    }
    void cancelRequest() {
        int id = readInt("Request ID to cancel: ", 1);
        int position = requestIndex(id);
        if (position < 0) throw "Request not found";
        if (requests[position].status != "Pending") throw "Only an eligible pending request can be cancelled";
        for (int i = 0; i < sampleCount; i++) if (samples[i].requestId == id) throw "A request with a collected sample cannot be cancelled through this option";
        if (reportIndex(id) >= 0) throw "A request with a generated report cannot be cancelled";
        int paymentPosition = paymentIndex(id);
        if (paymentPosition >= 0) {
            Payment &payment = payments[paymentPosition];
            double refundAmount = payment.paid - payment.refunded;
            if (refundAmount > 0.0) {
                payment.refunded += refundAmount;
                appendHistory("payment_history.txt", "Request " + to_string(id) + " cancelled; refund issued: Rs." + to_string(refundAmount));
            }
            payment.balance = 0.0;
        }
        requests[position].status = "Cancelled";
        saveAll();
        cout << "Request cancelled successfully. Any amount already received has been recorded as refunded.\n";
    }
    void collectSample() {
        if (sampleCount >= MAX) throw "Sample storage capacity is full";
        SampleTracking item;
        item.id = readInt("Enter unique sample ID: ", 1);
        if (sampleIndex(item.id) >= 0) throw "Duplicate sample ID. Sample rejected";
        item.requestId = readInt("Enter request ID: ", 1);
        int requestPosition = requestIndex(item.requestId);
        if (requestPosition < 0) throw "Unknown request ID. Sample collection rejected";
        for (int i = 0; i < sampleCount; i++) if (samples[i].requestId == item.requestId) throw "A sample has already been allocated to this request";
        if (requests[requestPosition].status != "Pending") throw "Only pending requests can receive a sample";
        item.collectionTime = readText("Collection date/time (DD-MM-YYYY or DD-MM-YYYY HH:MM): ");
        if (!validCollectionDateTime(item.collectionTime)) throw "Enter a valid collection date/time";
        item.condition = readText("Sample condition (Good/Damaged/Insufficient): ");
        string condition = lowerText(item.condition);
        if (condition != "good" && condition != "damaged" && condition != "insufficient") throw "Sample condition must be Good, Damaged or Insufficient";
        if (condition == "good") item.condition = "Good";
        else if (condition == "damaged") item.condition = "Damaged";
        else item.condition = "Insufficient";
        item.status = "Collected";
        samples[sampleCount++] = item;
        requests[requestPosition].status = "Sample Collected";
        saveAll();
        cout << "Sample collected successfully. Sample ID: " << item.id << "\n";
    }
    void updateSampleStatus() {
        int id = readInt("Enter sample ID: ", 1);
        int position = sampleIndex(id);
        if (position < 0) throw "Sample not found";
        cout << "1. Accept sample\n2. Reject sample\n3. Mark sample as Processing\n";
        int choice = readMenuChoice("Choose status operation: ", 1, 3);
        if (choice == -1) throw "Input ended unexpectedly";
        if (choice == 1) {
            if (samples[position].status != "Collected") throw "Only collected samples can be accepted";
            if (samples[position].condition != "Good") throw "Damaged or insufficient samples cannot be accepted";
            samples[position].status = "Accepted";
        } else if (choice == 2) {
            if (samples[position].status != "Collected" && samples[position].status != "Accepted") throw "This sample cannot be rejected in its current status";
            samples[position].status = "Rejected";
            int ri = requestIndex(samples[position].requestId);
            if (ri >= 0) requests[ri].status = "Sample Rejected";
        } else {
            processSampleAt(position);
        }
        saveAll();
        cout << "Sample status updated to " << samples[position].status << ".\n";
    }
    void processSampleAt(int position) {
        if (position < 0 || position >= sampleCount) throw "Invalid sample position";
        if (samples[position].status != "Accepted") throw "Only accepted samples can be processed";
        samples[position].section = readText("Assign laboratory section: ");
        samples[position].status = "Processing";
        int ri = requestIndex(samples[position].requestId);
        if (ri >= 0) requests[ri].status = "Processing";
    }
    void processNextAcceptedSample() {
        for (int i = 0; i < sampleCount; i++) {
            if (samples[i].status == "Accepted") {
                cout << "Processing the oldest accepted sample first. Sample ID: " << samples[i].id << "\n";
                processSampleAt(i);
                saveAll();
                cout << "Sample " << samples[i].id << " is now Processing.\n";
                return;
            }
        }
        cout << "No accepted samples are waiting in the processing queue.\n";
    }
    void listSamples() const {
        if (sampleCount == 0) { cout << "No sample records.\n"; return; }
        for (int i = 0; i < sampleCount; i++) samples[i].display();
    }
    void enterResult() {
        if (resultCount >= MAX) throw "Result storage capacity is full";
        int sampleId = readInt("Enter sample ID: ", 1);
        int samplePosition = sampleIndex(sampleId);
        if (samplePosition < 0) throw "Sample not found";
        if (samples[samplePosition].status != "Processing") throw "Result entry is allowed only for a sample in Processing status";
        int requestPosition = requestIndex(samples[samplePosition].requestId);
        if (requestPosition < 0) throw "Related request not found";
        int testId = readInt("Enter test code for this result: ", 1);
        bool belongs = false;
        for (int j = 0; j < requests[requestPosition].testCount; j++) if (requests[requestPosition].testIds[j] == testId) belongs = true;
        if (!belongs || testIndex(testId) < 0) throw "Selected test is not part of this request";
        if (hasResult(sampleId, testId)) throw "A result already exists for this sample and test. Use correction instead";
        ResultRecord item;
        item.id = nextResultId();
        item.sampleId = sampleId;
        item.requestId = samples[samplePosition].requestId;
        item.testId = testId;
        item.value = readText("Result value/text: ");
        item.unit = readText("Unit: ");
        item.reference = readText("Reference information: ");
        item.enteredBy = readText("Authorized staff name: ");
        results[resultCount++] = item;
        if (requestHasAllResults(requestPosition, sampleId)) requests[requestPosition].status = "Results Completed";
        saveAll();
        cout << "Result entered successfully. Result ID: " << item.id << "\n";
    }
    void correctResult() {
        int id = readInt("Enter result ID to correct: ", 1);
        int position = resultIndex(id);
        if (position < 0) throw "Result not found";
        string history = "Result ID " + to_string(id) + " old value " + results[position].value + " old unit " + results[position].unit + " old reference " + results[position].reference;
        appendHistory("result_correction_history.txt", history);
        results[position].value = readText("Corrected result value/text: ");
        results[position].unit = readText("Corrected unit: ");
        results[position].reference = readText("Updated reference information: ");
        results[position].enteredBy = readText("Authorized staff name: ");
        saveAll();
        cout << "Result correction saved. Previous values are preserved in result_correction_history.txt.\n";
    }
    void listResults() const {
        if (resultCount == 0) { cout << "No result records.\n"; return; }
        for (int i = 0; i < resultCount; i++) results[i].display();
    }
    void generateReport() {
        if (reportCount >= MAX) throw "Report storage capacity is full";
        int requestId = readInt("Enter request ID: ", 1);
        int requestPosition = requestIndex(requestId);
        if (requestPosition < 0) throw "Request not found";
        if (reportIndex(requestId) >= 0) throw "A report already exists for this request";
        int samplePosition = -1;
        for (int i = 0; i < sampleCount; i++) if (samples[i].requestId == requestId) samplePosition = i;
        if (samplePosition < 0 || samples[samplePosition].status != "Processing") throw "A processed sample is required before report generation";
        if (!requestHasAllResults(requestPosition, samples[samplePosition].id)) throw "All requested test results must be entered before report generation";
        ReportRecord item;
        item.id = nextReportId();
        item.requestId = requestId;
        item.date = readDate("Report date (DD-MM-YYYY): ");
        item.turnaroundHours = readInt("Actual turnaround time in hours: ", 0, 8760);
        item.status = "Draft";
        reports[reportCount++] = item;
        requests[requestPosition].status = "Report Draft";
        saveAll();
        displayCompleteReport(reportCount - 1);
    }
    void displayCompleteReport(int reportPosition) const {
        const ReportRecord &report = reports[reportPosition];
        int ri = requestIndex(report.requestId);
        if (ri < 0) return;
        int pi = patientIndex(requests[ri].patientId);
        cout << "\n================ LABORATORY REPORT ================\n";
        cout << "Report ID: " << report.id << "\nRequest ID: " << report.requestId << "\nReport date: " << report.date << "\n";
        if (pi >= 0) cout << "Patient: " << patients[pi].name << " (ID " << patients[pi].id << ")\n";
        cout << "Requested tests and results:\n";
        for (int j = 0; j < requests[ri].testCount; j++) {
            int ti = testIndex(requests[ri].testIds[j]);
            if (ti >= 0) cout << "Test: " << tests[ti].name << " (ID " << tests[ti].id << ")\n";
            for (int k = 0; k < resultCount; k++) if (results[k].requestId == report.requestId && results[k].testId == requests[ri].testIds[j]) results[k].display();
        }
        cout << "Report status: " << report.status << "\n====================================================\n";
    }
    void updateReportStatus() {
        int requestId = readInt("Enter request ID: ", 1);
        int position = reportIndex(requestId);
        if (position < 0) throw "Report not found";
        cout << "1. Verify report\n2. Release report\n3. Mark report as Collected\n";
        int choice = readMenuChoice("Choose report operation: ", 1, 3);
        if (choice == -1) throw "Input ended unexpectedly";
        if (choice == 1) {
            if (reports[position].status != "Draft") throw "Only Draft reports can be verified";
            reports[position].verifiedBy = readText("Authorized verifier name: ");
            reports[position].status = "Verified";
        } else if (choice == 2) {
            if (reports[position].status != "Verified") throw "A report must be verified before it can be released";
            reports[position].status = "Released";
        } else {
            if (reports[position].status != "Released") throw "Only Released reports can be marked Collected";
            reports[position].status = "Collected";
        }
        int ri = requestIndex(requestId);
        if (ri >= 0) requests[ri].status = reports[position].status;
        saveAll();
        cout << "Report status updated to " << reports[position].status << ".\n";
    }
    void listReports() const {
        if (reportCount == 0) { cout << "No report records.\n"; return; }
        for (int i = 0; i < reportCount; i++) displayCompleteReport(i);
    }
    void createPayment() {
        if (paymentCount >= MAX) throw "Payment storage capacity is full";
        int requestId = readInt("Enter request ID to bill: ", 1);
        int ri = requestIndex(requestId);
        if (ri < 0) throw "Request not found";
        if (requests[ri].status == "Cancelled") throw "A cancelled request cannot be billed";
        if (paymentIndex(requestId) >= 0) throw "A payment record already exists. Use additional payment instead";
        Payment item;
        item.id = nextPaymentId();
        item.requestId = requestId;
        item.total = requestTotal(ri);
        cout << fixed << setprecision(2) << "Calculated total charge: Rs." << item.total << "\n";
        item.paid = readMoney("Amount paid now (Rs.): ", 0.0, item.total);
        item.balance = item.total - item.paid;
        payments[paymentCount++] = item;
        saveAll();
        cout << "Payment recorded. Receipt:\n";
        item.display();
    }
    void collectPayment() {
        int requestId = readInt("Enter request ID: ", 1);
        int position = paymentIndex(requestId);
        if (position < 0) throw "Billing record not found";
        int ri = requestIndex(requestId);
        if (ri >= 0 && requests[ri].status == "Cancelled") throw "No additional payment is allowed for a cancelled request";
        if (payments[position].balance <= 0.0) throw "There is no outstanding balance";
        double amount = readMoney("Additional payment (Rs.): ", 0.01, payments[position].balance);
        payments[position].paid += amount;
        payments[position].balance = payments[position].total - payments[position].paid;
        saveAll();
        cout << "Additional payment recorded. Updated receipt:\n";
        payments[position].display();
    }
    void listPayments() const {
        if (paymentCount == 0) { cout << "No payment records.\n"; return; }
        for (int i = 0; i < paymentCount; i++) payments[i].display();
    }
    void laboratorySummary() const {
        int pending = 0, completed = 0, rejected = 0, accepted = 0, processing = 0;
        int draft = 0, verified = 0, released = 0, collected = 0;
        double revenue = 0.0, balance = 0.0, refunds = 0.0;
        for (int i = 0; i < requestCount; i++) {
            if (requests[i].status == "Pending" || requests[i].status == "Sample Collected" || requests[i].status == "Processing") pending++;
            if (requests[i].status == "Results Completed" || requests[i].status == "Report Draft" || requests[i].status == "Verified" || requests[i].status == "Released" || requests[i].status == "Collected") completed++;
        }
        for (int i = 0; i < sampleCount; i++) {
            if (samples[i].status == "Rejected") rejected++;
            if (samples[i].status == "Accepted") accepted++;
            if (samples[i].status == "Processing") processing++;
        }
        for (int i = 0; i < reportCount; i++) {
            if (reports[i].status == "Draft") draft++;
            else if (reports[i].status == "Verified") verified++;
            else if (reports[i].status == "Released") released++;
            else if (reports[i].status == "Collected") collected++;
        }
        for (int i = 0; i < paymentCount; i++) {
            revenue += payments[i].paid - payments[i].refunded;
            balance += payments[i].balance;
            refunds += payments[i].refunded;
        }
        cout << "\n================ LABORATORY SUMMARY ================\n";
        cout << "Patient records: " << patientCount << "\nTest catalogue entries: " << testCount
             << "\nTest requests: " << requestCount << "\nSamples: " << sampleCount
             << "\nResult records: " << resultCount << "\nReports: " << reportCount
             << "\nPayment records: " << paymentCount << "\n\n";
        cout << "Pending/in-progress requests: " << pending << "\nCompleted requests: " << completed
             << "\nAccepted samples waiting: " << accepted << "\nSamples processing: " << processing
             << "\nRejected samples: " << rejected << "\nDraft reports: " << draft
             << "\nVerified reports: " << verified << "\nReleased reports: " << released
             << "\nCollected reports: " << collected << "\n";
        cout << fixed << setprecision(2) << "\nNet revenue collected: Rs." << revenue
             << "\nRefunds: Rs." << refunds << "\nOutstanding balance: Rs." << balance << "\n";
        if (reportCount == 0) cout << "Average turnaround time: No report data available\n";
        else {
            double totalHours = 0.0;
            for (int i = 0; i < reportCount; i++) totalHours += reports[i].turnaroundHours;
            cout << "Average turnaround time: " << totalHours / reportCount << " hours\n";
        }
        cout << "Daily report workload:\n";
        if (reportCount == 0) cout << "No reports available.\n";
        for (int i = 0; i < reportCount; i++) {
            bool alreadyShown = false;
            for (int j = 0; j < i; j++) if (reports[j].date == reports[i].date) alreadyShown = true;
            if (!alreadyShown) {
                int count = 0;
                for (int j = 0; j < reportCount; j++) if (reports[j].date == reports[i].date) count++;
                cout << reports[i].date << ": " << count << " report(s)\n";
            }
        }
        cout << "=====================================================\n";
    }
    void pendingReport() const {
        bool found = false;
        cout << "\nPENDING AND IN-PROGRESS REQUESTS\n";
        for (int i = 0; i < requestCount; i++) {
            if (requests[i].status == "Pending" || requests[i].status == "Sample Collected" || requests[i].status == "Processing") {
                requests[i].display();
                found = true;
            }
        }
        if (!found) cout << "No pending records.\n";
    }
    void rejectedReport() const {
        bool found = false;
        cout << "\nREJECTED SAMPLES\n";
        for (int i = 0; i < sampleCount; i++) if (samples[i].status == "Rejected") { samples[i].display(); found = true; }
        if (!found) cout << "No rejected samples.\n";
    }
    void releasedReport() const {
        bool found = false;
        cout << "\nRELEASED AND COLLECTED REPORTS\n";
        for (int i = 0; i < reportCount; i++) {
            if (reports[i].status == "Released" || reports[i].status == "Collected") {
                reports[i].display();
                found = true;
            }
        }
        if (!found) cout << "No released reports.\n";
    }
    void overdueReport() const {
        bool found = false;
        long long today = dateNumber(currentDate());
        cout << "\nOVERDUE PENDING REQUESTS (based on catalogue turnaround hours)\n";
        for (int i = 0; i < requestCount; i++) {
            if (requests[i].status == "Pending" || requests[i].status == "Sample Collected" || requests[i].status == "Processing") {
                long long started = dateNumber(requests[i].date);
                int allowedHours = requestTurnaround(i);
                long long elapsedHours = (today - started) * 24;
                if (started >= 0 && elapsedHours > allowedHours) {
                    requests[i].display();
                    cout << "Expected turnaround: " << allowedHours << " hours; elapsed at least: " << elapsedHours << " hours\n";
                    found = true;
                }
            }
        }
        if (!found) cout << "No overdue requests found.\n";
    }
    void lowAvailabilityReport() const {
        bool found = false;
        cout << "\nLOW RECORD-STORAGE AVAILABILITY\n";
        if (MAX - patientCount <= 10) { cout << "Patients: only " << MAX - patientCount << " slots remain\n"; found = true; }
        if (MAX - testCount <= 10) { cout << "Tests: only " << MAX - testCount << " slots remain\n"; found = true; }
        if (MAX - requestCount <= 10) { cout << "Requests: only " << MAX - requestCount << " slots remain\n"; found = true; }
        if (MAX - sampleCount <= 10) { cout << "Samples: only " << MAX - sampleCount << " slots remain\n"; found = true; }
        if (MAX - resultCount <= 10) { cout << "Results: only " << MAX - resultCount << " slots remain\n"; found = true; }
        if (MAX - reportCount <= 10) { cout << "Reports: only " << MAX - reportCount << " slots remain\n"; found = true; }
        if (MAX - paymentCount <= 10) { cout << "Payments: only " << MAX - paymentCount << " slots remain\n"; found = true; }
        if (!found) cout << "No low-availability categories. All record categories have more than 10 slots remaining.\n";
    }
    void filterRecords() const {
        cout << "\nFILTER RECORDS\n1. Requests by status\n2. Requests by date\n3. Samples by status\n4. Tests by department\n5. Reports by status\n6. Patients by gender\n";
        int choice = readMenuChoice("Choose filter: ", 1, 6);
        if (choice == -1) throw "Input ended unexpectedly";
        bool found = false;
        if (choice == 1) {
            string wanted = lowerText(readText("Enter request status: "));
            for (int i = 0; i < requestCount; i++) if (lowerText(requests[i].status) == wanted) { requests[i].display(); found = true; }
        } else if (choice == 2) {
            string wanted = readDate("Enter request date (DD-MM-YYYY): ");
            for (int i = 0; i < requestCount; i++) if (requests[i].date == wanted) { requests[i].display(); found = true; }
        } else if (choice == 3) {
            string wanted = lowerText(readText("Enter sample status: "));
            for (int i = 0; i < sampleCount; i++) if (lowerText(samples[i].status) == wanted) { samples[i].display(); found = true; }
        } else if (choice == 4) {
            string wanted = lowerText(readText("Enter test department: "));
            for (int i = 0; i < testCount; i++) if (lowerText(tests[i].department) == wanted) { tests[i].display(); found = true; }
        } else if (choice == 5) {
            string wanted = lowerText(readText("Enter report status: "));
            for (int i = 0; i < reportCount; i++) if (lowerText(reports[i].status) == wanted) { reports[i].display(); found = true; }
        } else {
            string wanted = lowerText(readText("Enter patient gender: "));
            for (int i = 0; i < patientCount; i++) if (lowerText(patients[i].gender) == wanted) { patients[i].display(); found = true; }
        }
        if (!found) cout << "No records match the selected filter.\n";
    }
    void sortRecords() const {
        cout << "\nSORT RECORDS\n1. Patients by name\n2. Tests by price (low to high)\n3. Requests by date (oldest first)\n4. Payments by balance (high to low)\n";
        int choice = readMenuChoice("Choose sorting option: ", 1, 4);
        if (choice == -1) throw "Input ended unexpectedly";
        if (choice == 1) {
            Patient copy[MAX];
            for (int i = 0; i < patientCount; i++) copy[i] = patients[i];
            for (int i = 0; i < patientCount - 1; i++) for (int j = 0; j < patientCount - i - 1; j++)
                if (lowerText(copy[j].name) > lowerText(copy[j + 1].name)) { Patient temp = copy[j]; copy[j] = copy[j + 1]; copy[j + 1] = temp; }
            if (patientCount == 0) cout << "No patient records to sort.\n";
            for (int i = 0; i < patientCount; i++) copy[i].display();
        } else if (choice == 2) {
            Test copy[MAX];
            for (int i = 0; i < testCount; i++) copy[i] = tests[i];
            for (int i = 0; i < testCount - 1; i++) for (int j = 0; j < testCount - i - 1; j++)
                if (copy[j].price > copy[j + 1].price) { Test temp = copy[j]; copy[j] = copy[j + 1]; copy[j + 1] = temp; }
            if (testCount == 0) cout << "No tests to sort.\n";
            for (int i = 0; i < testCount; i++) copy[i].display();
        } else if (choice == 3) {
            TestRequest copy[MAX];
            for (int i = 0; i < requestCount; i++) copy[i] = requests[i];
            for (int i = 0; i < requestCount - 1; i++) for (int j = 0; j < requestCount - i - 1; j++)
                if (dateNumber(copy[j].date) > dateNumber(copy[j + 1].date)) { TestRequest temp = copy[j]; copy[j] = copy[j + 1]; copy[j + 1] = temp; }
            if (requestCount == 0) cout << "No requests to sort.\n";
            for (int i = 0; i < requestCount; i++) copy[i].display();
        } else {
            Payment copy[MAX];
            for (int i = 0; i < paymentCount; i++) copy[i] = payments[i];
            for (int i = 0; i < paymentCount - 1; i++) for (int j = 0; j < paymentCount - i - 1; j++)
                if (copy[j].balance < copy[j + 1].balance) { Payment temp = copy[j]; copy[j] = copy[j + 1]; copy[j + 1] = temp; }
            if (paymentCount == 0) cout << "No payments to sort.\n";
            for (int i = 0; i < paymentCount; i++) copy[i].display();
        }
    }
    void exceptionReport() const {
        cout << "\nEXCEPTION REPORTS\n1. Pending requests\n2. Overdue pending requests\n3. Low record availability\n";
        int choice = readMenuChoice("Choose exception report: ", 1, 3);
        if (choice == -1) throw "Input ended unexpectedly";
        if (choice == 1) pendingReport();
        else if (choice == 2) overdueReport();
        else lowAvailabilityReport();
    }
    bool sameSampleRecords(const SampleTracking saved[], int savedCount) const {
        if (savedCount != sampleCount) return false;
        for (int i = 0; i < savedCount; i++) {
            if (saved[i].id != samples[i].id || saved[i].requestId != samples[i].requestId ||
                saved[i].collectionTime != samples[i].collectionTime || saved[i].condition != samples[i].condition ||
                saved[i].section != samples[i].section || saved[i].status != samples[i].status) return false;
        }
        return true;
    }
    void verifyBinaryPersistence() {
        SampleTracking savedSamples[MAX];
        int savedSampleCount = sampleCount;
        for (int i = 0; i < sampleCount; i++) savedSamples[i] = samples[i];
        saveBinaryAll();
        loadBinaryAll();
        if (!sameSampleRecords(savedSamples, savedSampleCount)) throw "Binary sample data did not match the saved sample records";
        cout << "Binary files written and read successfully. Sample record count restored: " << sampleCount << "\n";
        if (sampleCount == 0) cout << "No sample records existed; the empty sample file was also restored correctly.\n";
        else {
            cout << "Restored sample records:\n";
            for (int i = 0; i < sampleCount; i++) samples[i].display();
        }
    }
    void binaryRestore() {
        loadBinaryAll();
        saveAll();
        cout << "All seven binary data files were read and restored to the text data files.\n";
    }
    void saveAndExit() {
        saveAll();
        saveBinaryAll();
        cout << "All patient, test, request, sample, result, report and payment records were saved in text and binary files.\n";
    }
    void menu() {
        bool running = true;
        while (running) {
            cout << "\n========== MEDICAL LABORATORY MANAGEMENT SYSTEM ==========\n";
            cout << "1. Patient and Test Catalogue Management\n";
            cout << "2. Test Request and Sample Tracking\n";
            cout << "3. Processing and Result Entry\n";
            cout << "4. Report Generation and Delivery\n";
            cout << "5. Billing, Filtering, Sorting and Laboratory Reports\n";
            cout << "6. Save Records and Exit\n";
            int choice = readMenuChoice("Enter your choice: ", 1, 6);
            if (choice == -1) { cout << "Input ended. Program closed safely.\n"; break; }
            try {
                int sub;
                if (choice == 1) {
                    cout << "\nPATIENT AND TEST CATALOGUE\n1. Register patient\n2. Search patient\n3. Update patient\n4. View patients\n5. Add laboratory test\n6. View test catalogue\n0. Back\n";
                    sub = readMenuChoice("Choose operation: ", 0, 6);
                    if (sub == -1) { running = false; continue; }
                    if (sub == 1) registerPatient();
                    else if (sub == 2) searchPatient();
                    else if (sub == 3) updatePatient();
                    else if (sub == 4) listPatients();
                    else if (sub == 5) addTest();
                    else if (sub == 6) listTests();
                } else if (choice == 2) {
                    cout << "\nTEST REQUEST AND SAMPLE TRACKING\n1. Create test request\n2. View requests\n3. Cancel pending request\n4. Collect sample\n5. Update sample status\n6. View samples\n0. Back\n";
                    sub = readMenuChoice("Choose operation: ", 0, 6);
                    if (sub == -1) { running = false; continue; }
                    if (sub == 1) createRequest();
                    else if (sub == 2) listRequests();
                    else if (sub == 3) cancelRequest();
                    else if (sub == 4) collectSample();
                    else if (sub == 5) updateSampleStatus();
                    else if (sub == 6) listSamples();
                } else if (choice == 3) {
                    cout << "\nPROCESSING AND RESULT ENTRY\n1. Process next accepted sample (FIFO)\n2. Enter test result\n3. Correct existing result\n4. View results\n0. Back\n";
                    sub = readMenuChoice("Choose operation: ", 0, 4);
                    if (sub == -1) { running = false; continue; }
                    if (sub == 1) processNextAcceptedSample();
                    else if (sub == 2) enterResult();
                    else if (sub == 3) correctResult();
                    else if (sub == 4) listResults();
                } else if (choice == 4) {
                    cout << "\nREPORT GENERATION AND DELIVERY\n1. Generate report\n2. Verify, release or collect report\n3. View reports\n0. Back\n";
                    sub = readMenuChoice("Choose operation: ", 0, 3);
                    if (sub == -1) { running = false; continue; }
                    if (sub == 1) generateReport();
                    else if (sub == 2) updateReportStatus();
                    else if (sub == 3) listReports();
                } else if (choice == 5) {
                    cout << "\nBILLING AND LABORATORY REPORTS\n1. Create bill and receipt\n2. Record additional payment\n3. View payments\n4. Laboratory summary\n5. Pending requests report\n6. Rejected samples report\n7. Released reports summary\n8. Filter records\n9. Sort records\n10. Exception reports\n11. Save and verify binary persistence\n12. Restore all records from binary files\n0. Back\n";
                    sub = readMenuChoice("Choose operation: ", 0, 12);
                    if (sub == -1) { running = false; continue; }
                    if (sub == 1) createPayment();
                    else if (sub == 2) collectPayment();
                    else if (sub == 3) listPayments();
                    else if (sub == 4) laboratorySummary();
                    else if (sub == 5) pendingReport();
                    else if (sub == 6) rejectedReport();
                    else if (sub == 7) releasedReport();
                    else if (sub == 8) filterRecords();
                    else if (sub == 9) sortRecords();
                    else if (sub == 10) exceptionReport();
                    else if (sub == 11) verifyBinaryPersistence();
                    else if (sub == 12) binaryRestore();
                } else {
                    saveAndExit();
                    running = false;
                }
            } catch (const char *message) {
                cout << "Operation failed: " << message << "\n";
            } catch (const exception &error) {
                cout << "Operation failed: " << error.what() << "\n";
            }
        }
    }
};
int main() {
    try {
        LaboratorySystem system;
        system.menu();
    } catch (const char *message) {
        cout << "System error: " << message << "\n";
        return 1;
    } catch (const exception &error) {
        cout << "Unexpected system error: " << error.what() << "\n";
        return 1;
    }
    return 0;
}
