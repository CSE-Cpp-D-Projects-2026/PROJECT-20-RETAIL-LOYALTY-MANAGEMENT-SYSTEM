#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
using namespace std;
class Customer
{
    public:
    int cus_id;
    string cus_name;
    string cus_contact;
    string reg_date;
    double pur_amt;
    int points;
    string mem_status;
    string mem_tier;
    string exp_date;
    string trans_date;
};
void getCustomerInput(Customer &c)
{
    cout<<"\nEnter Customer ID: ";
    cin >>c.cus_id;

    cin.ignore();

    cout<<"Enter Customer Name: ";
    getline(cin, c.cus_name);

    cout<<"Enter Contact Number: ";
    getline(cin, c.cus_contact);

    cout<<"Enter Registration Date: ";
    getline(cin, c.reg_date);

    c.pur_amt = 0;
    c.points = 0;

    cout<<"Enter Membership Status: ";
    getline(cin, c.mem_status);

    cout<<"Enter Membership Tier: ";
    getline(cin, c.mem_tier);

    cout<<"Enter Expiry Date: ";
    getline(cin, c.exp_date);
    c.trans_date = c.reg_date;
}
void saveCustomer(Customer c)
{
    ofstream fout("customers.txt", ios::app);

    fout<<c.cus_id<<","
         << c.cus_name<<","
         << c.cus_contact<<","
         << c.reg_date<<","
         << c.pur_amt<<","
         << c.points<<","
         << c.mem_status<<","
         << c.mem_tier<<","
         << c.exp_date<<","
         << c.trans_date<<endl;

    fout.close();
}
void searchCustomer()
{
    int id;
    bool found = false;

    cout << "Enter Customer ID to search: ";
    cin >> id;

    ifstream fin("customers.txt");

    string line;

    while (getline(fin, line))
    {
        stringstream ss(line);

        string fileID, name, contact, regDate;
        string purAmt, points, status, tier;
        string expDate, transDate;

        getline(ss, fileID, ',');
        getline(ss, name, ',');
        getline(ss, contact, ',');
        getline(ss, regDate, ',');
        getline(ss, purAmt, ',');
        getline(ss, points, ',');
        getline(ss, status, ',');
        getline(ss, tier, ',');
        getline(ss, expDate, ',');
        getline(ss, transDate, ',');

        if (stoi(fileID) == id)
        {
            cout << "\n===== CUSTOMER DETAILS =====\n";

            cout << "Customer ID: " << fileID << endl;
            cout << "Customer Name: " << name << endl;
            cout << "Contact Number: " << contact << endl;
            cout << "Registration Date: " << regDate << endl;
            cout << "Purchase Amount: " << purAmt << endl;
            cout << "Points: " << points << endl;
            cout << "Membership Status: " << status << endl;
            cout << "Membership Tier: " << tier << endl;
            cout << "Expiry Date: " << expDate << endl;
            cout << "Transaction Date: " << transDate << endl;

            found = true;
            break;
        }
    }

    fin.close();

    if (!found)
    {
        cout << "\nCustomer Not Found!\n";
    }
}
void updateCustomer()
{
    int id, choice;
    bool found = false;

    cout << "Enter Customer ID to update: ";
    cin >> id;

    ifstream fin("customers.txt");
    ofstream fout("temp.txt");

    string line;

    while (getline(fin, line))
    {
        stringstream ss(line);

        string fileID, name, contact, regDate;
        string purAmt, points, status, tier;
        string expDate, transDate;

        getline(ss, fileID, ',');
        getline(ss, name, ',');
        getline(ss, contact, ',');
        getline(ss, regDate, ',');
        getline(ss, purAmt, ',');
        getline(ss, points, ',');
        getline(ss, status, ',');
        getline(ss, tier, ',');
        getline(ss, expDate, ',');
        getline(ss, transDate);

        if (stoi(fileID) == id)
        {
            found = true;

            cout << "\n1. Update Customer Name\n";
            cout << "2. Update Contact Number\n";
            cout << "Enter your choice: ";
            cin >> choice;

            cin.ignore();

            if (choice == 1)
            {
                cout << "Enter New Name: ";
                getline(cin, name);
            }
            else if (choice == 2)
            {
                cout << "Enter New Contact Number: ";
                getline(cin, contact);
            }
            else
            {
                cout << "Invalid Choice!\n";
            }
        }

        fout << fileID << ","
             << name << ","
             << contact << ","
             << regDate << ","
             << purAmt << ","
             << points << ","
             << status << ","
             << tier << ","
             << expDate << ","
             << transDate << endl;
    }

    fin.close();
    fout.close();

    if (found)
    {
        remove("customers.txt");
        rename("temp.txt", "customers.txt");

        cout << "\nCustomer Details Updated Successfully!\n";
    }
    else
    {
        remove("temp.txt");
        cout << "\nCustomer Not Found!\n";
    }
}
void membershipActivation()
{
    int id;
    bool found = false;

    cout << "Enter Customer ID: ";
    cin >> id;

    ifstream fin("customers.txt");
    ofstream fout("temp.txt");

    string line;

    while (getline(fin, line))
    {
        stringstream ss(line);

        string fileID, name, contact, regDate;
        string purAmt, points, status, tier;
        string expDate, transDate;

        getline(ss, fileID, ',');
        getline(ss, name, ',');
        getline(ss, contact, ',');
        getline(ss, regDate, ',');
        getline(ss, purAmt, ',');
        getline(ss, points, ',');
        getline(ss, status, ',');
        getline(ss, tier, ',');
        getline(ss, expDate, ',');
        getline(ss, transDate);

        if (stoi(fileID) == id)
        {
            found = true;

            string today;
            cout << "Enter Today's Date (YYYY-MM-DD): ";
            cin >> today;

            if (expDate >= today)
            {
                status = "Active";
                cout << "\nMembership is Active!\n";
            }
            else
            {
                status = "Inactive";
                cout << "\nMembership is Expired!\n";
            }

            cout << "Expiry Date: " << expDate << endl;
            cout << "Membership Status: " << status << endl;
        }

        fout << fileID << ","
             << name << ","
             << contact << ","
             << regDate << ","
             << purAmt << ","
             << points << ","
             << status << ","
             << tier << ","
             << expDate << ","
             << transDate << endl;
    }

    fin.close();
    fout.close();

    if (found)
    {
        remove("customers.txt");
        rename("temp.txt", "customers.txt");

        cout << "\nMembership Details Updated Successfully!\n";
    }
    else
    {
        remove("temp.txt");
        cout << "\nCustomer Not Found!\n";
    }
}
void membershipUpdation()
{
    int id;
    bool found = false;

    cout << "Enter Customer ID: ";
    cin >> id;

    ifstream fin("customers.txt");
    ofstream fout("temp.txt");

    string line;

    while (getline(fin, line))
    {
        stringstream ss(line);

        string fileID, name, contact, regDate;
        string purAmt, points, status, tier;
        string expDate, transDate;

        getline(ss, fileID, ',');
        getline(ss, name, ',');
        getline(ss, contact, ',');
        getline(ss, regDate, ',');
        getline(ss, purAmt, ',');
        getline(ss, points, ',');
        getline(ss, status, ',');
        getline(ss, tier, ',');
        getline(ss, expDate, ',');
        getline(ss, transDate);

        if (stoi(fileID) == id)
        {
            found = true;

            double amount = stod(purAmt);

            if (status == "ACTIVE" && tier == "SILVER" && amount >= 5000)
            {
                tier = "GOLD";
                cout << "\nMembership Upgraded to GOLD!\n";
            }
            else if (status == "ACTIVE" && tier == "GOLD" && amount >= 10000)
            {
                tier = "PLATINUM";
                cout << "\nMembership Upgraded to PLATINUM!\n";
            }
            else
            {
                cout << "\nMembership Tier Remains the Same!\n";
            }

            cout<<"Customer ID: "<<fileID<<endl;
            cout<<"Membership Status: "<<status<<endl;
            cout<<"Purchase Amount: "<<amount<<endl;
            cout<<"Membership Tier: "<<tier<<endl;
        }

        fout << fileID << ","
             << name << ","
             << contact << ","
             << regDate << ","
             << purAmt << ","
             << points << ","
             << status << ","
             << tier << ","
             << expDate << ","
             << transDate << endl;
    }

    fin.close();
    fout.close();

    if (found)
    {
        remove("customers.txt");
        rename("temp.txt", "customers.txt");

        cout<<"\nMembership Details Updated Successfully!\n";
    }
    else
    {
        remove("temp.txt");
        cout<<"\nCustomer Not Found!\n";
    }
}
int main()
{
    int choice,subchoice;

    do
    {
        cout<<"\n======== MAIN MENU ========\n";
        cout<<"1. Customer and Membership Management\n";
        cout<<"2. Reward Rule Configuration\n";
        cout<<"3. Purchase and Points Accrual\n";
        cout<<"4. Redemption and Adjustment\n";
        cout<<"5. Report\n";
        cout<<"6. Exit\n";

        cout<<"\nEnter your Choice: ";
        cin>>choice;

        switch(choice)
        {
            case 1:
                do
                {
                    cout<<"\nCUSTOMER AND MEMBERSHIP MANAGEMENT\n";
                    cout<<"1. Customer Registration\n";
                    cout<<"2. Customer Search\n";
                    cout<<"3. Customer Update\n";
                    cout<<"4. Membership Activation\n";
                    cout<<"5. Membership Updation\n";
                    cout<<"6. Back to Main Menu\n";

                    cout<<"Enter your choice: ";
                    cin>>subchoice;

                    switch(subchoice)
                    {
                        case 1:
                        {
                            Customer c;
                            getCustomerInput(c);
                            saveCustomer(c);

                            cout<<"Customer Registered Successfully!\n";
                            break;
                        }

                        case 2:
                            searchCustomer();
                            break;

                        case 3:
                            updateCustomer();
                            break;

                        case 4:
                            membershipActivation();
                            break;

                        case 5:
                            membershipUpdation();
                            break;

                        case 6:
                            cout<<"Returning to Main Menu...\n";
                            break;

                        default:
                            cout<<"Invalid Choice!\n";
                    }

                } while(subchoice!=6);

                break;

            case 2:
                cout<<"Reward Rule Configuration\n";
                break;

            case 3:
                cout<<"Purchase and Points Accrual\n";
                break;

            case 4:
                cout<<"Redemption and Adjustment\n";
                break;

            case 5:
                cout<<"Reports\n";
                break;

            case 6:
                cout<<"Exiting Program...\n";
                break;

            default:
                cout<<"Invalid Choice!\n";
        }

    } while(choice!=6);

    return 0;
}