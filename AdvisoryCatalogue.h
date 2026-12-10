#pragma once
#include "BaseClass.h"
class AdvisoryCatalogue : public BaseClass {
    int diseaseId;
    string guidance, referral;
    double costPerAcre;
public:
    AdvisoryCatalogue() : BaseClass(), diseaseId(0), costPerAcre(0.0) {}
    AdvisoryCatalogue(int id, const string& title, int dId, const string& guide, const string& ref, double cost, const string& st = "Active");
    AdvisoryCatalogue(const AdvisoryCatalogue& o) : BaseClass(o), diseaseId(o.diseaseId), guidance(o.guidance), referral(o.referral), costPerAcre(o.costPerAcre) {}
    ~AdvisoryCatalogue() override {}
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
