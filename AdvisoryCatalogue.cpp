#include "AdvisoryCatalogue.h"
#include <sstream>

AdvisoryCatalogue::AdvisoryCatalogue() : BaseClass(), diseaseId(0), guidance(""), referral(""), costPerAcre(0.0) {}

AdvisoryCatalogue::AdvisoryCatalogue(int id, const string& title, int dId, const string& guide,
                                     const string& ref, double cost, const string& st)
    : BaseClass(id, title, st), diseaseId(dId), guidance(guide), referral(ref), costPerAcre(cost) {
    if (title.empty() || dId <= 0 || guide.empty() || ref.empty()) {
        throw invalid_argument("Title, disease ID, guidance, and referral are required.");
    }
    if (cost < 0.0) {
        throw out_of_range("Cost per acre cannot be negative.");
    }
}

AdvisoryCatalogue::AdvisoryCatalogue(const AdvisoryCatalogue& o)
    : BaseClass(o), diseaseId(o.diseaseId), guidance(o.guidance), referral(o.referral), costPerAcre(o.costPerAcre) {}

AdvisoryCatalogue::~AdvisoryCatalogue() {}

double AdvisoryCatalogue::calcEstimate(double acres) const {
    if (acres <= 0.0) throw out_of_range("Acres must be positive.");
    return acres * costPerAcre;
}

double AdvisoryCatalogue::calcEstimate(double acres, double subsidyPct) const {
    if (acres <= 0.0) throw out_of_range("Acres must be positive.");
    if (subsidyPct < 0.0 || subsidyPct > 100.0) throw out_of_range("Subsidy must be 0 to 100.");
    double total = acres * costPerAcre;
    return total - (total * subsidyPct / 100.0);
}

void AdvisoryCatalogue::display() const {
    cout << "[Advisory " << id << "] " << name << " | D:" << diseaseId
         << " | Cost:" << costPerAcre << "/ac | Ref:" << referral
         << " | Guide:" << guidance << " | " << status << endl;
}

void AdvisoryCatalogue::saveText(ofstream& out) const {
    out << id << "|" << name << "|" << diseaseId << "|" << guidance << "|"
        << referral << "|" << costPerAcre << "|" << status << "\n";
}

void AdvisoryCatalogue::loadText(ifstream& in) {
    string line, tok;
    if (!getline(in, line) || line.empty()) return;
    stringstream ss(line);
    getline(ss, tok, '|'); id = stoi(tok);
    getline(ss, name, '|');
    getline(ss, tok, '|'); diseaseId = stoi(tok);
    getline(ss, guidance, '|');
    getline(ss, referral, '|');
    getline(ss, tok, '|'); costPerAcre = stod(tok);
    getline(ss, status);
}

void AdvisoryCatalogue::saveBin(ofstream& out) const {
    out.write((char*)&id, sizeof(id));
    writeStrBin(out, name);
    out.write((char*)&diseaseId, sizeof(diseaseId));
    writeStrBin(out, guidance);
    writeStrBin(out, referral);
    out.write((char*)&costPerAcre, sizeof(costPerAcre));
    writeStrBin(out, status);
}

void AdvisoryCatalogue::loadBin(ifstream& in) {
    in.read((char*)&id, sizeof(id));
    name = readStrBin(in);
    in.read((char*)&diseaseId, sizeof(diseaseId));
    guidance = readStrBin(in);
    referral = readStrBin(in);
    in.read((char*)&costPerAcre, sizeof(costPerAcre));
    status = readStrBin(in);
}
