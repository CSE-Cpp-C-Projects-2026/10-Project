
#include <iostream>
#include <vector>
#include <string>
using namespace std;
class Farmer
{
public:
    int id;
    string name, crop, location;
    void add()
    {
        cout << "Enter ID, Name, Crop, Location: ";
        cin >> id >> name >> crop >> location;
    }
    void display()
    {
        cout << "\nID: " << id;
        cout << "\nName: " << name;
        cout << "\nCrop: " << crop;
        cout << "\nLocation: " << location << endl;
    }
};
class Disease
{
public:
    int id;
    string crop, symptom, severity;
    void add()
    {
        cout << "Enter ID, Crop, Symptom, Severity: ";
        cin >> id >> crop >> symptom >> severity;
    }
    void display()
    {
        cout << "\nID: " << id;
        cout << "\nCrop: " << crop;
        cout << "\nSymptom: " << symptom;
        cout << "\nSeverity: " << severity << endl;
    }
};
int main()
{
    vector<Farmer> f;
    vector<Disease> d;
    int choice;
    do
    {
        cout << "\n1.Add Farmer";
        cout << "\n2.Display Farmer";
        cout << "\n3.Add Disease";
        cout << "\n4.Display Disease";
        cout << "\n5.Exit";
        cout << "\nEnter choice: ";
        cin >> choice;
        if (choice == 1)
        {
            Farmer a;
            a.add();
            f.push_back(a);
        }
        else if (choice == 2)
        {
            for (int i = 0; i < f.size(); i++)
                f[i].display();
        }
        else if (choice == 3)
        {
            Disease a;
            a.add();
            d.push_back(a);
        }
        else if (choice == 4)
        {
            for (int i = 0; i < d.size(); i++)
                d[i].display();
        }
        else if (choice == 5)
            cout << "Thank you!";
        else
            cout << "Invalid choice!"; 
    } while (choice != 5);
    return 0;
}
