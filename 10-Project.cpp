
#include <iostream>
#include <vector>
#include <map>
#include <queue>
#include <algorithm>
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
        cout << id << " " << name << " "
             << crop << " " << location << endl;
    }
};

// DISEASE
struct Disease
{
    int id;
    string crop, symptom, severity;
};

// OBSERVATION
struct Observation
{
    int id, farmerId;
    string date, status;
};

// ADVISORY
struct Advisory
{
    int id;
    string advice;
};

// OFFICER
struct Officer
{
    int id;
    string name;
};

vector<Farmer> farmers;
vector<Disease> diseases;
vector<Observation> reports;
vector<Advisory> advice;
vector<Officer> officers;

// ADD FARMER
void addFarmer()
{
    Farmer f;
    f.add();
    farmers.push_back(f);
    cout << "Farmer added!\n";
}

// DISPLAY FARMER
void displayFarmer()
{
    for (int i = 0; i < farmers.size(); i++)
        farmers[i].display();
}
