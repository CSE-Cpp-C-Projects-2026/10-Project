#ifndef FARMER_H
#define FARMER_H
#include "BaseClass.h"

struct FarmerMeta {
    char soil[20];
    int irrCode;
};

class Farmer : public BaseClass {
private:
    string location;
    string crop;
    string contact;
    double acreage;
    FarmerMeta meta;

public:
    Farmer();
    Farmer(int id, const string& name, const string& loc, const string& crop,
           double ac, const string& cnt, const string& st = "Active");
    Farmer(const Farmer& o);
    ~Farmer() override;

    string getLocation() const { return location; }
    string getCrop() const { return crop; }
    string getContact() const { return contact; }
    double getAcreage() const { return acreage; }
    string getType() const override { return "Farmer"; }

    void setLocation(const string& l);
    void setAcreage(double a);

    bool operator<(const Farmer& other) const { return id < other.id; }

    void display() const override;
    void saveText(ofstream& out) const;
    void loadText(ifstream& in);
    void saveBin(ofstream& out) const;
    void loadBin(ifstream& in);

    friend ostream& operator<<(ostream& os, const Farmer& f);
    friend void auditFarmer(const Farmer& f);
};
#endif
