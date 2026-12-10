#include "OfficerAssignment.h"
#include <sstream>
OfficerAssignment::OfficerAssignment() : BaseClass(), reportId(0), advisoryId(0), visitDate(""), outcome("Pending"), totalFee(0), paidAmt(0) {}
OfficerAssignment::OfficerAssignment(int id, const string& officer, int rId, int aId, const string& date, double fee, const string& st)
    : BaseClass(id, officer, st), reportId(rId), advisoryId(aId), visitDate(date), outcome("Pending"), totalFee(fee), paidAmt(0) {
    if (rId <= 0 || aId <= 0 || date.empty()) throw invalid_argument("Mandatory assignment fields missing.");
    if (fee < 0.0) throw out_of_range("Fee cannot be negative.");
}
OfficerAssignment::OfficerAssignment(const OfficerAssignment& o)
    : BaseClass(o), reportId(o.reportId), advisoryId(o.advisoryId), visitDate(o.visitDate), outcome(o.outcome), totalFee(o.totalFee), paidAmt(o.paidAmt) {}
OfficerAssignment::~OfficerAssignment() {}
void OfficerAssignment::recordFollowUp(const string& out, const string& newSt) {
    if (status == "Cancelled" || (status == "Completed" && newSt == "Assigned")) throw logic_error("Invalid status transition.");
    if (newSt != "Assigned" && newSt != "InProgress" && newSt != "Completed" && newSt != "Overdue") throw invalid_argument("Bad status.");
    if (out.empty()) throw invalid_argument("Outcome required.");
    outcome = out; status = newSt;
}
void OfficerAssignment::recordPayment(double amt) {
    if (status == "Cancelled" || amt <= 0.0 || paidAmt + amt > totalFee) throw out_of_range("Invalid payment amount.");
    paidAmt += amt;
}
void OfficerAssignment::cancel() {
    if (status == "Completed" || status == "Cancelled") throw logic_error("Cannot cancel this assignment.");
    status = "Cancelled"; outcome = "Cancelled"; paidAmt = 0.0;
}
void OfficerAssignment::display() const {
    cout << "[Assign " << id << "] Officer:" << name << " | R:" << reportId << " A:" << advisoryId << " | " << visitDate
         << " | " << status << " (" << outcome << ") | Fee:" << totalFee << " Paid:" << paidAmt << " Due:" << getDue() << endl;
}
void OfficerAssignment::saveText(ofstream& out) const {
    out << id << "|" << name << "|" << reportId << "|" << advisoryId << "|" << visitDate << "|" << outcome << "|" << totalFee << "|" << paidAmt << "|" << status << "\n";
}
void OfficerAssignment::loadText(ifstream& in) {
    string line, tok; getline(in, line); stringstream ss(line);
    getline(ss, tok, '|'); id = stoi(tok); getline(ss, name, '|'); getline(ss, tok, '|'); reportId = stoi(tok);
    getline(ss, tok, '|'); advisoryId = stoi(tok); getline(ss, visitDate, '|'); getline(ss, outcome, '|');
    getline(ss, tok, '|'); totalFee = stod(tok); getline(ss, tok, '|'); paidAmt = stod(tok); getline(ss, status);
}
void OfficerAssignment::saveBin(ofstream& out) const {
    out.write((char*)&id, sizeof(id)); writeStrBin(out, name); out.write((char*)&reportId, sizeof(reportId));
    out.write((char*)&advisoryId, sizeof(advisoryId)); writeStrBin(out, visitDate); writeStrBin(out, outcome);
    out.write((char*)&totalFee, sizeof(totalFee)); out.write((char*)&paidAmt, sizeof(paidAmt)); writeStrBin(out, status);
}
void OfficerAssignment::loadBin(ifstream& in) {
    in.read((char*)&id, sizeof(id)); name = readStrBin(in); in.read((char*)&reportId, sizeof(reportId));
    in.read((char*)&advisoryId, sizeof(advisoryId)); visitDate = readStrBin(in); outcome = readStrBin(in);
    in.read((char*)&totalFee, sizeof(totalFee)); in.read((char*)&paidAmt, sizeof(paidAmt)); status = readStrBin(in);
}
