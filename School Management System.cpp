#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <algorithm>
#include <limits>
#include <stdexcept>
#include <cctype>
#include <queue>
#include <stack>

#include <windows.h>// color and sound
#include <unistd.h> // usleep
#include <thread>  // loading
#include <conio.h> //*****
#include <ctime> //display time
#include "interface2.h" // interface header file

using namespace std;

string name, class_, subject;
int id, phonenumbers;
bool deletefound, searchfound, editfound, inputfound, viewfound;
float marks[10] = {};
fstream myfile;

bool containinteger(const string& name) {
    for (char character : name) {
        if (isdigit(character)) {
            return true;
        }
    }
    return false;
}

class Person
{
protected:
    vector<int> ids;
    vector<string> names;
    vector<string> classes;
    vector<string> subjects;
    vector<int> phoneNumbers;

    queue<int> q_ids;
    queue<string> q_names;
    queue<string> q_classes;
    queue<string> q_subjects;
    queue<int> q_phoneNumbers;

    stack<int> s_ids;
    stack<string> s_names;
    stack<string> s_classes;
    stack<string> s_subjects;
    stack<int> s_phoneNumbers;

};
class Student:public Person
{
private:

public:
    Student()
    {

    }




void addstudentrecord(){

    do {
        cout << "Enter ID (100-999): ";
        cin >> id;

       if (cin.fail() || id < 100 || id > 999) {
            cin.clear(); // clear the input buffer to restore cin to a usable state
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // ignore the invalid input
            cout << "Error please enter a valid ID within the range (100-999)." << endl;
            id = 0; // Reset id to 0 to ensure the loop continues until a valid ID is entered
        }
    } while (id < 100 || id > 999 );
    ids.push_back(id);
    cout << endl;

    do {
        cout << "Enter name: ";
        cin.ignore();
        getline(cin, name);

            if (name.empty()) {
                cout << "Name cannot be empty. Please enter name again." << endl;
            } else if (!(name.length() <= 25)) {
                cout << "Name is too long. Please enter name again. " << endl;
            } else if (containinteger(name)) {
                cout << "Name cannot contain integers. Please enter name again. " << endl;
            }

    } while (name.length() > 25 || name.empty() || containinteger(name));
    names.push_back(name);
    cout << endl;


    do{
        cout << "Enter class (Science or Art): ";
        cin >> class_;

        if (class_ == "Science" || class_ == "science") {
            classes.push_back(class_);
        } else if (class_ == "Art" || class_ == "art") {
            classes.push_back(class_);
        } else {
            cout << "No such class. Please enter the class again. " << endl;
        }

    }while (!(class_ == "Science" || class_ == "science" || class_ == "Art" || class_ == "art"));
    cout << endl;

    do {
        cin.ignore();
        cin.clear();
        cout << "Enter phone number: +60";
        cin >> phonenumbers;

        if (phonenumbers >= 100000000 && phonenumbers <= 1999999999) {
            phoneNumbers.push_back(phonenumbers);
        } else {
            cout << "Please enter a valid phone number with 9 or 10 digits." << endl;
        }

    } while (!(phonenumbers >= 100000000 && phonenumbers <= 1999999999));



    try {
        myfile.open("Student.txt", ios::app);

        if (!myfile.is_open()) {
            throw runtime_error("Error opening file");
        }

        myfile << "ID: " << id << endl;
        myfile << "Name: " << name << endl;
        myfile << "Class: " << class_ << endl;
        myfile << "Phone number: " << phonenumbers << endl;
        myfile << endl;

        myfile.close();
    } catch (const exception& e) {
        cout << "Exception: " << e.what() << endl;
    }
}

void displaystudentrecord()
{

try {
        myfile.open("Student.txt", ios::in);

        if (!myfile.is_open()) {
            throw runtime_error("Error opening file");
        }

        string line;
        while (getline(myfile, line)) {
            if (line.find("ID: ") == 0) {
                q_ids.push(stoi(line.substr(4))); // Skip "ID: "
            } else if (line.find("Name: ") == 0) {
                q_names.push(line.substr(6)); // Skip "Name: "
            } else if (line.find("Class: ") == 0) {
                q_classes.push(line.substr(7)); // Skip "Class: "
            } else if (line.find("Phone number: ") == 0) {
                q_phoneNumbers.push(stoll(line.substr(14))); // Skip "Phone number: "
            }
        }

        myfile.close();

        while (!q_ids.empty()) {
            cout << "ID: " << q_ids.front() << endl;
            q_ids.pop();
            cout << "Name: " << q_names.front() << endl;
            q_names.pop();
            cout << "Class: " << q_classes.front() << endl;
            q_classes.pop();
            cout << "Phone number: +60" << q_phoneNumbers.front() << endl;
            q_phoneNumbers.pop();
            cout << endl;
        }
    } catch (const exception &e) {
        cout << "Exception: " << e.what() << endl;
    }
}

void sortstudentrecord() {

    try {
        myfile.open("Student.txt", ios::in);
        if (!myfile.is_open()) {
            throw runtime_error("Error opening file: Student.txt");
        }
        string line;
        while (getline(myfile, line)) {
            if (line.find("ID: ") == 0) {
                q_ids.push(stoi(line.substr(4))); // Skip "ID: "
            } else if (line.find("Name: ") == 0) {
                q_names.push(line.substr(6)); // Skip "Name: "
            } else if (line.find("Class: ") == 0) {
                q_classes.push(line.substr(7)); // Skip "Class: "
            } else if (line.find("Phone number: ") == 0) {
                q_phoneNumbers.push(stoll(line.substr(14))); // Skip "Phone number: "
            }
        }
        myfile.close();

        // Perform Insertion Sort based on IDs
        queue<int> sorted_ids;
        queue<string> sorted_names;
        queue<string> sorted_classes;
        queue<int> sorted_phoneNumbers;

        while (!q_ids.empty()) {
            int current_id = q_ids.front();
            string current_name = q_names.front();
            string current_class = q_classes.front();
            int current_phone = q_phoneNumbers.front();

            q_ids.pop();
            q_names.pop();
            q_classes.pop();
            q_phoneNumbers.pop();

            // Insertion Sort in the temporary queues
            while (!sorted_ids.empty() && current_id < sorted_ids.front()) {
                q_ids.push(sorted_ids.front());
                q_names.push(sorted_names.front());
                q_classes.push(sorted_classes.front());
                q_phoneNumbers.push(sorted_phoneNumbers.front());

                sorted_ids.pop();
                sorted_names.pop();
                sorted_classes.pop();
                sorted_phoneNumbers.pop();
            }

            sorted_ids.push(current_id);
            sorted_names.push(current_name);
            sorted_classes.push(current_class);
            sorted_phoneNumbers.push(current_phone);
        }

        // Transfer sorted data back to original queues
        while (!sorted_ids.empty()) {
            q_ids.push(sorted_ids.front());
            q_names.push(sorted_names.front());
            q_classes.push(sorted_classes.front());
            q_phoneNumbers.push(sorted_phoneNumbers.front());

            sorted_ids.pop();
            sorted_names.pop();
            sorted_classes.pop();
            sorted_phoneNumbers.pop();
        }

        // Print the sorted data using queues
        while (!q_ids.empty()) {
            cout << "ID: " << q_ids.front() << endl;
            cout << "Name: " << q_names.front() << endl;
            cout << "Class: " << q_classes.front() << endl;
            cout << "Phone number: +60" << q_phoneNumbers.front() << endl;
            cout << endl;

            q_ids.pop();
            q_names.pop();
            q_classes.pop();
            q_phoneNumbers.pop();
        }

    } catch (const exception &e) {
        cout << "Exception: " << e.what() << endl;
    }
}
void lateststudentrecord(int LatestRecordToDisplay) {

    try {
        myfile.open("Student.txt", ios::in);
        if (!myfile.is_open()) {
            throw runtime_error("Error opening file: Student.txt");
        }

        string line;
        int totalRecord = 0;

        // Read the entire file
        while (getline(myfile, line)) {
            if (line.find("ID: ") == 0) {
                s_ids.push(stoi(line.substr(4))); // Skip "ID: "
            } else if (line.find("Name: ") == 0) {
                s_names.push(line.substr(6)); // Skip "Name: "
            } else if (line.find("Class: ") == 0) {
                s_classes.push(line.substr(7)); // Skip "Class: "
            } else if (line.find("Phone number: ") == 0) {
                s_phoneNumbers.push(stoll(line.substr(14))); // Skip "Phone number: "
            }
            totalRecord++;
        }

        myfile.close();

        // Print the specified number of records from the end
        // min = find minimum value between NUMBER OF records user wants to display
        //       and total number of records read from the file.
        // min is to ensure "latest records to display" doesn't exceed total number
        // of records available.
        // Example: if user wants to display 10 records, but there are only 5,
        // "latest record to display will be set to 5. "
        int linesToDisplay = min(LatestRecordToDisplay, totalRecord);

        // Print desired number of records or print until one of the stacks becomes empty
        while (linesToDisplay > 0 && !s_ids.empty() && !s_names.empty() && !s_classes.empty() && !s_phoneNumbers.empty()) {
            cout << "ID: " << s_ids.top() << endl;
            s_ids.pop();
            cout << "Name: " << s_names.top() << endl;
            s_names.pop();
            cout << "Class: " << s_classes.top() << endl;
            s_classes.pop();
            cout << "Phone number: +60" << s_phoneNumbers.top() << endl;
            s_phoneNumbers.pop();
            cout << endl;

            linesToDisplay--;
        }
    } catch (const exception& e) {
        cout << "Exception: " << e.what() << endl;
    }
}

void deletestudentrecord(int delete_id)
{
    // clear the vectors before reading, prevent duplication issue.
    ids.clear();
    names.clear();
    classes.clear();
    phoneNumbers.clear();

    try {
        myfile.open("Student.txt", ios::in);

        if (!myfile.is_open()) {
            throw runtime_error("Error opening file: Student.txt");
        }

        string line;
        while (getline(myfile, line)) {
            if (line.find("ID: ") == 0) {
                ids.push_back(stoi(line.substr(4))); // Skip "ID: "
            } else if (line.find("Name: ") == 0) {
                names.push_back(line.substr(6)); // Skip "Name: "
            } else if (line.find("Class: ") == 0) {
                classes.push_back(line.substr(7)); // Skip "Class: "
            } else if (line.find("Phone number: ") == 0) {
                phoneNumbers.push_back(stoll(line.substr(14))); // Skip "Phone number: "
            }
        }

        myfile.close();

        // Open temp.txt for output
        myfile.open("temp.txt", ios::out);

        if (!myfile.is_open()) {
            throw runtime_error("Error opening file: temp.txt");
        }

        bool deletefound = false;

        for (int i = 0; i < ids.size(); ++i) {
            if (ids[i] == delete_id) {
                deletefound = true;
            } else {
                myfile << "ID: " << ids[i] << endl;
                myfile << "Name: " << names[i] << endl;
                myfile << "Class: " << classes[i] << endl;
                myfile << "Phone number: " << phoneNumbers[i] << endl;
            }
        }

        myfile.close();

        if (deletefound) {
            remove("Student.txt");
            rename("temp.txt", "Student.txt");
            cout << endl << "Records for " << delete_id << " have been deleted successfully." << endl;
        } else {
            cout << endl << "No records found for " << delete_id << "!!!" << endl;
        }

    } catch (const exception &e) {
        cout << "Exception: " << e.what() << endl;
    }
}

void searchstudentrecord(int search_id) { //binary search
    ids.clear();
    names.clear();
    classes.clear();
    phoneNumbers.clear();

    try {
        myfile.open("Student.txt", ios::in);

        if (!myfile.is_open()) {
            throw runtime_error("Error opening file: Student.txt");
        }

        string line;
        while (getline(myfile, line)) {
            if (line.find("ID: ") == 0) {
                ids.push_back(stoi(line.substr(4))); // Skip "ID: "
            } else if (line.find("Name: ") == 0) {
                names.push_back(line.substr(6)); // Skip "Name: "
            } else if (line.find("Class: ") == 0) {
                classes.push_back(line.substr(7)); // Skip "Class: "
            } else if (line.find("Phone number: ") == 0) {
                phoneNumbers.push_back(stoll(line.substr(14))); // Skip "Phone number: "
            }
        }

        myfile.close();
        int n = ids.size();
        for (int i = 1; i < n; i++) {
            int key_id = ids[i];
            string key_name = names[i];
            string key_class = classes[i];
            int key_phone = phoneNumbers[i];

            int j = i - 1;
            while (j >= 0 && ids[j] > key_id) {
                ids[j + 1] = ids[j];
                names[j + 1] = names[j];
                classes[j + 1] = classes[j];
                phoneNumbers[j + 1] = phoneNumbers[j];
                j = j - 1;
            }

            ids[j + 1] = key_id;
            names[j + 1] = key_name;
            classes[j + 1] = key_class;
            phoneNumbers[j + 1] = key_phone;
        }

        // Assuming that ids vector is sorted, perform binary search
        bool searchfound = false;
        int low = 0;
        int high = ids.size() - 1;

        while (low <= high) {
            int mid = (low + high) / 2;

            if (ids[mid] == search_id) {
                searchfound = true;
                cout << "ID: " << ids[mid] << endl;
                cout << "Name: " << names[mid] << endl;
                cout << "Class: " << classes[mid] << endl;
                cout << "Phone number:+60" << phoneNumbers[mid] << endl << endl;
                cout << "Record is successfully found !!! " << endl;
                break;
            } else if (ids[mid] < search_id) {
                low = mid + 1;
            } else {
                high = mid - 1;
            }
        }

        if (!searchfound)
            cout << "No records found for " << search_id << "!!! " << endl;

    } catch (const exception &e) {
        cout << "Exception: " << e.what() << endl;
    }
}



void editstudentrecord(int edit_id)
{
    ids.clear();
    names.clear();
    classes.clear();
    phoneNumbers.clear();

            try {
        myfile.open("Student.txt", ios::in);

        string line;
        while (getline(myfile, line)) {
            if (line.find("ID: ") == 0) {
                ids.push_back(stoi(line.substr(4))); // Skip "ID: "
            } else if (line.find("Name: ") == 0) {
                names.push_back(line.substr(6)); // Skip "Name: "
            } else if (line.find("Class: ") == 0) {
                classes.push_back(line.substr(7)); // Skip "Class: "
            } else if (line.find("Phone number: ") == 0) {
                phoneNumbers.push_back(stoll(line.substr(14))); // Skip "Phone number: "
            }
        }
    } catch (const ifstream::failure& e) {
        cout << "Error reading from file: " << e.what() << endl;
        return;
    }

    myfile.close();

    bool editfound = false;
    for (int i = 0; i < ids.size(); ++i) {
        if (ids[i] == edit_id) {
            editfound = true;
            do {
        cout << "Enter ID (100-999): ";
        cin >> id;

       if (cin.fail() || id < 100 || id > 999) {
            cin.clear(); // clear the input buffer to restore cin to a usable state
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // ignore the invalid input
            cout << "Error please enter a valid ID within the range (100-999)." << endl;
            id = 0; // Reset id to 0 to ensure the loop continues until a valid ID is entered
        }
    } while (id < 100 || id > 999 );
    ids[i] = id;
    cout << endl;

    do {
        cout << "Enter name: ";
        cin.ignore();
        getline(cin, name);

            if (name.empty()) {
                cout << "Name cannot be empty. Please enter name again." << endl;
            } else if (!(name.length() <= 25)) {
                cout << "Name is too long. Please enter name again. " << endl;
            } else if (containinteger(name)) {
                cout << "Name cannot contain integers. Please enter name again. " << endl;
            }

    } while (name.length() > 25 || name.empty() || containinteger(name));
    names[i] = name;
    cout << endl;


    do {
        cout << "Enter class: ";
        cin >> class_;

        if (class_ == "Science" || class_ == "science") {
            classes[i] = class_;
        } else if (class_ == "Art" || class_ == "art") {
            classes[i] = class_;
        } else {
            cout << "No such class. Please enter the class again. ";
        }

    } while (!(class_ == "Science" || class_ == "science" || class_ == "Art" || class_ == "art"));
    cout << endl;

    do {
        cin.ignore();
        cin.clear();
        cout << "Enter phone number: +60";
        cin >> phonenumbers;

        if (phonenumbers >= 100000000 && phonenumbers <= 1999999999) {
            phoneNumbers[i] = phonenumbers;
        } else {
            cout << "Error: Please enter a valid phone number with 9 or 10 digits." << endl;
        }

    } while (!(phonenumbers >= 100000000 && phonenumbers <= 1999999999));

            try {
                myfile.open("Student.txt", ios::out);

                for (int i = 0; i < ids.size(); ++i) {
                    myfile << "ID: " << ids[i] << endl;
                    myfile << "Name: " << names[i] << endl;
                    myfile << "Class: " << classes[i] << endl;
                    myfile << "Phone number: " << phoneNumbers[i] << endl;
                }
            } catch (const ofstream::failure& e) {
                cout << "Error writing to file: " << e.what() << endl;
                return;
            }

            myfile.close();
        }
    }

    if (editfound) {
        cout << endl << "Record for " << edit_id << " has been edited successfully." << endl;
    } else {
        cout << endl << "No records found for " << edit_id << "!!!" << endl;
    }
}

void inputstudentresult(int input_id)
{

    ids.clear();
    names.clear();
    classes.clear();
    phoneNumbers.clear();

        myfile.open("Student.txt", ios::in);
        if (myfile.is_open())
        {
        string line;
        while (getline(myfile, line))
        {
           // int i;
            if (line.find("ID: ") == 0) {
            ids.push_back(stoi(line.substr(4))); // Skip "Age: "
        }   else if (line.find("Name: ") == 0) {
            names.push_back(line.substr(6)); // Skip "Name: "
            // cout << names[i] << endl;
        }   else if (line.find("Class: ") == 0) {
            classes.push_back(line.substr(7)); // Skip "Class: "
        }   else if (line.find("Phone number: ") == 0) {
            phoneNumbers.push_back(stoll(line.substr(14))); // Skip "Phone number: "
        }


        }

    }
        myfile.close();

         // cout << classes[3] << endl;

        inputfound = false;
        for (int i = 0; i < ids.size(); ++i) {
            if (ids[i] == input_id)
            {
                inputfound = true;
                system("cls");
                    cout << "ID: " << ids[i] << endl;
                    cout << "Name: " << names[i] << endl;
                    cout << "Class: " << classes[i] << endl;
                    cout << "Phone number: +60" << phoneNumbers[i] << endl << endl;
                    cout << "Record is found. Please enter the results for this student." << endl << endl;
                    cout << "Enter the marks for the following Core Subject: " << endl;




                    cout << "Bahasa Melayu: ";
                    //marks[0] = getValidatedInput("", 0, 100);
                    cin >> marks[0];
                    while (marks[0] < 0 || marks[0] > 100) {
                    cout << "Invalid input! Please enter a mark between 0 and 100 for Bahasa Melayu: ";
                    cin >> marks[0];
                    }

                    cout << "English: ";
                    cin >> marks[1];
                    while (marks[1] < 0 || marks[1] > 100) {
                    cout << "Invalid input! Please enter a mark between 0 and 100 for English: ";
                    cin >> marks[1];
                    }

                    cout << "Chinese: ";
                    cin >>marks[2];
                    while (marks[2] < 0 || marks[2] > 100) {
                    cout << "Invalid input! Please enter a mark between 0 and 100 for Chinese: ";
                    cin >> marks[2];
                    }

                    cout << "Mathematics: ";
                    cin >> marks[3];
                    while (marks[3] < 0 || marks[3] > 100) {
                    cout << "Invalid input! Please enter a mark between 0 and 100 for Mathematics: ";
                    cin >> marks[3];
                    }

                    cout << "History: ";
                    cin >> marks[4];
                    while (marks[4] < 0 || marks[4] > 100) {
                    cout << "Invalid input! Please enter a mark between 0 and 100 for History: ";
                    cin >> marks[4];
                    }

                    cout << "Moral: ";
                    cin >> marks[5];
                    while (marks[5] < 0 || marks[5] > 100) {
                    cout << "Invalid input! Please enter a mark between 0 and 100 for Moral: ";
                    cin >> marks[5];
                    }

                    if (classes[i] == "Science" || classes [i] == "science")
                    {
                        cout << endl;
                        cout << "Science Stream Subjects: " << endl;

                        cout << "Physics: ";
                        cin >> marks[6];
                        while (marks[6] < 0 || marks[6] > 100) {
                        cout << "Invalid input! Please enter a mark between 0 and 100 for Physics: ";
                        cin >> marks[6];
                        }

                        cout << "Chemistry: ";
                        cin >> marks[7];
                        while (marks[7] < 0 || marks[7] > 100) {
                        cout << "Invalid input! Please enter a mark between 0 and 100 for Chemistry: ";
                        cin >> marks[7];
                        }

                        cout << "Biology: ";
                        cin >> marks[8];
                        while (marks[8] < 0 || marks[8] > 100) {
                        cout << "Invalid input! Please enter a mark between 0 and 100 for Biology: ";
                        cin >> marks[8];
                        }

                        cout << "Additional Mathematics: ";
                        cin >> marks[9];
                        while (marks[9] < 0 || marks[9] > 100) {
                        cout << "Invalid input! Please enter a mark between 0 and 100 for Additional Mathematics: ";
                        cin >> marks[9];
                        }

                    }
                    else if (classes[i] == "Art" || classes[i] == "art")
                    {
                        cout << endl;
                        cout << "Art Stream Subjects: " << endl;

                        cout << "Accounting: ";
                        cin >> marks[6];
                        while (marks[6] < 0 || marks[6] > 100) {
                        cout << "Invalid input! Please enter a mark between 0 and 100 for Accounting: ";
                        cin >> marks[6];
                        }

                        cout << "Economics: ";
                        cin >> marks[7];
                        while (marks[7] < 0 || marks[7] > 100) {
                        cout << "Invalid input! Please enter a mark between 0 and 100 for Economics: ";
                        cin >> marks[7];
                        }

                        cout << "Business: ";
                        cin >> marks[8];
                        while (marks[8] < 0 || marks[8] > 100) {
                        cout << "Invalid input! Please enter a mark between 0 and 100 for Business: ";
                        cin >> marks[8];
                        }

                        cout << "Geography: ";
                        cin >> marks[9];
                        while (marks[9] < 0 || marks[9] > 100) {
                        cout << "Invalid input! Please enter a mark between 0 and 100 for Geography: ";
                        cin >> marks[9];
                        }

                    }
                    // save results to file
                    myfile.open("Mark.txt", ios::app);
                    if (myfile.is_open())
                    {
                        myfile << "ID: " << ids[i] << endl;
                        myfile << "Name: " << names[i] << endl;
                        myfile << "Class: " << classes[i] << endl;
                        myfile << "Phone number: +60" << phoneNumbers[i] << endl;
                        myfile << endl;
                        myfile << "Exam Result for " << ids[i] << endl;
                        myfile << "Core Subjects: " << endl;
                        myfile << "Bahasa Melayu: " << marks[0] << endl;
                        myfile << "English: " << marks[1] << endl;
                        myfile << "Chinese: " << marks[2] << endl;
                        myfile << "Mathematics: " << marks[3] << endl;
                        myfile << "History: " << marks[4] << endl;
                        myfile << "Moral: " << marks[5] << endl;
                        myfile << endl;

                        if (classes[i] == "Science" || classes [i] == "science"){

                        myfile << "Science Stream Subjects: " << endl;
                        myfile << "Physics: " << marks[6] << endl;
                        myfile << "Chemistry: " << marks[7] << endl;
                        myfile << "Biology: " << marks[8] << endl;
                        myfile << "Additional Mathematics: " << marks[9] << endl;
                        }

                        else if (classes[i] == "Art" || classes[i] == "art"){
                        myfile << "Art Stream Subjects: " << endl;
                        myfile << "Accounting: " << marks[6] << endl;
                        myfile << "Economics: " << marks[7] << endl;
                        myfile << "Business: " << marks[8] << endl;
                        myfile << "Geography: " << marks[9] << endl;
                        }

                        myfile.close();
                    }
                    break;
            }

            }

        if (!inputfound)
            cout << endl << "No records found for " << input_id << "!!! " << endl;


}

void viewresult(int view_id)
{
    while (true) {
        cout << "Enter ID (between 100 and 999): ";
        cin >> view_id;

        if (cin.fail() || view_id < 100 || view_id > 999) {
            cin.clear();  // clear input buffer to restore cin to a usable state
            cin.ignore(numeric_limits<streamsize>::max(), '\n');  // ignore last input
            cout << "Invalid ID. Please enter a valid ID between 100 and 999." << endl << endl;
        } else {
            break;  // valid ID entered, exit the loop
        }
    }
             try

             {
            ifstream myfile("Mark.txt", ios::in);
            if (!myfile.is_open()) {
                throw runtime_error("Error opening file Mark.txt");
            }
        {
        string line;
        while (getline(myfile, line))
        {
           // int i;
            if (line.find("ID: ") == 0) {
            ids.push_back(stoi(line.substr(4))); // Skip "ID: "
            // convert substring to integer before assigning
        }   else if (line.find("Name: ") == 0) {
            names.push_back(line.substr(6)); // Skip "Name: "
        }   else if (line.find("Class: ") == 0) {
            classes.push_back(line.substr(7)); // Skip "Class: "
        }   else if (line.find("Phone number: +60") == 0) {
            phoneNumbers.push_back(stoll(line.substr(17))); // Skip "Phone number: "
        }   else if (line.find("Bahasa Melayu: ") == 0) {
            marks[0] = stoi(line.substr(15));
        }   else if (line.find("English: ") == 0) {
            marks[1] = stoi(line.substr(9));
        }   else if (line.find("Chinese: ") == 0) {
            marks[2] = stoi(line.substr(9));
        }   else if (line.find("Mathematics: ") == 0) {
            marks[3] = stoi(line.substr(13));
        }   else if (line.find("History: ") == 0) {
            marks[4] = stoi(line.substr(9));
        }   else if (line.find("Moral: ") == 0) {
            marks[5] = stoi(line.substr(7));
        }   else if (line.find("Physics: ") == 0) {
            marks[6] = stoi(line.substr(9));
        }   else if (line.find("Chemistry: ") == 0) {
            marks[7] = stoi(line.substr(11));
        }   else if (line.find("Biology: ") == 0) {
            marks[8] = stoi(line.substr(9));
        }   else if (line.find("Additional Mathematics: ") == 0) {
            marks[9] = stoi(line.substr(24));
        }   else if (line.find("Accounting: ") == 0) {
            marks[6] = stoi(line.substr(12));
        }   else if (line.find("Economics: ") == 0) {
            marks[7] = stoi(line.substr(11));
        }   else if (line.find("Business: ") == 0) {
            marks[8] = stoi(line.substr(10));
        }   else if (line.find("Geography: ") == 0) {
            marks[9] = stoi(line.substr(11));
        }

        }

    }
        myfile.close();
} catch (const exception& e) {
            cout << "An error occurred: " << e.what() << endl;
            return;
        }

        viewfound = false;
        for (int i = 0; i < ids.size(); ++i) {
            if (ids[i] == view_id)
            {
                viewfound = true;
                    cout << endl;
                    system("cls");
                    cout << "----------------------------------------------------\n";
                    cout << "|               EXAMINATION RESULT                 |\n";
                    cout << "----------------------------------------------------\n";


                    cout << " ID: " << ids[i] << endl;
                    cout << " Name: " << names[i] << endl;
                    cout << " Class: " << classes[i] << endl;
                    cout << " Phone number: +60" << phoneNumbers[i] << endl;


                    cout << "----------------------------------------------------";
                    cout << "\n|     SUBJECT          \t               |   MARKS   |" << endl;
                    cout << "----------------------------------------------------";
                    cout << "\n|     Bahasa Melayu                    |    "<< marks[0] << "     |" << endl;
                    cout << "----------------------------------------------------\n";
                    cout << "|     English                          |    "<< marks[1] << "     |" <<  endl;
                    cout << "----------------------------------------------------\n";
                    cout << "|     Chinese                          |    " << marks[2] << "     |" <<  endl;
                    cout << "----------------------------------------------------\n";
                    cout << "|     Mathematics                      |    " << marks[3] << "     |" <<  endl;
                    cout << "----------------------------------------------------\n";
                    cout << "|     History                          |    " << marks[4] << "     |" <<  endl;
                    cout << "----------------------------------------------------\n";
                    cout << "|     Moral                            |    " << marks[5] << "     |" <<  endl;
                    cout << "----------------------------------------------------\n";

      if (classes[i] == "Science" || classes[i] == "science")
                    {

                        cout << "|     Physical                         |    " << marks[6] << "     |" <<  endl;
                        cout << "----------------------------------------------------\n";
                        cout << "|     Chemistry                        |    " << marks[7] << "     |" <<  endl;
                        cout << "----------------------------------------------------\n";
                        cout << "|     Biology                          |    " << marks[8] << "     |" <<  endl;
                        cout << "----------------------------------------------------\n";
                        cout << "|     Additional Mathematics           |    " << marks[9] << "     |" <<  endl;
                        cout << "----------------------------------------------------\n";
                    }

     else if (classes[i] == "Art" || classes[i] == "art")
                    {

                        cout << "|     Accounting                       |    " << marks[6] << "     |" <<  endl;
                        cout << "----------------------------------------------------\n";
                        cout << "|     Economic                         |    " << marks[7] << "     |" <<  endl;
                        cout << "----------------------------------------------------\n";
                        cout << "|     Business                         |    " << marks[8] << "     |" <<  endl;
                        cout << "----------------------------------------------------\n";
                        cout << "|     Geography                        |    " << marks[9] << "     |" <<  endl;
                        cout << "----------------------------------------------------\n";
                    }

      // print class based subjects

      cout << "\n Congratulations!!!! \n";

      break;
    }
  }

  if (!viewfound) {
    cout << "----------------------------------------------------\n";
    cout << "|         No record found for " << view_id <<"                  |\n";
    cout << "----------------------------------------------------\n";
  }
}


};



