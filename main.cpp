#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
using namespace std;
const int MAX = 100;
const int MAX_TESTS_PER_REQUEST = 5;
string readText(const string &prompt) {
    string value;
    cout << prompt;
    getline(cin, value);
    while (value.empty()) {
        cout << "This field is mandatory. Enter again: ";
        getline(cin, value);
    }
    return value;
}
int readInt(const string &prompt, int minimum = 0, int maximum = 1000000000) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= minimum && value <= maximum) {
            cin.ignore(1000, '\n');
            return value;
        }
        cout << "Invalid numeric value. Try again.\n";
        cin.clear();
        cin.ignore(1000, '\n');
    }
}
double readMoney(const string &prompt) {
    double value;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= 0) {
            cin.ignore(1000, '\n');
            return value;
        }
        cout << "Enter a valid non-negative amount.\n";
        cin.clear();
        cin.ignore(1000, '\n');
    }
}
class Patient {
    public:
    int id, age;
    string name, phone, gender, address, problem;
    Patient() : id(0), age(0) {
    }
    void display() const {
        cout << "\nPatient ID: " << id << "\nName: " << name << "\nAge: " << age
        << "\nContact: " << phone << "\nGender: " << gender
        << "\nAddress: " << address << "\nProblem: " << problem << "\n";
    }
};
class Test {
    public:
    int id, price, turnaroundHours;
    string name, department, sampleType;
    Test() : id(0), price(0), turnaroundHours(0) {
    }
    void display() const {
        cout << "\nTest ID: " << id << "\nName: " << name << "\nDepartment: " << department
        << "\nPrice: Rs." << price << "\nSample type: " << sampleType
        << "\nTurnaround time: " << turnaroundHours << " hours\n";
    }
};
class TestRequest {
    public:
    int id, patientId, testCount, testIds[MAX_TESTS_PER_REQUEST];
    string date, provider, status;
    TestRequest() : id(0), patientId(0), testCount(0), status("Pending") {
    }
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
    SampleTracking() : id(0), requestId(0), status("Collected") {
    }
    void display() const {
        cout << "\nSample ID: " << id << "\nRequest ID: " << requestId
        << "\nCollection time/date: " << collectionTime << "\nCondition: " << condition
        << "\nLaboratory section: " << section << "\nStatus: " << status << "\n";
    }
};
class ResultRecord {
    public:
    int id, sampleId, requestId, testId;
    string value, unit, reference, enteredBy;
    ResultRecord() : id(0), sampleId(0), requestId(0), testId(0) {
    }
    void display() const {
        cout << "\nResult ID: " << id << "\nSample ID: " << sampleId << "\nRequest ID: " << requestId
        << "\nTest ID: " << testId << "\nResult: " << value << " " << unit
        << "\nReference information: " << reference << "\nEntered by: " << enteredBy << "\n";
    }
};
class ReportRecord {
    public:
    int id, requestId;
    string date, status, verifiedBy;
    int turnaroundHours;
    ReportRecord() : id(0), requestId(0), status("Draft"), turnaroundHours(0) {
    }
};
class Payment {
    public:
    int id, requestId;
    double total, paid, balance;
    Payment() : id(0), requestId(0), total(0), paid(0), balance(0) {
    }
    void display() const {
        cout << fixed << setprecision(2) << "\nReceipt ID: " << id << "\nRequest ID: " << requestId
        << "\nTotal: Rs." << total << "\nPaid: Rs." << paid
        << "\nBalance: Rs." << balance << "\nPayment status: "
        << (balance == 0 ? "Paid" : (paid > 0 ? "Partially paid" : "Pending")) << "\n";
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
        for (int i=0;i<patientCount;i++) if(patients[i].id==id) return i;
        return -1;
    }
    int testIndex(int id) const {
        for (int i=0;i<testCount;i++) if(tests[i].id==id) return i;
        return -1;
    }
    int requestIndex(int id) const {
        for (int i=0;i<requestCount;i++) if(requests[i].id==id) return i;
        return -1;
    }
    int sampleIndex(int id) const {
        for (int i=0;i<sampleCount;i++) if(samples[i].id==id) return i;
        return -1;
    }
    int reportIndex(int requestId) const {
        for (int i=0;i<reportCount;i++) if(reports[i].requestId==requestId) return i;
        return -1;
    }
    int paymentIndex(int requestId) const {
        for (int i=0;i<paymentCount;i++) if(payments[i].requestId==requestId) return i;
        return -1;
    }
    bool hasResult(int sampleId, int testId) const {
        for (int i=0;i<resultCount;i++) if(results[i].sampleId==sampleId && results[i].testId==testId) return true;
        return false;
    }
    void saveAll() const {
        ofstream f;
        f.open("patients.txt");
        if (!f) throw "Cannot write patients.txt";
        for(int i=0;i<patientCount;i++) f<<patients[i].id<<'\n'<<quoted(patients[i].name)<<'\n'<<patients[i].age<<'\n'<<quoted(patients[i].phone)<<'\n'<<quoted(patients[i].gender)<<'\n'<<quoted(patients[i].address)<<'\n'<<quoted(patients[i].problem)<<'\n';
        f.close();
        f.open("tests.txt");
        if(!f) throw "Cannot write tests.txt";
        for(int i=0;i<testCount;i++) f<<tests[i].id<<'\n'<<quoted(tests[i].name)<<'\n'<<quoted(tests[i].department)<<'\n'<<tests[i].price<<'\n'<<quoted(tests[i].sampleType)<<'\n'<<tests[i].turnaroundHours<<'\n';
        f.close();
        f.open("requests.txt");
        if(!f) throw "Cannot write requests.txt";
        for(int i=0;i<requestCount;i++){
            f<<requests[i].id<<' '<<requests[i].patientId<<' '<<requests[i].testCount<<'\n'<<quoted(requests[i].date)<<'\n'<<quoted(requests[i].provider)<<'\n'<<quoted(requests[i].status)<<'\n';
            for(int j=0;j<requests[i].testCount;j++) f<<requests[i].testIds[j]<<(j+1==requests[i].testCount?'\n':' ');
        }
        f.close();
        f.open("samples.txt");
        if(!f) throw "Cannot write samples.txt";
        for(int i=0;i<sampleCount;i++) f<<samples[i].id<<' '<<samples[i].requestId<<'\n'<<quoted(samples[i].collectionTime)<<'\n'<<quoted(samples[i].condition)<<'\n'<<quoted(samples[i].section)<<'\n'<<quoted(samples[i].status)<<'\n';
        f.close();
        f.open("results.txt");
        if(!f) throw "Cannot write results.txt";
        for(int i=0;i<resultCount;i++) f<<results[i].id<<' '<<results[i].sampleId<<' '<<results[i].requestId<<' '<<results[i].testId<<'\n'<<quoted(results[i].value)<<'\n'<<quoted(results[i].unit)<<'\n'<<quoted(results[i].reference)<<'\n'<<quoted(results[i].enteredBy)<<'\n';
        f.close();
        f.open("reports.txt");
        if(!f) throw "Cannot write reports.txt";
        for(int i=0;i<reportCount;i++) f<<reports[i].id<<' '<<reports[i].requestId<<' '<<reports[i].turnaroundHours<<'\n'<<quoted(reports[i].date)<<'\n'<<quoted(reports[i].status)<<'\n'<<quoted(reports[i].verifiedBy)<<'\n';
        f.close();
        f.open("payments.txt");
        if(!f) throw "Cannot write payments.txt";
        for(int i=0;i<paymentCount;i++) f<<payments[i].id<<' '<<payments[i].requestId<<' '<<setprecision(12)<<payments[i].total<<' '<<payments[i].paid<<' '<<payments[i].balance<<'\n';
        f.close();
    }
    void loadPatients() {
        ifstream f("patients.txt");
        if(!f) return;
        patientCount=0;
        while(patientCount<MAX) {
            Patient x;
            if(!(f>>x.id)) break;
            f>>quoted(x.name)>>x.age>>quoted(x.phone)>>quoted(x.gender)>>quoted(x.address)>>quoted(x.problem);
            if(!f) break;
            patients[patientCount++]=x;
        }
    }
    void loadTests() {
        ifstream f("tests.txt");
        if(!f) return;
        testCount=0;
        while(testCount<MAX) {
            Test x;
            if(!(f>>x.id)) break;
            f>>quoted(x.name)>>quoted(x.department)>>x.price>>quoted(x.sampleType)>>x.turnaroundHours;
            if(!f) break;
            tests[testCount++]=x;
        }
    }
    void loadAll() {
        loadPatients();
        loadTests();
        ifstream f("requests.txt");
        if(f){
            requestCount=0;
            while(requestCount<MAX){
                TestRequest x;
                if(!(f>>x.id>>x.patientId>>x.testCount)) break;
                f>>quoted(x.date)>>quoted(x.provider)>>quoted(x.status);
                if(x.testCount<1||x.testCount>MAX_TESTS_PER_REQUEST) break;
                for(int j=0;j<x.testCount;j++) f>>x.testIds[j];
                if(!f) break;
                requests[requestCount++]=x;
            }
        }
        f.close();
        f.open("samples.txt");
        if(f){
            sampleCount=0;
            while(sampleCount<MAX){
                SampleTracking x;
                if(!(f>>x.id>>x.requestId)) break;
                f>>quoted(x.collectionTime)>>quoted(x.condition)>>quoted(x.section)>>quoted(x.status);
                if(!f) break;
                samples[sampleCount++]=x;
            }
        }
        f.close();
        f.open("results.txt");
        if(f){
            resultCount=0;
            while(resultCount<MAX){
                ResultRecord x;
                if(!(f>>x.id>>x.sampleId>>x.requestId>>x.testId)) break;
                f>>quoted(x.value)>>quoted(x.unit)>>quoted(x.reference)>>quoted(x.enteredBy);
                if(!f) break;
                results[resultCount++]=x;
            }
        }
        f.close();
        f.open("reports.txt");
        if(f){
            reportCount=0;
            while(reportCount<MAX){
                ReportRecord x;
                if(!(f>>x.id>>x.requestId>>x.turnaroundHours)) break;
                f>>quoted(x.date)>>quoted(x.status)>>quoted(x.verifiedBy);
                if(!f) break;
                reports[reportCount++]=x;
            }
        }
        f.close();
        f.open("payments.txt");
        if(f){
            paymentCount=0;
            while(paymentCount<MAX){
                Payment x;
                if(!(f>>x.id>>x.requestId>>x.total>>x.paid>>x.balance)) break;
                payments[paymentCount++]=x;
            }
        }
    }
    void requireSave() {
        saveAll();
    }
    bool requestHasAllResults(int ri, int si) const {
        for(int j=0;j<requests[ri].testCount;j++) if(!hasResult(si,requests[ri].testIds[j])) return false;
        return true;
    }
    double requestTotal(int ri) const {
        double total=0;
        for(int j=0;j<requests[ri].testCount;j++){
            int ti=testIndex(requests[ri].testIds[j]);
            if(ti>=0) total+=tests[ti].price;
        }
        return total;
    }
    public:
    LaboratorySystem() : patientCount(0),testCount(0),requestCount(0),sampleCount(0),resultCount(0),reportCount(0),paymentCount(0) {
        loadAll();
    }
    void registerPatient() {
        if(patientCount==MAX) throw "Patient capacity reached";
        Patient x;
        x.id=readInt("Enter unique patient ID: ",1);
        if(patientIndex(x.id)>=0) throw "Duplicate patient ID";
        x.name=readText("Enter patient name: ");
        x.age=readInt("Enter age (1-120): ",1,120);
        x.phone=readText("Enter contact number: ");
        x.gender=readText("Enter gender: ");
        x.address=readText("Enter address: ");
        x.problem=readText("Enter administrative reason/problem: ");
        patients[patientCount++]=x;
        requireSave();
        cout<<"Patient registered successfully. ID: "<<x.id<<"\n";
    }
    void searchPatient() const {
        int id=readInt("Enter patient ID: ",1);
        int i=patientIndex(id);
        if(i<0) cout<<"Patient not found.\n";
        else patients[i].display();
    }
    void updatePatient() {
        int id=readInt("Enter patient ID to update: ",1), i=patientIndex(id);
        if(i<0) throw "Patient not found";
        cout<<"Enter updated details.\n";
        patients[i].name=readText("Name: ");
        patients[i].age=readInt("Age (1-120): ",1,120);
        patients[i].phone=readText("Contact: ");
        patients[i].gender=readText("Gender: ");
        patients[i].address=readText("Address: ");
        patients[i].problem=readText("Problem: ");
        requireSave();
        cout<<"Patient updated.\n";
    }
    void listPatients() const {
        if(!patientCount){
            cout<<"No patient records.\n";
            return;
        }
        for(int i=0;i<patientCount;i++) patients[i].display();
    }
    void addTest() {
        if(testCount==MAX) throw "Test catalogue capacity reached";
        Test x;
        x.id=readInt("Enter unique test ID/code: ",1);
        if(testIndex(x.id)>=0) throw "Duplicate test ID";
        x.name=readText("Test name: ");
        x.department=readText("Department: ");
        x.price=readInt("Price (Rs.): ",0,10000000);
        x.sampleType=readText("Sample type: ");
        x.turnaroundHours=readInt("Estimated turnaround time in hours: ",1,8760);
        tests[testCount++]=x;
        requireSave();
        cout<<"Test added successfully.\n";
    }
    void listTests() const {
        if(!testCount){
            cout<<"No tests in catalogue.\n";
            return;
        }
        for(int i=0;i<testCount;i++) tests[i].display();
    }
    void createRequest() {
        if(requestCount==MAX) throw "Request capacity reached";
        TestRequest x;
        x.id=readInt("Enter unique request ID: ",1);
        if(requestIndex(x.id)>=0) throw "Duplicate request ID";
        x.patientId=readInt("Patient ID: ",1);
        if(patientIndex(x.patientId)<0) throw "Patient ID not found";
        x.date=readText("Request date (DD-MM-YYYY): ");
        x.provider=readText("Referring provider: ");
        x.testCount=readInt("Number of tests (1-5): ",1,MAX_TESTS_PER_REQUEST);
        for(int j=0;j<x.testCount;j++) {
            x.testIds[j]=readInt("Enter test code: ",1);
            if(testIndex(x.testIds[j])<0) throw "Test code not found";
            for(int k=0;k<j;k++) if(x.testIds[k]==x.testIds[j]) throw "Duplicate test in the same request";
        }
        requests[requestCount++]=x;
        requireSave();
        cout<<"Request created. Request ID: "<<x.id<<"\n";
    }
    void listRequests() const {
        if(!requestCount){
            cout<<"No requests.\n";
            return;
        }
        for(int i=0;i<requestCount;i++) requests[i].display();
    }
    void cancelRequest() {
        int id=readInt("Request ID to cancel: ",1), i=requestIndex(id);
        if(i<0) throw "Request not found";
        if(requests[i].status!="Pending") throw "Only pending requests can be cancelled";
        int pi=paymentIndex(id);
        if(pi>=0 && payments[pi].paid>0) throw "Request has a payment; reverse/refund it before cancellation";
        requests[i].status="Cancelled";
        if(pi>=0) payments[pi].balance=0;
        requireSave();
        cout<<"Request cancelled.\n";
    }
    void collectSample() {
        if(sampleCount==MAX) throw "Sample capacity reached";
        SampleTracking x;
        x.id=readInt("Enter unique sample ID: ",1);
        if(sampleIndex(x.id)>=0) throw "Duplicate sample ID";
        x.requestId=readInt("Request ID: ",1);
        int ri=requestIndex(x.requestId);
        if(ri<0) throw "Request not found";
        if(requests[ri].status=="Cancelled") throw "Cannot collect sample for a cancelled request";
        for(int i=0;i<sampleCount;i++) if(samples[i].requestId==x.requestId) throw "A sample is already allocated to this request";
        x.collectionTime=readText("Collection date/time: ");
        x.condition=readText("Sample condition (Good/Damaged/Insufficient): ");
        if(x.condition!="Good" && x.condition!="Damaged" && x.condition!="Insufficient") throw "Invalid sample condition";
        x.status="Collected";
        samples[sampleCount++]=x;
        requests[ri].status="Sample Collected";
        requireSave();
        cout<<"Sample collected. Sample ID: "<<x.id<<"\n";
    }
    void updateSampleStatus() {
        int id=readInt("Sample ID: ",1), si=sampleIndex(id);
        if(si<0) throw "Sample not found";
        cout<<"1. Accept  2. Reject  3. Mark Processing\n";
        int c=readInt("Choice: ",1,3);
        if(c==1){
            if(samples[si].status!="Collected") throw "Only collected samples can be accepted";
            if(samples[si].condition!="Good") throw "Damaged/insufficient sample cannot be accepted";
            samples[si].status="Accepted";
        }
        if(c==2){
            if(samples[si].status!="Collected" && samples[si].status!="Accepted") throw "Sample cannot be rejected in its current state";
            samples[si].status="Rejected";
        }
        if(c==3){
            if(samples[si].status!="Accepted") throw "Only accepted samples can be processed";
            samples[si].section=readText("Assign laboratory section: ");
            samples[si].status="Processing";
            int ri=requestIndex(samples[si].requestId);
            if(ri>=0) requests[ri].status="Processing";
        }
        requireSave();
        cout<<"Sample status updated to "<<samples[si].status<<".\n";
    }
    void listSamples() const {
        if(!sampleCount){
            cout<<"No samples.\n";
            return;
        }
        for(int i=0;i<sampleCount;i++) samples[i].display();
    }
    void enterResult() {
        if(resultCount==MAX) throw "Result capacity reached";
        int sid=readInt("Sample ID: ",1), si=sampleIndex(sid);
        if(si<0) throw "Sample not found";
        if(samples[si].status!="Processing") throw "Results can be entered only for processing samples";
        int ri=requestIndex(samples[si].requestId);
        if(ri<0) throw "Related request not found";
        int tid=readInt("Test code for result: ",1);
        bool belongs=false;
        for(int j=0;j<requests[ri].testCount;j++) if(requests[ri].testIds[j]==tid) belongs=true;
        if(!belongs || testIndex(tid)<0) throw "Test is not part of this request";
        if(hasResult(sid,tid)) throw "Result already exists; use correction option";
        ResultRecord x;
        x.id=resultCount+1;
        x.sampleId=sid;
        x.requestId=ri<0?0:requests[ri].id;
        x.testId=tid;
        x.value=readText("Result value/text: ");
        x.unit=readText("Unit: ");
        x.reference=readText("Reference information: ");
        x.enteredBy=readText("Authorized staff name: ");
        results[resultCount++]=x;
        if(requestHasAllResults(ri,samples[si].id)) requests[ri].status="Results Completed";
        requireSave();
        cout<<"Result saved.\n";
    }
    void correctResult() {
        int id=readInt("Result ID to correct: ",1);
        if(id>resultCount) throw "Result not found";
        ofstream history("result_correction_history.txt",ios::app);
        if(!history) throw "Cannot open correction history file";
        history<<"Result ID "<<id<<" old value: "<<quoted(results[id-1].value)<<" old unit: "<<quoted(results[id-1].unit)<<"\n";
        history.close();
        results[id-1].value=readText("Corrected result value/text: ");
        results[id-1].unit=readText("Corrected unit: ");
        results[id-1].reference=readText("Updated reference information: ");
        results[id-1].enteredBy=readText("Authorized staff name: ");
        requireSave();
        cout<<"Correction saved; previous value recorded in result_correction_history.txt\n";
    }
    void listResults() const {
        if(!resultCount){
            cout<<"No results.\n";
            return;
        }
        for(int i=0;i<resultCount;i++) results[i].display();
    }
    void generateReport() {
        if(reportCount==MAX) throw "Report capacity reached";
        int id=readInt("Request ID: ",1), ri=requestIndex(id);
        if(ri<0) throw "Request not found";
        int si=-1;
        for(int i=0;i<sampleCount;i++) if(samples[i].requestId==id){
            si=i;
            break;
        }
        if(si<0 || samples[si].status!="Processing") throw "A processed sample is required before report generation";
        if(!requestHasAllResults(ri,samples[si].id)) throw "All requested test results must be entered first";
        if(reportIndex(id)>=0) throw "Report already exists for this request";
        ReportRecord x;
        x.id=reportCount+1;
        x.requestId=id;
        x.date=readText("Report date: ");
        x.turnaroundHours=readInt("Turnaround time in hours: ",0,8760);
        x.status="Draft";
        reports[reportCount++]=x;
        requests[ri].status="Report Draft";
        requireSave();
        cout<<"\nREPORT - DRAFT\nPatient: ";
        int pi=patientIndex(requests[ri].patientId);
        if(pi>=0) cout<<patients[pi].name<<" (ID "<<patients[pi].id<<")\n";
        for(int j=0;j<requests[ri].testCount;j++) for(int k=0;k<resultCount;k++) if(results[k].requestId==id && results[k].testId==requests[ri].testIds[j]) results[k].display();
        cout<<"Report ID: "<<x.id<<"\nReport date: "<<x.date<<"\nStatus: Draft\n";
    }
    void updateReportStatus() {
        int id=readInt("Request ID: ",1), i=reportIndex(id);
        if(i<0) throw "Report not found";
        cout<<"1. Verify  2. Release  3. Mark Collected\n";
        int c=readInt("Choice: ",1,3);
        if(c==1){
            if(reports[i].status!="Draft") throw "Only draft reports can be verified";
            reports[i].verifiedBy=readText("Verified by: ");
            reports[i].status="Verified";
        }
        if(c==2){
            if(reports[i].status!="Verified") throw "Report must be verified before release";
            reports[i].status="Released";
        }
        if(c==3){
            if(reports[i].status!="Released") throw "Only released reports can be collected";
            reports[i].status="Collected";
        }
        int ri=requestIndex(id);
        if(ri>=0) requests[ri].status=reports[i].status;
        requireSave();
        cout<<"Report status: "<<reports[i].status<<"\n";
    }
    void listReports() const {
        if(!reportCount){
            cout<<"No reports.\n";
            return;
        }
        for(int i=0;i<reportCount;i++) cout<<"Report ID: "<<reports[i].id<<" Request ID: "<<reports[i].requestId<<" Date: "<<reports[i].date<<" Status: "<<reports[i].status<<" Verified by: "<<reports[i].verifiedBy<<"\n";
    }
    void createPayment() {
        int id=readInt("Request ID: ",1), ri=requestIndex(id);
        if(ri<0) throw "Request not found";
        int pi=paymentIndex(id);
        if(pi>=0) throw "Billing record already exists; use payment collection";
        Payment x;
        x.id=paymentCount+1;
        x.requestId=id;
        x.total=requestTotal(ri);
        x.paid=readMoney("Amount paid now (Rs.): ");
        if(x.paid>x.total) throw "Payment cannot exceed total charges";
        x.balance=x.total-x.paid;
        payments[paymentCount++]=x;
        requireSave();
        x.display();
    }
    void collectPayment() {
        int id=readInt("Request ID: ",1), i=paymentIndex(id);
        if(i<0) throw "Billing record not found";
        double amount=readMoney("Additional payment (Rs.): ");
        if(amount<=0) throw "Payment must be greater than zero";
        if(amount>payments[i].balance) throw "Payment exceeds outstanding balance";
        payments[i].paid+=amount;
        payments[i].balance=payments[i].total-payments[i].paid;
        requireSave();
        cout<<"Payment recorded.\n";
        payments[i].display();
    }
    void listPayments() const {
        if(!paymentCount){
            cout<<"No payment records.\n";
            return;
        }
        for(int i=0;i<paymentCount;i++) payments[i].display();
    }
    void laboratoryReports() const {
        cout<<"\n===== LABORATORY SUMMARY =====\n";
        cout<<"Patients: "<<patientCount<<"\nTests: "<<testCount<<"\nRequests: "<<requestCount<<"\nSamples: "<<sampleCount<<"\nResults: "<<resultCount<<"\nReports: "<<reportCount<<"\n";
        int pending=0,rejected=0,processing=0,released=0,totalTat=0,tatCount=0;
        double revenue=0,balance=0;
        for(int i=0;i<requestCount;i++) if(requests[i].status=="Pending" || requests[i].status=="Sample Collected") pending++;
        for(int i=0;i<sampleCount;i++){
            if(samples[i].status=="Rejected") rejected++;
            if(samples[i].status=="Processing") processing++;
        }
        for(int i=0;i<reportCount;i++){
            if(reports[i].status=="Released" || reports[i].status=="Collected") released++;
            totalTat+=reports[i].turnaroundHours;
            tatCount++;
        }
        for(int i=0;i<paymentCount;i++){
            revenue+=payments[i].paid;
            balance+=payments[i].balance;
        }
        cout<<"Pending requests/tests: "<<pending<<"\nRejected samples: "<<rejected<<"\nSamples processing: "<<processing<<"\nReleased/collected reports: "<<released<<"\nRevenue collected: Rs."<<fixed<<setprecision(2)<<revenue<<"\nOutstanding balance: Rs."<<balance<<"\nAverage turnaround time (hours): "<<(tatCount?static_cast<double>(totalTat)/tatCount:0)<<"\n";
        cout<<"Daily report workload (by report date):\n";
        for(int i=0;i<reportCount;i++){
            bool earlier=false;
            for(int j=0;j<i;j++) if(reports[j].date==reports[i].date) earlier=true;
            if(!earlier){
                int n=0;
                for(int j=0;j<reportCount;j++) if(reports[j].date==reports[i].date) n++;
                cout<<reports[i].date<<": "<<n<<" reports\n";
            }
        }
    }
    void pendingReport() const {
        bool found=false;
        cout<<"\nPENDING REQUESTS\n";
        for(int i=0;i<requestCount;i++) if(requests[i].status=="Pending" || requests[i].status=="Sample Collected" || requests[i].status=="Processing"){
            requests[i].display();
            found=true;
        }
        if(!found) cout<<"No pending records.\n";
    }
    void rejectedReport() const {
        bool found=false;
        cout<<"\nREJECTED SAMPLES\n";
        for(int i=0;i<sampleCount;i++) if(samples[i].status=="Rejected"){
            samples[i].display();
            found=true;
        }
        if(!found) cout<<"No rejected samples.\n";
    }
    void releasedReport() const {
        bool found=false;
        cout<<"\nRELEASED REPORTS\n";
        for(int i=0;i<reportCount;i++) if(reports[i].status=="Released" || reports[i].status=="Collected"){
            cout<<"Report ID: "<<reports[i].id<<" Request ID: "<<reports[i].requestId<<" Status: "<<reports[i].status<<"\n";
            found=true;
        }
        if(!found) cout<<"No released reports.\n";
    }
    void backupBinary() const {
        const char *sourceNames[7]={"patients.txt","tests.txt","requests.txt","samples.txt","results.txt","reports.txt","payments.txt"};
        const char *backupNames[7]={"patients.dat","tests.dat","requests.dat","samples.dat","results.dat","reports.dat","payments.dat"};
        for(int i=0;i<7;i++){
            ifstream source(sourceNames[i],ios::binary);
            ofstream backup(backupNames[i],ios::binary);
            if(!source || !backup) throw "Unable to create binary backup files";
            char ch;
            while(source.get(ch)) backup.put(ch);
            source.close();
            backup.close();
        }
    }
    void menu() {
        int choice,sub;
        do {
            cout<<"\n========== MEDICAL LABORATORY MANAGEMENT SYSTEM ==========\n";
            cout<<"1. Patient and Test Catalogue Management\n";
            cout<<"2. Test Request and Sample Tracking\n";
            cout<<"3. Processing and Result Entry\n";
            cout<<"4. Report Generation and Delivery\n";
            cout<<"5. Billing and Laboratory Reports\n";
            cout<<"6. Save Records and Exit\n";
            choice=readInt("Enter your choice: ",1,6);
            try {
                if(choice==1){
                    cout<<"\n1. Register Patient\n2. Search Patient\n3. Update Patient\n4. View Patients\n5. Add Laboratory Test\n6. View Test Catalogue\n0. Back\n";
                    sub=readInt("Choose operation: ",0,6);
                    if(sub==1) registerPatient();
                    else if(sub==2) searchPatient();
                    else if(sub==3) updatePatient();
                    else if(sub==4) listPatients();
                    else if(sub==5) addTest();
                    else if(sub==6) listTests();
                }
                else if(choice==2){
                    cout<<"\n1. Create Test Request\n2. View Test Requests\n3. Cancel Pending Request\n4. Collect Sample\n5. Update Sample Status\n6. View Samples\n0. Back\n";
                    sub=readInt("Choose operation: ",0,6);
                    if(sub==1) createRequest();
                    else if(sub==2) listRequests();
                    else if(sub==3) cancelRequest();
                    else if(sub==4) collectSample();
                    else if(sub==5) updateSampleStatus();
                    else if(sub==6) listSamples();
                }
                else if(choice==3){
                    cout<<"\n1. Process Accepted Sample\n2. Enter Test Result\n3. Correct Test Result\n4. View Results\n0. Back\n";
                    sub=readInt("Choose operation: ",0,4);
                    if(sub==1){
                        bool found=false;
                        for(int i=0;i<sampleCount;i++) if(samples[i].status=="Accepted"){
                            samples[i].section=readText("Assign laboratory section: ");
                            samples[i].status="Processing";
                            int ri=requestIndex(samples[i].requestId);
                            if(ri>=0) requests[ri].status="Processing";
                            requireSave();
                            cout<<"Sample "<<samples[i].id<<" is now processing.\n";
                            found=true;
                            break;
                        }
                        if(!found) cout<<"No accepted samples are waiting.\n";
                    }
                    else if(sub==2) enterResult();
                    else if(sub==3) correctResult();
                    else if(sub==4) listResults();
                }
                else if(choice==4){
                    cout<<"\n1. Generate Report\n2. Verify, Release or Collect Report\n3. View Reports\n0. Back\n";
                    sub=readInt("Choose operation: ",0,3);
                    if(sub==1) generateReport();
                    else if(sub==2) updateReportStatus();
                    else if(sub==3) listReports();
                }
                else if(choice==5){
                    cout<<"\n1. Create Bill and Receipt\n2. Record Additional Payment\n3. View Payments\n4. Laboratory Summary\n5. Pending Requests Report\n6. Rejected Samples Report\n7. Released Reports Summary\n0. Back\n";
                    sub=readInt("Choose operation: ",0,7);
                    if(sub==1) createPayment();
                    else if(sub==2) collectPayment();
                    else if(sub==3) listPayments();
                    else if(sub==4) laboratoryReports();
                    else if(sub==5) pendingReport();
                    else if(sub==6) rejectedReport();
                    else if(sub==7) releasedReport();
                }
                else if(choice==6){
                    saveAll();
                    backupBinary();
                    cout<<"All records saved in text and binary files. Thank you.\n";
                }
            }
            catch(const char *message){
                cout<<"Operation failed: "<<message<<"\n";
            }
            catch(const exception &e){
                cout<<"Error: "<<e.what()<<"\n";
            }
        } while(choice!=6);
    }
};
int main() {
    try {
        LaboratorySystem system;
        system.menu();
    }
    catch(const char *message) {
        cout<<"System error: "<<message<<"\n";
    }
    catch(const exception &e) {
        cout<<"Unexpected error: "<<e.what()<<"\n";
    }
    return 0;
}
