#include <iostream>
#include <string>
#include <fstream>
using namespace std;

const int MAX = 100;

class patient
{
    public:
    int patient_id;
    string name;
    int age;
    string contact_no;
    string gender;
    string address;
    string problem;

    void display()
    {
        cout<<"\nEnter the patient name :";
        cin.ignore();
        getline(cin,name);

        cout<<"\nEnter the patient age :";
        cin>>age;

        cout<<"\nEnter the patient contact number :";
        cin>>contact_no;

        cout<<"\nEnter the patient gender :";
        cin>>gender;

        cout<<"\nEnter the patient address :";
        cin.ignore();
        getline(cin,address);

        cout<<"\nEnter the patient problem :";
        getline(cin,problem);
    }

    void patient_details()
    {
        ofstream file("patient_details",ios::app);

        if(file.is_open())
        {
            file<<"\nPatient ID :"<<patient_id;
            file<<"\nPatient Name :"<<name;
            file<<"\nPatient Age :"<<age;
            file<<"\nPatient Contact Number :"<<contact_no;
            file<<"\nPatient Gender :"<<gender;
            file<<"\nPatient Address :"<<address;
            file<<"\nPatient Problem :"<<problem;
            file<<"\n-----------------------------\n";

            file.close();
            cout<<"\nPatient details saved successfully";
        }
        else
        {
            cout<<"\nFile not opened";
        }
    }

    void view_patient()
    {
        ifstream file("patient_details",ios::in);

        if(file.is_open())
        {
            string line;

            while(getline(file,line))
            {
                cout<<line<<endl;
            }

            file.close();
        }
        else
        {
            cout<<"\nFile not opened";
        }
    }
};

class Test
{
    public:
    string test_name;
    int test_code;
    int price;
    string department;
    string sample_type;

    void display()
    {
        cout<<"\nEnter the test name :";
        cin.ignore();
        getline(cin,test_name);

        cout<<"\nEnter the test code :";
        cin>>test_code;

        cout<<"\nEnter the test price :";
        cin>>price;

        cout<<"\nEnter the test department :";
        cin.ignore();
        getline(cin,department);

        cout<<"\nEnter the test sample type :";
        getline(cin,sample_type);
    }

    void test_details()
    {
        ofstream file("test_details",ios::app);

        if(file.is_open())
        {
            file<<"\nTest Name :"<<test_name;
            file<<"\nTest Code :"<<test_code;
            file<<"\nTest Price :"<<price;
            file<<"\nTest Department :"<<department;
            file<<"\nTest Sample Type :"<<sample_type;
            file<<"\n-----------------------------\n";

            file.close();
            cout<<"\nTest details saved successfully";
        }
        else
        {
            cout<<"\nFile not opened";
        }
    }

    void view_test()
    {
        ifstream file("test_details",ios::in);

        if(file.is_open())
        {
            string line;

            while(getline(file,line))
            {
                cout<<line<<endl;
            }

            file.close();
        }
        else
        {
            cout<<"\nFile not opened";
        }
    }
};

class TestRequest
{
    public:
    int request_id;
    int patient_id;
    int test_code;
    string request_date;
    string status;

    void inputRequest()
    {
        cout<<"\nEnter the request date :";
        cin>>request_date;

        status="Pending";
    }

    void displayRequest()
    {
        cout<<"\nRequest ID :"<<request_id;
        cout<<"\nPatient ID :"<<patient_id;
        cout<<"\nTest Code :"<<test_code;
        cout<<"\nRequest Date :"<<request_date;
        cout<<"\nRequest Status :"<<status;
    }

    void saveRequest()
    {
        ofstream file("request_details",ios::app);

        if(file.is_open())
        {
            file<<"\nRequest ID :"<<request_id;
            file<<"\nPatient ID :"<<patient_id;
            file<<"\nTest Code :"<<test_code;
            file<<"\nRequest Date :"<<request_date;
            file<<"\nRequest Status :"<<status;
            file<<"\n-----------------------------\n";

            file.close();
            cout<<"\nTest request saved successfully";
        }
        else
        {
            cout<<"\nFile not opened";
        }
    }

    void viewRequest()
    {
        ifstream file("request_details",ios::in);

        if(file.is_open())
        {
            string line;

            while(getline(file,line))
            {
                cout<<line<<endl;
            }

            file.close();
        }
        else
        {
            cout<<"\nFile not opened";
        }
    }
};

class SampleTracking
{
    public:
    int sample_id;
    int patient_id;
    int request_id;
    string sample_type;
    string collection_date;
    string status;
    string location;

    void inputSample()
    {
        cout<<"\nEnter the sample type :";
        cin>>sample_type;

        cout<<"\nEnter the collection date :";
        cin>>collection_date;

        cout<<"\nEnter the sample location :";
        cin.ignore();
        getline(cin,location);

        status="Collected";
    }

    void displaySample()
    {
        cout<<"\nSample ID :"<<sample_id;
        cout<<"\nPatient ID :"<<patient_id;
        cout<<"\nRequest ID :"<<request_id;
        cout<<"\nSample Type :"<<sample_type;
        cout<<"\nCollection Date :"<<collection_date;
        cout<<"\nSample Status :"<<status;
        cout<<"\nSample Location :"<<location;
    }