class Teacher: public Person
{
private:

public:
    Teacher()
    {

    }

    void addteacherrecord(){
    // Input data into vectors (you can replace this with user input or any other data source)
    do{
        cout << "Enter ID (001-199): ";
        cin >> id;

           if (cin.fail() || id < 001 || id > 199) {
            cin.clear(); // clear the input buffer to restore cin to a usable state
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // ignore the invalid input
            cout << "Error please enter a valid ID within the range (001-199)." << endl;
            id = 0; // Reset id to 0 to ensure the loop continues until a valid ID is entered
        }
    } while (id < 001 || id > 199);
    ids.push_back(id);
    cout << endl;

    do {
        cout << "Enter name: ";
        cin.ignore();
        getline(cin, name);

        if (!name.empty() && name.length() <= 25 && !containinteger(name)) {
            names.push_back(name);
        } else {
            if (name.empty()) {
                cout << "Name cannot be empty. Please enter name again." << endl;
            } else if(!(name.length() <= 25)){
                cout << "Name is too long. Please enter a name again. " << endl;
            } else {
                cout << "Name cannot contain integer. Please enter name again. " << endl;
            }
        }

    } while (name.length() > 25 || name.empty() || containinteger(name));
    cout << endl;


    while (true) {
        cout << "Enter Subject Taught: ";
        getline(cin, subject);

        // Convert input to lowercase for case-insensitive comparison
        transform(subject.begin(), subject.end(), subject.begin(), ::tolower);

        if (subject == "bahasa melayu" || subject == "english" || subject == "chinese" ||
            subject == "mathematics" || subject == "history" || subject == "moral" ||
            subject == "physics" || subject == "chemistry" || subject == "biology" ||
            subject == "additional mathematics" || subject == "accounting" || subject == "economics" ||
            subject == "business" || subject == "geography") {
            subjects.push_back(subject);
            break;
        } else {
            cout << "No such subject. Please enter the subject again." << endl;
        }
    }


    do {
        cin.ignore();
        cin.clear();
        cout << "Enter phone number: +60";
        cin >> phonenumbers;

        if (phonenumbers >= 100000000 && phonenumbers <= 1999999999) {
            phoneNumbers.push_back(phonenumbers);
            break;
        } else {
            cout << "Error: Please enter a valid phone number with 9 or 10 digits." << endl;
        }

    } while (!(phonenumbers >= 100000000 && phonenumbers <= 1999999999));

    try {
        myfile.open("Teacher.txt", ios::app);

        if (!myfile.is_open()) {
            throw runtime_error("Error opening file");
        }

        myfile << "ID: " << id << endl;
        myfile << "Name: " << name << endl;
        myfile << "Subject Taught: " << subject << endl;
        myfile << "Phone number: " << phonenumbers << endl;
        myfile << endl;

        myfile.close();
    } catch (const exception& e) {
        cout << "Exception: " << e.what() << endl;
    }

}

void displayteacherrecord()
{

try {
        myfile.open("Teacher.txt", ios::in);

        if (!myfile.is_open()) {
            throw runtime_error("Error opening file");
        }

        string line;
        while (getline(myfile, line)) {
            if (line.find("ID: ") == 0) {
                q_ids.push(stoi(line.substr(4))); // Skip "ID: "
            } else if (line.find("Name: ") == 0) {
                q_names.push(line.substr(6)); // Skip "Name: "
            } else if (line.find("Subject Taught: ") == 0) {
                q_subjects.push(line.substr(16)); // Skip "Subject Taught: "
            } else if (line.find("Phone number: ") == 0) {
                q_phoneNumbers.push(stoll(line.substr(14))); // Skip "Phone number: "
            }
        }

        myfile.close();

        while (!q_ids.empty()) {
            cout << "ID: " << q_ids.front() << endl;
            q_ids.pop();
            cout << "Name: " << q_names.front() << endl;
            q_names.pop();
            cout << "Subject Taught: " << q_subjects.front() << endl;
            q_subjects.pop();
            cout << "Phone number: +60" << q_phoneNumbers.front() << endl;
            q_phoneNumbers.pop();
            cout << endl;
        }
    } catch (const exception &e) {
        cout << "Exception: " << e.what() << endl;
    }
}

void sortteacherrecord() {

    try {
        myfile.open("Teacher.txt", ios::in);
        if (!myfile.is_open()) {
            throw runtime_error("Error opening file: Teacher.txt");
        }
        string line;
        while (getline(myfile, line)) {
            if (line.find("ID: ") == 0) {
                q_ids.push(stoi(line.substr(4))); // Skip "ID: "
            } else if (line.find("Name: ") == 0) {
                q_names.push(line.substr(6)); // Skip "Name: "
            } else if (line.find("Subject Taught: ") == 0) {
                q_subjects.push(line.substr(16)); // Skip "Subject Taught: "
            } else if (line.find("Phone number: ") == 0) {
                q_phoneNumbers.push(stoll(line.substr(14))); // Skip "Phone number: "
            }
        }
        myfile.close();

        // Perform Insertion Sort based on IDs
        queue<int> sorted_ids;
        queue<string> sorted_names;
        queue<string> sorted_subjects;
        queue<int> sorted_phoneNumbers;

        while (!q_ids.empty()) {
            int current_id = q_ids.front();
            string current_name = q_names.front();
            string current_subject = q_subjects.front();
            int current_phone = q_phoneNumbers.front();

            q_ids.pop();
            q_names.pop();
            q_subjects.pop();
            q_phoneNumbers.pop();

            // Insertion Sort in the temporary queues
            while (!sorted_ids.empty() && current_id < sorted_ids.front()) {
                q_ids.push(sorted_ids.front());
                q_names.push(sorted_names.front());
                q_subjects.push(sorted_subjects.front());
                q_phoneNumbers.push(sorted_phoneNumbers.front());

                sorted_ids.pop();
                sorted_names.pop();
                sorted_subjects.pop();
                sorted_phoneNumbers.pop();
            }

            sorted_ids.push(current_id);
            sorted_names.push(current_name);
            sorted_subjects.push(current_subject);
            sorted_phoneNumbers.push(current_phone);
        }

        // Transfer sorted data back to original queues
        while (!sorted_ids.empty()) {
            q_ids.push(sorted_ids.front());
            q_names.push(sorted_names.front());
            q_subjects.push(sorted_subjects.front());
            q_phoneNumbers.push(sorted_phoneNumbers.front());

            sorted_ids.pop();
            sorted_names.pop();
            sorted_subjects.pop();
            sorted_phoneNumbers.pop();
        }

        // Print the sorted data using queues
        while (!q_ids.empty()) {
            cout << "ID: " << q_ids.front() << endl;
            cout << "Name: " << q_names.front() << endl;
            cout << "Subject Taught: " << q_subjects.front() << endl;
            cout << "Phone number: +60" << q_phoneNumbers.front() << endl;
            cout << endl;

            q_ids.pop();
            q_names.pop();
            q_subjects.pop();
            q_phoneNumbers.pop();
        }


    } catch (const exception &e) {
        cout << "Exception: " << e.what() << endl;
    }
}
void latestteacherrecord(int LatestRecordToDisplay) {

    try {
        myfile.open("Teacher.txt", ios::in);
        if (!myfile.is_open()) {
            throw runtime_error("Error opening file: Student.txt");
        }

        string line;
        int totalRecord = 0;

        // Read the entire file
        while (getline(myfile, line)) {
            if (line.find("ID: ") == 0) {
                s_ids.push(stoi(line.substr(4))); // Skip "ID: "
            } else if (line.find("Name: ") == 0) {
                s_names.push(line.substr(6)); // Skip "Name: "
            } else if (line.find("Subject Taught: ") == 0) {
                s_subjects.push(line.substr(16)); // Skip "Class: "
            } else if (line.find("Phone number: ") == 0) {
                s_phoneNumbers.push(stoll(line.substr(14))); // Skip "Phone number: "
            }
            totalRecord++;
        }

        myfile.close();

        // Print the specified number of records from the end
        // min = find minimum value between NUMBER OF records user wants to display
        //       and total number of records read from the file.
        // min is to ensure "latest records to display" doesn't exceed total number
        // of records available.
        // Example: if user wants to display 10 records, but there are only 5,
        // "latest record to display will be set to 5. "
        int linesToDisplay = min(LatestRecordToDisplay, totalRecord);

        // Print desired number of records or print until one of the stacks becomes empty
        while (linesToDisplay > 0 && !s_ids.empty() && !s_names.empty() && !s_subjects.empty() && !s_phoneNumbers.empty()) {
            cout << "ID: " << s_ids.top() << endl;
            s_ids.pop();
            cout << "Name: " << s_names.top() << endl;
            s_names.pop();
            cout << "Class: " << s_subjects.top() << endl;
            s_subjects.pop();
            cout << "Phone number: +60" << s_phoneNumbers.top() << endl;
            s_phoneNumbers.pop();
            cout << endl;

            linesToDisplay--;
        }
    } catch (const exception& e) {
        cout << "Exception: " << e.what() << endl;
    }
}


void deleteteacherrecord(int delete_id)
{
    // clear the vectors before reading, prevent duplication issue.
    ids.clear();
    names.clear();
    subjects.clear();
    phoneNumbers.clear();

    try {
        myfile.open("Teacher.txt", ios::in);

        if (!myfile.is_open()){
            throw runtime_error("Error opening file: Student.txt");
        }

        string line;
        while (getline(myfile, line))
        {
            if (line.find("ID: ") == 0) {
            ids.push_back(stoi(line.substr(4))); // Skip "Age: "
        }   else if (line.find("Name: ") == 0) {
            names.push_back(line.substr(6)); // Skip "Name: "
        }   else if (line.find("Subject Taught: ") == 0) {
            subjects.push_back(line.substr(16)); // Skip "Class: "
        }   else if (line.find("Phone number: ") == 0) {
            phoneNumbers.push_back(stoll(line.substr(14))); // Skip "Phone number: "
        }

    }
    myfile.close();

    // open temp.txt for output
    myfile.open("temp.txt", ios::out);

 if (!myfile.is_open()) {
            throw runtime_error("Error opening file: temp.txt");
        }

        bool deletefound = false;

        for (int i = 0; i < ids.size(); ++i) {
            if (ids[i] == delete_id)
            {
                deletefound = true;
            }
            else
            {
                myfile << "ID: " << ids[i] << endl;
                myfile << "Name: " << names[i] << endl;
                myfile << "Subject Taught: " << subjects[i] << endl;
                myfile << "Phone number: " << phoneNumbers[i] << endl;
            }
        }

        myfile.close();

       if (deletefound) {
            remove("Teacher.txt");
            rename("temp.txt", "Teacher.txt");
            cout << "Records for " << delete_id << " have been deleted successfully." << endl;
        } else {
            cout << "No records found for " << delete_id << "!!!" << endl;
        }

    } catch (const exception &e) {
        cout << "Exception: " << e.what() << endl;
    }
}

void searchteacherrecord(int search_id) {
    ids.clear();
    names.clear();
    subjects.clear();
    phoneNumbers.clear();

    try {
        myfile.open("Teacher.txt", ios::in);

        if (!myfile.is_open()) {
            throw runtime_error("Error opening file: Teacher.txt");
        }

        string line;
        while (getline(myfile, line)) {
            if (line.find("ID: ") == 0) {
                ids.push_back(stoi(line.substr(4))); // Skip "ID: "
            } else if (line.find("Name: ") == 0) {
                names.push_back(line.substr(6)); // Skip "Name: "
            } else if (line.find("Subject Taught: ") == 0) {
                subjects.push_back(line.substr(16)); // Skip "Subject Taught: "
            } else if (line.find("Phone number: ") == 0) {
                phoneNumbers.push_back(stoll(line.substr(14))); // Skip "Phone number: "
            }
        }
        myfile.close();

        bool searchfound = false;
        int low = 0;
        int high = ids.size() - 1;

        while (low <= high) {
            int mid = (low + high) / 2;

            if (ids[mid] == search_id) {
                searchfound = true;
                cout << "ID: " << ids[mid] << endl;
                cout << "Name: " << names[mid] << endl;
                cout << "Subject Taught: " << subjects[mid] << endl;
                cout << "Phone number:+60" << phoneNumbers[mid] << endl << endl;
                cout << "Record is successfully found !!! " << endl;
                break;
            } else if (ids[mid] < search_id) {
                low = mid + 1;
            } else {
                high = mid - 1;
            }
        }

        if (!searchfound)
            cout << "No records found for " << search_id << "!!! " << endl;

    } catch (const exception &e) {
        cout << "Exception: " << e.what() << endl;
    }
}

void editteacherrecord(int edit_id)
{
    ids.clear();
    names.clear();
    subjects.clear();
    phoneNumbers.clear();

            try {
        myfile.open("Teacher.txt", ios::in);

        string line;
        while (getline(myfile, line))
        {
            if (line.find("ID: ") == 0) {
            ids.push_back(stoi(line.substr(4))); // Skip "Age: "
        }   else if (line.find("Name: ") == 0) {
            names.push_back(line.substr(6)); // Skip "Name: "
            // cout << names[i] << endl;
        }   else if (line.find("Subject Taught: ") == 0) {
            subjects.push_back(line.substr(16)); // Skip "Class: "
        }   else if (line.find("Phone number: ") == 0) {
            phoneNumbers.push_back(stoll(line.substr(14))); // Skip "Phone number: "
        }

      }

    } catch (const ifstream::failure& e) {
        cout << "Error reading from file: " << e.what() << endl;
        return;
    }

    myfile.close();

    bool editfound = false;
    for (int i = 0; i < ids.size(); ++i) {
        if (ids[i] == edit_id)
            {
            editfound = true;
            do{
        cout << "Enter ID (001-199): ";
        cin >> id;

           if (cin.fail() || id < 001 || id > 199) {
            cin.clear(); // clear the input buffer to restore cin to a usable state
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // ignore the invalid input
            cout << "Error please enter a valid ID within the range (001-199)." << endl;
            id = 0; // Reset id to 0 to ensure the loop continues until a valid ID is entered
        }
    } while (id < 001 || id > 199);
    ids[i] = id;
    cout << endl;

    do {
        cout << "Enter name: ";
        cin.ignore();
        getline(cin, name);

        if (!name.empty() && name.length() <= 25 && !containinteger(name)) {
            names.push_back(name);
        } else {
            if (name.empty()) {
                cout << "Name cannot be empty. Please enter name again." << endl;
            } else if(!(name.length() <= 25)){
                cout << "Name is too long. Please enter a name again. " << endl;
            } else {
                cout << "Name cannot contain integer. Please enter name again. " << endl;
            }
        }

    } while (name.length() > 25 || name.empty() || containinteger(name));
    names[i] = name;
    cout << endl;


    while (true) {
        cout << "Enter Subject Taught: ";
        getline(cin, subject);

        // Convert input to lowercase for case-insensitive comparison
        transform(subject.begin(), subject.end(), subject.begin(), ::tolower);

        if (subject == "bahasa melayu" || subject == "english" || subject == "chinese" ||
            subject == "mathematics" || subject == "history" || subject == "moral" ||
            subject == "physics" || subject == "chemistry" || subject == "biology" ||
            subject == "additional mathematics" || subject == "accounting" || subject == "economics" ||
            subject == "business" || subject == "geography") {
            subjects[i] = subject;
            break;
        } else {
            cout << "No such subject. Please enter the subject again." << endl;
        }
    }


    do {
        cin.ignore();
        cin.clear();
        cout << "Enter phone number: +60";
        cin >> phonenumbers;

        if (phonenumbers >= 100000000 && phonenumbers <= 1999999999) {
            phoneNumbers[i] = phonenumbers;
            break;
        } else {
            cout << "Error: Please enter a valid phone number with 9 or 10 digits." << endl;
        }

    } while (!(phonenumbers >= 100000000 && phonenumbers <= 1999999999));


            try {
                myfile.open("Teacher.txt", ios::out);

                for (int i = 0; i < ids.size(); ++i) {
                    myfile << "ID: " << ids[i] << endl;
                    myfile << "Name: " << names[i] << endl;
                    myfile << "Subject Taught: " << subjects[i] << endl;
                    myfile << "Phone number: " << phoneNumbers[i] << endl;
                }
            } catch (const ofstream::failure& e) {
                cout << "Error writing to file: " << e.what() << endl;
                return;
            }

            myfile.close();
        }
    }

    if (editfound) {
        cout << endl << "Record for " << edit_id << " has been edited successfully." << endl;
    } else {
        cout << endl << "No records found for " << edit_id << "!!!" << endl;
    }
}




}
;


