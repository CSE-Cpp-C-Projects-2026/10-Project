#include "OfficerAssignment.h"
OfficerAssignment::OfficerAssignment(int id, const string& officer, int rId, int aId, const string& date, double fee, const string& st)
    : BaseClass(id, officer, st), reportId(rId), advisoryId(aId), visitDate(date), outcome("Pending"), totalFee(fee), paidAmt(0.0) {
    if (officer.empty() || rId <= 0 || aId <= 0 || date.empty()) throw invalid_argument("Officer, report ID, advisory ID, and visit date are required.");
    if (fee < 0.0) throw out_of_range("Fee cannot be negative.");
}
void OfficerAssignment::recordFollowUp(const string& out, const string& newSt) {
    if (status == "Cancelled") throw logic_error("Cannot update a Cancelled assignment.");
    if (out.empty() || newSt.empty()) throw invalid_argument("Outcome and status required.");
    outcome = out; status = newSt;
}
void OfficerAssignment::recordPayment(double amt) {
    if (status == "Cancelled") throw logic_error("Cannot record payment on Cancelled assignment.");
    if (amt <= 0.0) throw out_of_range("Payment amount must be positive.");
    if (paidAmt + amt > totalFee + 1e-6) throw overflow_error("Payment exceeds total fee.");
    paidAmt += amt;
}
void OfficerAssignment::cancel() {
    if (paidAmt > 0.0) throw logic_error("Cannot cancel assignment with recorded payments.");
    status = outcome = "Cancelled";
}
void OfficerAssignment::display() const {
    cout << "[Assignment " << id << "] Officer:" << name << " | R:" << reportId << " A:" << advisoryId << " | Date:" << visitDate
         << " | Fee:" << totalFee << " Paid:" << paidAmt << " Due:" << getDue() << " | Out:" << outcome << " | " << status << endl;
}
void OfficerAssignment::saveText(ofstream& out) const {
    out << id << "|" << name << "|" << reportId << "|" << advisoryId << "|" << visitDate << "|" << outcome << "|" << totalFee << "|" << paidAmt << "|" << status << "\n";
}
void OfficerAssignment::loadText(ifstream& in) {
    stringstream ss; if (!openLine(in, ss)) return;
    id = nextInt(ss); name = nextStr(ss); reportId = nextInt(ss); advisoryId = nextInt(ss);
    visitDate = nextStr(ss); outcome = nextStr(ss); totalFee = nextDbl(ss); paidAmt = nextDbl(ss); status = nextStr(ss, '\n');
}
void OfficerAssignment::saveBin(ofstream& out) const {
    writeBin(out, id); writeStrBin(out, name); writeBin(out, reportId); writeBin(out, advisoryId);
    writeStrBin(out, visitDate); writeStrBin(out, outcome); writeBin(out, totalFee); writeBin(out, paidAmt); writeStrBin(out, status);
}
void OfficerAssignment::loadBin(ifstream& in) {
    readBin(in, id); name = readStrBin(in); readBin(in, reportId); readBin(in, advisoryId);
    visitDate = readStrBin(in); outcome = readStrBin(in); readBin(in, totalFee); readBin(in, paidAmt); status = readStrBin(in);
}