    void saveSample()
    {
        ofstream file("sample_details",ios::app);

        if(file.is_open())
        {
            file<<"\nSample ID :"<<sample_id;
            file<<"\nPatient ID :"<<patient_id;
            file<<"\nRequest ID :"<<request_id;
            file<<"\nSample Type :"<<sample_type;
            file<<"\nCollection Date :"<<collection_date;
            file<<"\nSample Status :"<<status;
            file<<"\nSample Location :"<<location;
            file<<"\n-----------------------------\n";

            file.close();
            cout<<"\nSample details saved successfully";
        }
        else
        {
            cout<<"\nFile not opened";
        }
    }

    void viewSample()
    {
        ifstream file("sample_details",ios::in);

        if(file.is_open())
        {
            string line;

            while(getline(file,line))
            {
                cout<<line<<endl;
            }

            file.close();
        }
        else
        {
            cout<<"\nFile not opened";
        }
    }
};

int main()
{
    patient p[MAX];
    Test t[MAX];
    TestRequest r[MAX];
    SampleTracking s[MAX];

    int patient_count=0;
    int test_count=0;
    int request_count=0;
    int sample_count=0;

    int choice;

    do
    {
        cout<<"\n\n========== MEDICAL LABORATORY MANAGEMENT SYSTEM ==========";
        cout<<"\n1. Register Patient";
        cout<<"\n2. Add Laboratory Test";
        cout<<"\n3. Create Test Request";
        cout<<"\n4. Track Sample";
        cout<<"\n5. View Patient Details";
        cout<<"\n6. View Test Details";
        cout<<"\n7. View Test Requests";
        cout<<"\n8. View Sample Details";
        cout<<"\n0. Exit";

        cout<<"\n\nEnter your choice :";
        cin>>choice;

        switch(choice)
        {
            case 1:
            {
                if(patient_count>=MAX)
                {
                    cout<<"\nPatient capacity reached";
                    break;
                }

                p[patient_count].patient_id=patient_count+1;

                cout<<"\nPatient ID :"<<p[patient_count].patient_id;

                p[patient_count].display();

                if(p[patient_count].age<=0)
                {
                    cout<<"\nInvalid patient age";
                    break;
                }

                p[patient_count].patient_details();
                patient_count++;

                break;
            }

            case 2:
            {
                if(test_count>=MAX)
                {
                    cout<<"\nTest capacity reached";
                    break;
                }

                t[test_count].display();

                bool duplicate=false;

                for(int i=0;i<test_count;i++)
                {
                    if(t[i].test_code==t[test_count].test_code)
                    {
                        duplicate=true;
                        break;
                    }
                }

                if(duplicate)
                {
                    cout<<"\nTest code already exists";
                    break;
                }

                if(t[test_count].test_code<=0 || t[test_count].price<0)
                {
                    cout<<"\nInvalid test code or price";
                    break;
                }

                t[test_count].test_details();
                test_count++;

                break;
            }

            case 3:
            {
                if(request_count>=MAX)
                {
                    cout<<"\nRequest capacity reached";
                    break;
                }

                cout<<"\nEnter the patient ID :";
                cin>>r[request_count].patient_id;

                bool patient_found=false;

                for(int i=0;i<patient_count;i++)
                {
                    if(p[i].patient_id==r[request_count].patient_id)
                    {
                        patient_found=true;
                        break;
                    }
                }

                if(!patient_found)
                {
                    cout<<"\nPatient ID not found";
                    break;
                }

                cout<<"\nEnter the test code :";
                cin>>r[request_count].test_code;

                bool test_found=false;

                for(int i=0;i<test_count;i++)
                {
                    if(t[i].test_code==r[request_count].test_code)
                    {
                        test_found=true;
                        break;
                    }
                }

                if(!test_found)
                {
                    cout<<"\nTest code not found";
                    break;
                }

                r[request_count].request_id=request_count+1;

                cout<<"\nRequest ID :"<<r[request_count].request_id;

                r[request_count].inputRequest();
                r[request_count].displayRequest();
                r[request_count].saveRequest();

                request_count++;

                break;
            }

            case 4:
            {
                if(sample_count>=MAX)
                {
                    cout<<"\nSample capacity reached";
                    break;
                }

                cout<<"\nEnter the request ID :";
                cin>>s[sample_count].request_id;

                bool request_found=false;

                for(int i=0;i<request_count;i++)
                {
                    if(r[i].request_id==s[sample_count].request_id)
                    {
                        request_found=true;

                        s[sample_count].patient_id=r[i].patient_id;
                        break;
                    }
                }

                if(!request_found)
                {
                    cout<<"\nRequest ID not found";
                    break;
                }

                s[sample_count].sample_id=sample_count+1;

                cout<<"\nSample ID :"<<s[sample_count].sample_id;

                s[sample_count].inputSample();

                s[sample_count].displaySample();
                s[sample_count].saveSample();

                sample_count++;

                break;
            }

            case 5:
            {
                p[0].view_patient();
                break;
            }

            case 6:
            {
                t[0].view_test();
                break;
            }

            case 7:
            {
                r[0].viewRequest();
                break;
            }

            case 8:
            {
                s[0].viewSample();
                break;
            }

            case 0:
            {
                cout<<"\nThank you for using the system";
                break;
            }

            default:
            {
                cout<<"\nInvalid menu choice. Please try again";
            }
        }

    }while(choice!=0);

    return 0;
}
// Git push test