void loading() {
    system("Color f0");
    int width = 30; // Width of the pattern
    int position = 5; // Initial position of the pattern

    while (true) {

        system("cls");

        // Print spaces to move the pattern to the current position
        for (int i = 0; i < position; i++) {
            cout << " ";
        }

        // Print the moving pattern
        cout << "LOADING..." << endl;

        // Update the position for the next frame
        position++;

        // If the pattern reaches the right edge, reset the position to the left
        if (position >= width) {
            position = 0;
        }

        // Sleep for a short duration to control the speed of movement
        this_thread::sleep_for(chrono::milliseconds(20));

        // Check if the loading animation is complete
        if (position == 0) {
            // Sleep for a moment before transitioning to the next page
            this_thread::sleep_for(chrono::seconds(1));
            system("cls");
            // Exit the loop and end the program
            break;
        }
    }
}



void time() {
    // Get the current time
    time_t currentTime = time(nullptr);

    // Convert the current time to a string representation
    char* timeString = ctime(&currentTime);

    cout << timeString ;
}



string starpass()
    {
        string pass = "";
        char ch;
        while ((ch = _getch()) != 13 && ch != '\n')
        { // Loop until Enter (13 in ASCII) is pressed
            if (ch == 8)
            { // Handle backspace (8 in ASCII)
                if (!pass.empty())
                {
                    cout << "\b \b"; // Move the cursor back, erase character, move back again
                    pass.pop_back(); // Remove the last character from the password string
                }
            }
            else
            {
                pass.push_back(ch); // Add character to the password string
                cout << '*';        // Print '' to represent the password character
            }
        }
        cout << endl;
        return pass;
    }



