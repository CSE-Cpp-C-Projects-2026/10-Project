#ifndef ADVISORYCATALOGUE_H
#define ADVISORYCATALOGUE_H
#include "BaseClass.h"

class AdvisoryCatalogue : public BaseClass {
private:
    int diseaseId;
    string guidance;
    string referral;
    double costPerAcre;

public:
    AdvisoryCatalogue();
    AdvisoryCatalogue(int id, const string& title, int dId, const string& guide,
                      const string& ref, double cost, const string& st = "Active");
    AdvisoryCatalogue(const AdvisoryCatalogue& o);
    ~AdvisoryCatalogue() override;

    int getDiseaseId() const { return diseaseId; }
    string getGuidance() const { return guidance; }
    string getReferral() const { return referral; }
    double getCostPerAcre() const { return costPerAcre; }
    string getType() const override { return "AdvisoryCatalogue"; }

    double calcEstimate(double acres) const;
    double calcEstimate(double acres, double subsidyPct) const;

    void display() const override;
    void saveText(ofstream& out) const;
    void loadText(ifstream& in);
    void saveBin(ofstream& out) const;
    void loadBin(ifstream& in);
};
#endif
