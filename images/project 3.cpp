#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <cstdio>
#include <iomanip>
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
int getCustomerInput(Customer &c)
{
    cout<<"\nEnter Customer ID: ";
    cin >>c.cus_id;
    bool found=false;
    ifstream fin("customers.txt");
    string line;
    while (getline(fin, line))
    {
        stringstream ss(line);
        string fileID;
        getline(ss,fileID,',');
        if(stoi(fileID)==c.cus_id)
        {
            found=true;
            break;
        }
    }
        
    if(c.cus_id<0)
    {
        cout<<"\nInvalid Value!\nRegistration Cancelled!";
        return 0;
    }
    else if(c.cus_id==0)
    {
        cout<<"\nField is Mandatory!\n";
        cout<<"\nRegistration Cancelled!\n";
        return 0;
    }
    else if(found==true)
    {
        cout<<"\nDuplicate Entry is Obtained!\nRegistration Cancelled!\n";
        return 0;
    }

    cin.ignore();

    cout<<"Enter Customer Name: ";
    getline(cin, c.cus_name);
    if(c.cus_name=="")
    {
        cout<<"\nField is Mandatory!\n";
        cout<<"\nRegistration Cancelled!\n";
        return 0;
    }

    cout<<"Enter Contact Number: ";
    getline(cin, c.cus_contact);
    if(c.cus_contact=="")
    {
        c.cus_contact="NIL";
    }

    cout<<"Enter Registration Date: ";
    getline(cin, c.reg_date);
    if(c.reg_date=="")
    {
        cout<<"\nField is Mandatory!\n";
        cout<<"\nRegistration Cancelled!\n";
        return 0;
    }

    c.pur_amt = 0;
    c.points = 0;
    int a;

    cout<<"\n1. ACTIVE\n2. INACTIVE\nEnter Membership Status(1/2): ";
    cin>>a;
    if(a==1)
    {
        c.mem_status="ACTIVE";
    }
    else if(a==2)
    {
        c.mem_status="INACTIVE";
    }
    else
    {
        cout<<"\nInvalid Input!\n";
        cout<<"\nField is Mandatory!\n";
        cout<<"\nOperation is Prevented!, Registration Cancelled!\n";
        return 0;
    }
    
    int b;
    cout<<"\n1. PLATINUM\n2. GOLD\n3. SILVER\nEnter Membership Tier(1/2/3): ";
    cin>>b;
    if(b==1)
    {
        c.mem_tier="PLATINUM";
    }
    else if(b==2)
    {
        c.mem_tier="GOLD";
    }
    else if(b==3)
    {
        c.mem_tier="SILVER";
    }
    else
    {
        cout<<"\nInvalid Input!\n";
        cout<<"\nField is Mandatory!\n";
        cout<<"\nRegistration Cancelled!\n";
        return 0;
    }
    cin.ignore();

    cout<<"Enter Expiry Date: ";
    getline(cin, c.exp_date);
    if(c.exp_date=="")
    {
        cout<<"\nField is Mandatory!\n";
        cout<<"\nRegistration Cancelled!\n";
        return 0;
    }
    c.trans_date = c.reg_date;
    return 1;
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

            cout<<"Customer ID: "<<fileID<<endl;
            cout<<"Customer Name: "<<name<<endl;
            cout<<"Contact Number: "<<contact<<endl;
            cout<<"Registration Date: "<<regDate<<endl;
            cout<<"Purchase Amount: "<< purAmt << endl;
            cout<<"Points: "<<points<<endl;
            cout<<"Membership Status: "<<status<<endl;
            cout<<"Membership Tier: "<<tier<<endl;
            cout<<"Expiry Date: "<<expDate<<endl;
            cout<<"Transaction Date: "<<transDate<<endl;
            cout<<endl;
            cout<<"\nCorrect record details are displayed !\n";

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
        cout<<"\nTransaction is rejected\n";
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

    cout<<"Enter Customer ID: ";
    cin>>id;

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

            if(status=="ACTIVE"&&tier=="SILVER"&&amount>=5000)
            {
                tier="GOLD";
                cout<<"\nMembership Upgraded to GOLD!\n";
            }
            else if(status=="ACTIVE"&&tier=="GOLD"&&amount>=10000)
            {
                tier = "PLATINUM";
                cout<<"\nMembership Upgraded to PLATINUM!\n";
            }
            else
            {
                cout<<"\nMembership Tier Remains the Same!\n";
            }

            cout << "Customer ID: " << fileID << endl;
            cout << "Membership Status: " << status << endl;
            cout << "Purchase Amount: " << amount << endl;
            cout << "Membership Tier: " << tier << endl;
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
void rewardRuleConfiguration()
{
    cout << "\n===== REWARD RULE CONFIGURATION =====\n";
    cout << "Points are earned for every Rs. 100 spent:\n";
    cout << "Silver   : 10 points\n";
    cout << "Gold     : 20 points\n";
    cout << "Platinum : 30 points\n\n";

    cout << "Redemption rule:\n";
    cout << "200 points = Rs. 20 discount\n";
    cout << "Membership tiers and upgrade thresholds:\n";
    cout << "Silver to Gold     : Rs. 5,000 purchase amount\n";
    cout << "Gold to Platinum   : Rs. 10,000 purchase amount\n";
    cout<<"=================================================="<<endl;
    
}

string makeUpper(string text)
{
    for(int i=0;i<text.length();i++)
    {
        if(text[i]>='a' && text[i]<='z')
        {
            text[i]=text[i]-32;
        }
    }

    return text;
}

int silverPoints(double amount)
{
    return static_cast<int>(amount * 10 / 100);
}

int goldPoints(double amount)
{
    return static_cast<int>(amount * 20 / 100);
}

int platinumPoints(double amount)
{
    return static_cast<int>(amount * 30 / 100);
}

void writeCustomer(ofstream &out, const Customer &c)
{
    out << c.cus_id << ","
        << c.cus_name << ","
        << c.cus_contact << ","
        << c.reg_date << ","
        << c.pur_amt << ","
        << c.points << ","
        << c.mem_status << ","
        << c.mem_tier << ","
        << c.exp_date << ","
        << c.trans_date << "\n";
}
 


void purchaseAndPointsAccrual()
{
    int customerID;
    double amount;
    string transactionDate;

    cout<<"\nEnter Customer ID: ";
    cin>>customerID;

    if(customerID<=0)
    {
        cout<<"Invalid Customer ID!\n";
        return;
    }

    cout<<"Enter Purchase Amount: Rs. ";
    cin>>amount;

    if(amount<=0)
    {
        cout<<"Amount must be greater than zero.\n";
        return;
    }

    cout<<"Enter Transaction Date (YYYY-MM-DD): ";
    cin>>transactionDate;

    ifstream fin("customers.txt");

    if(!fin)
    {
        cout<<"Could not open customers.txt.\n";
        return;
    }

    ofstream fout("temp.txt");

    if(!fout)
    {
        fin.close();
        cout<<"Could not create temporary file.\n";
        return;
    }

    string line;
    bool customerFound=false;
    bool customerUpdated=false;

    while(getline(fin,line))
    {
        stringstream ss(line);

        Customer record;
        string fileID,purchaseAmount,pointBalance;

        getline(ss,fileID,',');
        getline(ss,record.cus_name,',');
        getline(ss,record.cus_contact,',');
        getline(ss,record.reg_date,',');
        getline(ss,purchaseAmount,',');
        getline(ss,pointBalance,',');
        getline(ss,record.mem_status,',');
        getline(ss,record.mem_tier,',');
        getline(ss,record.exp_date,',');
        getline(ss,record.trans_date);

        try
    {
        record.cus_id=stoi(fileID);
        record.pur_amt=stod(purchaseAmount);
        record.points=stoi(pointBalance);
    }
    catch(const exception &e)
    {
        cout<<"\nInvalid data found in customers.txt!";
        cout<<"\nError: "<<e.what()<<endl;

        fin.close();
        fout.close();
        remove("temp.txt");
        return;
    }

        if(record.cus_id==customerID)
        {
            customerFound=true;

            if(makeUpper(record.mem_status)!="ACTIVE")
            {
                cout<<"Membership is not active!\n";
                writeCustomer(fout,record);
                continue;
            }

            int earnedPoints=0;

            string tier=makeUpper(record.mem_tier);

            if(tier=="SILVER")
            {
                earnedPoints=silverPoints(amount);
            }
            else if(tier=="GOLD")
            {
                earnedPoints=goldPoints(amount);
            }
            else if(tier=="PLATINUM")
            {
                earnedPoints=platinumPoints(amount);
            }
            else
            {
                cout<<"Invalid Membership Tier!\n";
                writeCustomer(fout,record);
                continue;
            }

            record.pur_amt+=amount;
            record.points+=earnedPoints;
            record.trans_date=transactionDate;

            if(makeUpper(record.mem_tier)=="SILVER" &&
               record.pur_amt>=5000)
            {
                record.mem_tier="GOLD";
            }

            else if(makeUpper(record.mem_tier)=="GOLD" &&
                    record.pur_amt>=10000)
            {
                record.mem_tier="PLATINUM";
            }

            customerUpdated=true;

            cout<<"\nPurchase Recorded Successfully!\n";
            cout<<"Points Earned: "<<earnedPoints<<endl;
            cout<<"New Points Balance: "<<record.points<<endl;
            cout<<"Purchase Total: Rs. "<<record.pur_amt<<endl;
            cout<<"Membership Tier: "<<record.mem_tier<<endl;
            cout<<"Transaction Date: "<<record.trans_date<<endl;
        }

        writeCustomer(fout,record);
    }

    fin.close();
    fout.close();

    if(!customerFound || !customerUpdated)
    {
        remove("temp.txt");

        if(!customerFound)
            cout<<"\nCustomer Not Found!\n";

        return;
    }

    remove("customers.bak");

    if(rename("customers.txt","customers.bak")!=0)
    {
        remove("temp.txt");
        cout<<"Unable to prepare customer file for updating.\n";
        return;
    }

    if(rename("temp.txt","customers.txt")!=0)
    {
        rename("customers.bak","customers.txt");
        remove("temp.txt");

        cout<<"Update Failed! Original File Restored.\n";
        return;
    }

    remove("customers.bak");

    cout<<"\nCustomer File Updated Successfully!\n";
}
void redemptionAndAdjustment()
{
    int choice, customerID;

    cout << "\n===== REDEMPTION AND ADJUSTMENT =====\n"
         << "1. Redeem points\n"
         << "2. Adjust points\n"
         << "Choose: ";
    cin >> choice;

    if (choice != 1 && choice != 2)
    {
        cout << "Invalid choice.\n";
        return;
    }

    cout << "Enter Customer ID: ";
    cin >> customerID;

    int pointsToRedeem = 0;
    int correctedPoints = 0;
    double refundAmount = 0;
    int adjustmentChoice = 0;
    string transactionDate;

    if (choice == 1)
    {
        cout << "Enter points to redeem: ";
        cin >> pointsToRedeem;

        if (pointsToRedeem <= 0)
        {
            cout << "Points must be greater than zero.\n";
            return;
        }
    }
    else
    {
        cout << "\n1. Correct points balance\n"
             << "2. Record purchase refund\n"
             << "Choose adjustment type: ";
        cin >> adjustmentChoice;

        if (adjustmentChoice == 1)
        {
            cout << "Enter the correct points balance: ";
            cin >> correctedPoints;

            if (correctedPoints < 0)
            {
                cout << "Points cannot be negative.\n";
                return;
            }
        }
        else if (adjustmentChoice == 2)
        {
            cout << "Enter refunded purchase amount: Rs. ";
            cin >> refundAmount;

            if (refundAmount <= 0)
            {
                cout << "Refund amount must be greater than zero.\n";
                return;
            }
        }
        else
        {
            cout << "Invalid adjustment type.\n";
            return;
        }
    }

    cout << "Enter transaction date (YYYY-MM-DD): ";
    cin >> transactionDate;

    ifstream fin("customers.txt");
    if (!fin)
    {
        cout << "Could not open customers.txt.\n";
        return;
    }

    ofstream fout("temp.txt");
    if (!fout)
    {
        cout << "Could not create temp.txt.\n";
        return;
    }

    string line;
    bool customerFound = false;
    bool changeMade = false;
    int pointsChanged = 0;
    double discount = 0;
    string ledgerType;
    string reason;

    while (getline(fin, line))
    {
        stringstream ss(line);
        Customer record;
        string idText, purchaseText, pointsText;

        getline(ss, idText, ',');
        record.cus_id = stoi(idText);
        getline(ss, record.cus_name, ',');
        getline(ss, record.cus_contact, ',');
        getline(ss, record.reg_date, ',');
        getline(ss, purchaseText, ',');
        getline(ss, pointsText, ',');
        getline(ss, record.mem_status, ',');
        getline(ss, record.mem_tier, ',');
        getline(ss, record.exp_date, ',');
        getline(ss, record.trans_date);

        record.pur_amt = stod(purchaseText);
        record.points = stoi(pointsText);

        if (record.cus_id == customerID)
        {
            customerFound = true;

            if (choice == 1)
            {
                if (makeUpper(record.mem_status) != "ACTIVE")
                {
                    cout << "Membership is not active; redemption denied.\n";
                }
                else if (pointsToRedeem > record.points)
                {
                    cout << "Not enough points.\nCurrent balance: "
                         << record.points << "\n";
                }
                else
                {
                    record.points -= pointsToRedeem;
                    pointsChanged = -pointsToRedeem;
                    discount = pointsToRedeem * 20.0 / 200.0;
                    ledgerType = "REDEMPTION";
                    reason = "Reward redemption";
                    record.trans_date = transactionDate;
                    changeMade = true;
                }
            }
            else if (adjustmentChoice == 1)
            {
                pointsChanged = correctedPoints - record.points;
                record.points = correctedPoints;
                ledgerType = "CORRECTION";
                reason = "Corrected points balance";
                record.trans_date = transactionDate;
                changeMade = true;
            }
            else
            {
                int pointsPer100 = 0;
                string tier = makeUpper(record.mem_tier);

                if (tier == "SILVER")
                    pointsPer100 = 10;
                else if (tier == "GOLD")
                    pointsPer100 = 20;
                else if (tier == "PLATINUM")
                    pointsPer100 = 30;

                if (pointsPer100 == 0)
                {
                    cout << "Unknown membership tier; refund not recorded.\n";
                }
                else if (refundAmount > record.pur_amt)
                {
                    cout << "Refund exceeds the customer's purchase total.\n";
                }
                else
                {
                    int pointsToRemove =
                        static_cast<int>(refundAmount * pointsPer100 / 100);

                    if (pointsToRemove > record.points)
                    {
                        cout << "Refund would make the points balance negative; "
                             << "adjustment denied.\n";
                    }
                    else
                    {
                        record.pur_amt -= refundAmount;
                        record.points -= pointsToRemove;
                        pointsChanged = -pointsToRemove;
                        ledgerType = "REFUND";
                        reason = "Points removed for purchase refund";
                        record.trans_date = transactionDate;
                        changeMade = true;
                    }
                }
            }
        }

        
        fout << record.cus_id << ","
             << record.cus_name << ","
             << record.cus_contact << ","
             << record.reg_date << ","
             << record.pur_amt << ","
             << record.points << ","
             << record.mem_status << ","
             << record.mem_tier << ","
             << record.exp_date << ","
             << record.trans_date << "\n";
    }

    fin.close();
    fout.close();

    if (!customerFound)
    {
        remove("temp.txt");
        cout << "Customer not found.\n";
        return;
    }

    if (!changeMade)
    {
        remove("temp.txt");
        return;
    }

    remove("customers.bak");

    if (rename("customers.txt", "customers.bak") != 0)
    {
        remove("temp.txt");
        cout << "Could not prepare customers.txt for updating.\n";
        return;
    }

    if (rename("temp.txt", "customers.txt") != 0)
    {
        rename("customers.bak", "customers.txt");
        cout << "Could not replace customers.txt; original file restored.\n";
        return;
    }

    remove("customers.bak");

    ofstream ledger("points_ledger.txt", ios::app);
    ledger << customerID << ","
           << ledgerType << ","
           << pointsChanged << ","
           << reason << ","
           << transactionDate << "\n";
    ledger.close();

    if (choice == 1)
    {
        ofstream redemptions("redemptions.txt", ios::app);
        redemptions << customerID << ","
                    << pointsToRedeem << ","
                    << discount << ","
                    << transactionDate << "\n";
        redemptions.close();

        cout << "Redemption successful. Discount: Rs. "
             << discount << "\n";
    }
    else if (adjustmentChoice == 1)
    {
        cout << "Points correction recorded.\n";
    }
    else
    {
        cout << "Refund adjustment recorded.\n";
    }

    cout << "Updated points balance saved.\n";
}


int tierPriority(string tier)
{
    tier=makeUpper(tier);

    if(tier=="PLATINUM")
        return 3;
    else if(tier=="GOLD")
        return 2;
    else if(tier=="SILVER")
        return 1;

    return 0;
}

bool higherRanked(Customer a, Customer b)
{
    if(a.pur_amt!=b.pur_amt)
        return a.pur_amt>b.pur_amt;

    if(a.points!=b.points)
        return a.points>b.points;

    return tierPriority(a.mem_tier)>
           tierPriority(b.mem_tier);
}

void printReportHeader()
{
    cout<<left
        <<setw(10)<<"ID"
        <<setw(20)<<"NAME"
        <<setw(16)<<"CONTACT"
        <<setw(14)<<"PURCHASE"
        <<setw(10)<<"POINTS"
        <<setw(14)<<"STATUS"
        <<setw(14)<<"TIER"
        <<setw(14)<<"EXPIRY DATE"<<endl;

    cout<<string(112,'-')<<endl;
}

void printReportRow(Customer c)
{
    cout<<left
        <<setw(10)<<c.cus_id
        <<setw(20)<<c.cus_name
        <<setw(16)<<c.cus_contact
        <<setw(14)<<fixed<<setprecision(2)<<c.pur_amt
        <<setw(10)<<c.points
        <<setw(14)<<c.mem_status
        <<setw(14)<<c.mem_tier
        <<setw(14)<<c.exp_date<<endl;
}

void displayTierReport(string requiredTier)
{
    ifstream fin("customers.txt");
    string line;
    bool found=false;

    cout<<"\n========== "<<requiredTier
        <<" MEMBERS ==========\n";

    printReportHeader();

    while(getline(fin,line))
    {
        stringstream ss(line);
        Customer c;

        string fileID,purAmt,points;

        getline(ss,fileID,',');
        getline(ss,c.cus_name,',');
        getline(ss,c.cus_contact,',');
        getline(ss,c.reg_date,',');
        getline(ss,purAmt,',');
        getline(ss,points,',');
        getline(ss,c.mem_status,',');
        getline(ss,c.mem_tier,',');
        getline(ss,c.exp_date,',');
        getline(ss,c.trans_date);

        c.cus_id=stoi(fileID);
        c.pur_amt=stod(purAmt);
        c.points=stoi(points);

        if(makeUpper(c.mem_tier)==requiredTier)
        {
            printReportRow(c);
            found=true;
        }
    }

    if(!found)
        cout<<"No "<<requiredTier<<" members found!\n";

    fin.close();
}

void displayStatusReport(string requiredStatus)
{
    ifstream fin("customers.txt");
    string line;
    bool found=false;

    cout<<"\n========== "<<requiredStatus
        <<" CUSTOMERS ==========\n";

    printReportHeader();

    while(getline(fin,line))
    {
        stringstream ss(line);
        Customer c;

        string fileID,purAmt,points;

        getline(ss,fileID,',');
        getline(ss,c.cus_name,',');
        getline(ss,c.cus_contact,',');
        getline(ss,c.reg_date,',');
        getline(ss,purAmt,',');
        getline(ss,points,',');
        getline(ss,c.mem_status,',');
        getline(ss,c.mem_tier,',');
        getline(ss,c.exp_date,',');
        getline(ss,c.trans_date);

        c.cus_id=stoi(fileID);
        c.pur_amt=stod(purAmt);
        c.points=stoi(points);

        if(makeUpper(c.mem_status)==requiredStatus)
        {
            printReportRow(c);
            found=true;
        }
    }

    if(!found)
        cout<<"No "<<requiredStatus<<" customers found!\n";

    fin.close();
}

void displayTopCustomers()
{
    ifstream fin("customers.txt");

    if(!fin)
    {
        cout<<"Unable to open customers.txt!\n";
        return;
    }

    Customer top[3];
    int count=0;
    string line;

    while(getline(fin,line))
    {
        stringstream ss(line);
        Customer c;

        string fileID,purAmt,points;

        getline(ss,fileID,',');
        getline(ss,c.cus_name,',');
        getline(ss,c.cus_contact,',');
        getline(ss,c.reg_date,',');
        getline(ss,purAmt,',');
        getline(ss,points,',');
        getline(ss,c.mem_status,',');
        getline(ss,c.mem_tier,',');
        getline(ss,c.exp_date,',');
        getline(ss,c.trans_date);

        c.cus_id=stoi(fileID);
        c.pur_amt=stod(purAmt);
        c.points=stoi(points);

        int pos=0;

        while(pos<count && !higherRanked(c,top[pos]))
        {
            pos++;
        }

        if(pos<3)
        {
            int last=(count<3)?count:2;

            for(int i=last;i>pos;i--)
            {
                top[i]=top[i-1];
            }

            top[pos]=c;

            if(count<3)
                count++;
        }
    }

    fin.close();

    cout<<"\n========== TOP 3 CUSTOMERS ==========\n";

    if(count==0)
    {
        cout<<"No customer records found!\n";
        return;
    }

    cout<<"\n";

    cout<<left
        <<setw(10)<<"RANK";

    printReportHeader();

    for(int i=0;i<count;i++)
    {
        cout<<left<<setw(10)<<i+1;
        printReportRow(top[i]);
    }
}

void report()
{
    int choice;

    do
    {
        cout<<"\n========== REPORT MENU ==========\n";
        cout<<"1. Tier-wise Membership Report\n";
        cout<<"2. Top 3 Customers Report\n";
        cout<<"3. Active and Inactive Customers\n";
        cout<<"4. Back to Main Menu\n";
        cout<<"=================================\n";

        cout<<"Enter your choice: ";
        cin>>choice;

        switch(choice)
        {
            case 1:
                displayTierReport("SILVER");
                displayTierReport("GOLD");
                displayTierReport("PLATINUM");
                break;

            case 2:
                displayTopCustomers();
                break;

            case 3:
                displayStatusReport("ACTIVE");
                displayStatusReport("INACTIVE");
                break;

            case 4:
                cout<<"\nReturning to Main Menu...\n";
                break;

            default:
                cout<<"\nInvalid Choice!\n";
        }

    }while(choice!=4);
}


int main()
{
    int choice,subchoice;

    do
    {
        cout<<"\n========== MAIN MENU ==========\n";
        cout<<"1. Customer and Membership Management\n";
        cout<<"2. Reward Rule Configuration\n";
        cout<<"3. Purchase and Points Accrual\n";
        cout<<"4. Redemption and Adjustment\n";
        cout<<"5. Report\n";
        cout<<"6. Exit\n";
        cout<<"================================"<<endl;
        cout<<endl;

        cout<<"\nEnter your Choice: ";
        cin>>choice;

        switch(choice)
        {
            case 1:
                do
                {
                    cout<<"\n=====CUSTOMER AND MEMBERSHIP MANAGEMENT=====\n";
                    cout<<"1. Customer Registration\n";
                    cout<<"2. Customer Search\n";
                    cout<<"3. Customer Update\n";
                    cout<<"4. Membership Activation\n";
                    cout<<"5. Membership Updation\n";
                    cout<<"6. Back to Main Menu\n";
                    cout<<"============================================="<<endl;

                    cout<<"Enter your choice: ";
                    cin>>subchoice;

                    switch(subchoice)
                    {
                        case 1:
                        {
                            Customer c;

                            int ans=getCustomerInput(c);
                            if(ans==1)
                            {
                                saveCustomer(c);
                                cout<<"Customer Registered Successfully!\n";
                                break;
                            }
                            else
                            {
                                break;
                            }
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
                            
                            break;

                        default:
                            cout << "Invalid Choice!\n";
                    }
                } while(subchoice!=6);

                break;

            case 2:
                rewardRuleConfiguration();
                break;

            case 3:
                purchaseAndPointsAccrual();
                break;

            case 4:
                redemptionAndAdjustment();
                break;

            case 5:
                report();
                break;

            case 6:
                cout << "Exiting Program...\n";
                break;

            default:
                cout << "Invalid Choice!\n";
        }
    } while(choice!=6);

    return 0;
}