int main()
{
    string pass = "GKS"; // password
    string pass_in;
    char response;
    int choice, delete_id, search_id, edit_id, input_id, view_id, LatestRecordToDisplay;
    Student student1;
    Teacher teacher1;

    loading();
    password:
    display_menu();
    cout << "ENTER PASSWORD : ";
    pass_in = starpass();

    if (pass_in == pass){
    //{*/
    cout << "Login at: ";
    time();
    system ("pause");}
       else
    {
        if (pass_in != pass)
        {

            cout << endl;
            Beep(1500, 500);  // 400 Hz,500 milliseconds
            //goto password;
            cout << "--------------------------------------" << endl;
            cout << "| ACCESS DENIED. PLEASE TRY AGAIN !!!|" << endl;
            cout << "--------------------------------------" << endl;
            system("pause");
            system("cls");
           // goto password;
        }
         goto password;
    }
//display_menu();


    do{
    Beep(400, 500);  // 400 Hz,500 milliseconds
    system("cls");
    display_mainmenu();
	cout<<"Please Enter Your Choice : ";
	cin >> choice;
	cout<<endl;

    if (choice == 1)
    {
        Beep(400, 500);  // 400 Hz,500 milliseconds
        system("cls");
        gks();
        as();
        student1.addstudentrecord();
    }
    else if (choice == 2)
    {
        Beep(400, 500);  // 400 Hz,500 milliseconds
        system("cls");
        gks();
        ir();
        cout << "Enter Student ID to add result: ";
        cin >> input_id;
        student1.inputstudentresult(input_id);
    }
    else if (choice == 3)
    {
        Beep(400, 500);  // 400 Hz,500 milliseconds
        system("cls");
        gks();
        vs();
        student1.displaystudentrecord();
    }
    else if(choice == 4)
    {
        Beep(400, 500);  // 400 Hz,500 milliseconds
        system("cls");
        gks();
        vs();
        student1.sortstudentrecord();
    }
    else if (choice == 5)
    {
        Beep(400, 500);  // 400 Hz,500 milliseconds
        system("cls");
        gks();
        vs();
        cout << "Latest Record to display: ";
        cin >> LatestRecordToDisplay;
        // cout << endl;
        student1.lateststudentrecord(LatestRecordToDisplay);
    }
    else if (choice == 6)
    {
        Beep(400, 500);  // 400 Hz,500 milliseconds
        system("cls");
        gks();
        vr();
        /*cout << "Enter Student ID to view result: ";
        cin >> view_id;*/
        student1.viewresult(view_id);
    }
    else if(choice == 7)
    {
        Beep(400, 500);  // 400 Hz,500 milliseconds
        system("cls");
        gks();
        scs();
        cout << "Enter ID to search: ";
        cin >> search_id ;
        cout << endl;
        student1.searchstudentrecord(search_id);
    }
    else if(choice == 8)
    {
        Beep(400, 500);  // 400 Hz,500 milliseconds
        system("cls");
        gks();
        es();
        cout << "Enter ID to edit: ";
        cin >> edit_id;
        student1.editstudentrecord(edit_id);
    }
    else if (choice == 9)
    {
        Beep(400, 500);  // 400 Hz,500 milliseconds
        system("cls");
        gks();
        ds();
        cout << "Enter ID to delete: ";
        cin >> delete_id;
        student1.deletestudentrecord(delete_id);
    }

    else if (choice == 10)
    {
        Beep(400, 500);  // 400 Hz,500 milliseconds
        system("cls");
        gks();
        atc();
        teacher1.addteacherrecord();

    }

    else if (choice == 11)
    {
        Beep(400, 500);  // 400 Hz,500 milliseconds
        system("cls");
        gks();
        vtc();
        teacher1.displayteacherrecord();

    }
    else if(choice == 12)
    {
        Beep(400, 500);  // 400 Hz,500 milliseconds
        system("cls");
        gks();
        vtc();
        teacher1.sortteacherrecord();
    }
    else if (choice == 13)
    {
        Beep(400, 500);  // 400 Hz,500 milliseconds
        system("cls");
        gks();
        vtc();
        cout << "Latest Record to display: ";
        cin >> LatestRecordToDisplay;
        // cout << endl;
        teacher1.latestteacherrecord(LatestRecordToDisplay);
    }
    else if(choice == 14)
    {
        Beep(400, 500);  // 400 Hz,500 milliseconds
        system("cls");
        gks();
        stc();
        cout << "Enter ID to search: ";
        cin >> search_id;
        cout << endl;
        teacher1.searchteacherrecord(search_id);
    }
    else if(choice == 15)
    {
        Beep(400, 500);  // 400 Hz,500 milliseconds
        system("cls");
        gks();
        etc();
        cout << "Enter ID to edit: ";
        cin >> edit_id;
        teacher1.editteacherrecord(edit_id);
    }

    else if(choice == 16)
    {
        Beep(400, 500);  // 400 Hz,500 milliseconds
        system("cls");
        gks();
        dtc();
        cout << "Enter ID to delete: ";
        cin >> delete_id;
        teacher1.deleteteacherrecord(delete_id);
    }
    else if(choice == 0)
    {
        Beep(400, 500);  // 400 Hz,500 milliseconds
        system("cls");
        gks();
        ex();
        cout << endl <<"You Have Successfully Exit." << endl;
        cout << "Logout at: ";
        time();
        break;
    }
    else
    {
        //range not from 1 to 10 (check invalid)
        if (choice < 1 || choice > 16)
        {
            Beep(1500, 500);  // 1000 Hz,500 milliseconds
            cout << "INVALID INPUT. PLEASE TRY AGAIN." << endl;
        }
    }

    cout << endl << "Do you want to continue with this system ? (Y or N) : "; // expect everyone to enter y/n
    cin >> response;
    system("cls");

}while (response == 'Y' || response == 'y');
    cout << "*--------------------------------------------------------------------*" << endl;
    cout << "  THANK YOU FOR USING GKS SCHOOL MANAGEMENT SYSTEM. HAVE A NICE DAY !" << endl;
    cout << "*--------------------------------------------------------------------*" << endl;

}

