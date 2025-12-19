#include <bits/stdc++.h>
#include <fstream>
#include <sstream>
#include <cstdio>
using namespace std;

void Login() {
    cout << "--------Login---------\n";
    string username, pass;
    string fileUser, filePass, fileEmail, filePhone;
    cout << "Enter user name :: ";
    cin.ignore();
    getline(cin, username);

    ifstream file("data.txt");
    string line;

    if (!file.is_open()) {
        cout << "No data in the file yet...." << endl;
        return;
    }

    while (getline(file, line)) {
        stringstream ss(line);
        getline(ss, fileUser, '*');
        getline(ss, filePass, '*');
        getline(ss, fileEmail, '*');
        getline(ss, filePhone, '*');

        if (username == fileUser) {
            for (int i=0; i<5; i++) {
                cout << "Enter Password :: ";
                getline(cin, pass);
                if (pass == filePass) {
                    cout << "Login Successful...\n";
                    return;
                }
                else if (i == 4) {
                    cout << "Password is Incorrect try again after 5 minutes..." << endl;
                    return;
                }
                else {
                    system("cls");
                    cout << "Incorrect Password...\n";
                    cout << 5-i-1 << " chance remaining...\n";
                }
            }
        }
    }
    file.close();
    cout << "No account with username '" << username << "' found in the system" << endl;

}

void Register() {
    cout << "-------Register--------\n";
    string username, password, email, phone;
    string fileUser, filePass, fileEmail, filePhone;
    cout << "Enter username :: ";
    cin.ignore();
    getline(cin, username);

    ifstream file("data.txt");
    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        getline(ss, fileUser, '*');
        getline(ss, filePass, '*');
        getline(ss, fileEmail, '*');
        getline(ss, filePhone, '*');
        if (username == fileUser) {
            cout << "User already exist.....\n";
            return;
        }
    }

    cout << "Enter password :: ";
    getline(cin, password);
    cout << "Enter email :: ";
    getline(cin, email);
    while (getline(file, line)) {
        stringstream ss(line);
        getline(ss, fileUser, '*');
        getline(ss, filePass, '*');
        getline(ss, fileEmail, '*');
        getline(ss, filePhone, '*');
        if (email == fileEmail) {
            cout << "Please use another email.....\n";
            return;
        }
    }
    cout << "Enter phone :: ";
    getline(cin, phone);

    fstream file1("data.txt", ios :: app);
    file1 << username << '*' << password << '*' << email << '*' << phone << endl;
    cout << "Successfully Registered\n";
    cout << "Now you can login...\n";

    file1.close();
    file.close();
}

void Forget() {
    cout << "-------FOrget Password----------\n";
    string username, password, email;
    string fileUser, filePass, fileEmail, filePhone;
    cin.ignore();
    cout << "Enter username :: ";
    getline(cin, username);    
    cout << "Enter email :: ";
    getline(cin, email);

    ifstream file("data.txt");
    ofstream temp("temp.txt");

    string line;
    bool found = false;
    while (getline(file, line)) {
        stringstream ss(line);
        getline(ss, fileUser, '*');
        getline(ss, filePass, '*');
        getline(ss, fileEmail, '*');
        getline(ss, filePhone, '*');

        if (fileUser == username && fileEmail == email) {
            found = true;
            cout << "Account Found...\n";
            cout << "Enter New Password :: ";
            getline(cin, password);
            temp << username << '*' << password << '*' << email << '*' << filePhone;
            cout << "Password changed successfully....\n";
        }
        else {
            temp << line << endl;
        }
    }
    temp.close();
    file.close();

    if (found) {
        remove("data.txt");
        rename("temp.txt", "data.txt");
    }
    else {
        cout << "Account doesnot found in the system" << endl;
        remove("temp.txt");
    }

}


int main() {
    int choice;
    while (true) {
        cout << "------------------MENU------------------\n";
        cout << "1. Login\n";
        cout << "2. Register\n";
        cout << "3. Forget Password\n";
        cout << "4. Exit\n";
        cout << "--------------------------------------\n";
        cout << "Enter your choice :: ";
        cin >> choice;
        switch (choice) {
            case 1:
                Login();
                break;
            case 2:
                Register();
                break;
            case 3:
                Forget();
                break;
            case 4:
                exit(0);
                break;
            default:
                cout << "Invalid Choice...!" << endl;
        }
    }
    return 0;
}