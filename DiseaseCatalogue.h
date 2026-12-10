#pragma once
#include "BaseClass.h"
class DiseaseCatalogue : public BaseClass {
private:
    string crop, symptoms, severity;
public:
    DiseaseCatalogue();
    DiseaseCatalogue(int id, const string& name, const string& crop, const string& sym, const string& sev, const string& st = "Active");
    DiseaseCatalogue(const DiseaseCatalogue& o);
    ~DiseaseCatalogue() override;
    string getCrop() const { return crop; }
    string getSymptoms() const { return symptoms; }
    string getSeverity() const { return severity; }
    string getType() const override { return "DiseaseCatalogue"; }
    void setSeverity(const string& s);
    void display() const override;
    void saveText(ofstream& out) const;
    void loadText(ifstream& in);
    void saveBin(ofstream& out) const;
    void loadBin(ifstream& in);
};
