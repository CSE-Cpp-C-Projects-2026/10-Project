#ifndef OFFICERASSIGNMENT_H
#define OFFICERASSIGNMENT_H
#include "BaseClass.h"

class OfficerAssignment : public BaseClass {
private:
    int reportId;
    int advisoryId;
    string visitDate;
    string outcome;
    double totalFee;
    double paidAmt;

public:
    OfficerAssignment();
    OfficerAssignment(int id, const string& officer, int rId, int aId,
                      const string& date, double fee, const string& st = "Assigned");
    OfficerAssignment(const OfficerAssignment& o);
    ~OfficerAssignment() override;

    int getReportId() const { return reportId; }
    int getAdvisoryId() const { return advisoryId; }
    string getVisitDate() const { return visitDate; }
    string getOutcome() const { return outcome; }
    double getTotalFee() const { return totalFee; }
    double getPaidAmt() const { return paidAmt; }
    double getDue() const { return totalFee - paidAmt; }
    string getType() const override { return "OfficerAssignment"; }

    void recordFollowUp(const string& out, const string& newSt);
    void recordPayment(double amt);
    void cancel();

    void display() const override;
    void saveText(ofstream& out) const;
    void loadText(ifstream& in);
    void saveBin(ofstream& out) const;
    void loadBin(ifstream& in);
};
#endif
