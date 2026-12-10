#include "AdvisoryCatalogue.h"
AdvisoryCatalogue::AdvisoryCatalogue(int id, const string& title, int dId, const string& guide, const string& ref, double cost, const string& st)
    : BaseClass(id, title, st), diseaseId(dId), guidance(guide), referral(ref), costPerAcre(cost) {
    if (title.empty() || dId <= 0 || guide.empty() || ref.empty()) throw invalid_argument("Title, disease ID, guidance, and referral are required.");
    if (cost < 0.0) throw out_of_range("Cost per acre cannot be negative.");
}
double AdvisoryCatalogue::calcEstimate(double acres) const {
    if (acres <= 0.0) throw out_of_range("Acres must be positive.");
    return acres * costPerAcre;
}
double AdvisoryCatalogue::calcEstimate(double acres, double subsidyPct) const {
    if (subsidyPct < 0.0 || subsidyPct > 100.0) throw out_of_range("Subsidy must be 0 to 100.");
    double total = calcEstimate(acres);
    return total - (total * subsidyPct / 100.0);
}
void AdvisoryCatalogue::display() const {
    cout << "[Advisory " << id << "] " << name << " | D:" << diseaseId << " | Cost:" << costPerAcre << "/ac | Ref:" << referral << " | Guide:" << guidance << " | " << status << endl;
}
void AdvisoryCatalogue::saveText(ofstream& out) const {
    out << id << "|" << name << "|" << diseaseId << "|" << guidance << "|" << referral << "|" << costPerAcre << "|" << status << "\n";
}
void AdvisoryCatalogue::loadText(ifstream& in) {
    stringstream ss; if (!openLine(in, ss)) return;
    id = nextInt(ss); name = nextStr(ss); diseaseId = nextInt(ss); guidance = nextStr(ss);
    referral = nextStr(ss); costPerAcre = nextDbl(ss); status = nextStr(ss, '\n');
}
void AdvisoryCatalogue::saveBin(ofstream& out) const {
    writeBin(out, id); writeStrBin(out, name); writeBin(out, diseaseId); writeStrBin(out, guidance);
    writeStrBin(out, referral); writeBin(out, costPerAcre); writeStrBin(out, status);
}
void AdvisoryCatalogue::loadBin(ifstream& in) {
    readBin(in, id); name = readStrBin(in); readBin(in, diseaseId); guidance = readStrBin(in);
    referral = readStrBin(in); readBin(in, costPerAcre); status = readStrBin(in);
}
