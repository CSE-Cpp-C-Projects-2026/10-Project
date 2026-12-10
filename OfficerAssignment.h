#pragma once
#include "BaseClass.h"
class OfficerAssignment : public BaseClass {
    int reportId, advisoryId;
    string visitDate, outcome;
    double totalFee, paidAmt;
public:
    OfficerAssignment() : BaseClass(), reportId(0), advisoryId(0), outcome("Pending"), totalFee(0.0), paidAmt(0.0) {}
    OfficerAssignment(int id, const string& officer, int rId, int aId, const string& date, double fee, const string& st = "Assigned");
    OfficerAssignment(const OfficerAssignment& o) : BaseClass(o), reportId(o.reportId), advisoryId(o.advisoryId), visitDate(o.visitDate), outcome(o.outcome), totalFee(o.totalFee), paidAmt(o.paidAmt) {}
    ~OfficerAssignment() override {}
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
