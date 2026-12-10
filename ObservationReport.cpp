#include "ObservationReport.h"
#include <sstream>
ObservationReport::ObservationReport() : BaseClass(), farmerId(0), diseaseId(0), date(""), stage(""), symptoms(""), notes("None"), affectedArea(0) {}
ObservationReport::ObservationReport(int id, int fId, int dId, const string& dt, const string& stg, double area, double maxAc, const string& sym, const string& n, const string& st)
    : BaseClass(id, "Rep_" + to_string(id), st), farmerId(fId), diseaseId(dId), date(dt), stage(stg), symptoms(sym), notes(n.empty() ? "None" : n), affectedArea(area) {
    if (fId <= 0 || dId <= 0 || dt.empty() || stg.empty() || sym.empty()) throw invalid_argument("Mandatory observation fields missing.");
    if (area <= 0.0) throw out_of_range("Affected area must be > 0.");
    if (area > maxAc) throw overflow_error("Affected area exceeds farm acreage capacity.");
}
ObservationReport::ObservationReport(const ObservationReport& o)
    : BaseClass(o), farmerId(o.farmerId), diseaseId(o.diseaseId), date(o.date), stage(o.stage), symptoms(o.symptoms), notes(o.notes), affectedArea(o.affectedArea) {}
ObservationReport::~ObservationReport() {}
void ObservationReport::updateStatus(const string& newSt) {
    if (status == "Closed" && newSt != "Closed") throw logic_error("Cannot reopen a Closed report.");
    if (newSt != "Reported" && newSt != "AdvisoryIssued" && newSt != "Closed" && newSt != "Cancelled") throw invalid_argument("Invalid report status.");
    status = newSt;
}
void ObservationReport::display() const {
    cout << "[Report " << id << "] F:" << farmerId << " D:" << diseaseId << " | " << date << " | " << stage << " | " << affectedArea << "ac | " << symptoms << " | Note:" << notes << " | " << status << endl;
}
void ObservationReport::saveText(ofstream& out) const {
    out << id << "|" << farmerId << "|" << diseaseId << "|" << date << "|" << stage << "|" << affectedArea << "|" << symptoms << "|" << notes << "|" << status << "\n";
}
void ObservationReport::loadText(ifstream& in) {
    string line, tok;
    if (!getline(in, line) || line.empty()) return;
    stringstream ss(line);
    getline(ss, tok, '|'); id = stoi(tok); name = "Rep_" + tok;
    getline(ss, tok, '|'); farmerId = stoi(tok);
    getline(ss, tok, '|'); diseaseId = stoi(tok);
    getline(ss, date, '|');
    getline(ss, stage, '|');
    getline(ss, tok, '|'); affectedArea = stod(tok);
    getline(ss, symptoms, '|');
    getline(ss, notes, '|');
    getline(ss, status);
}
void ObservationReport::saveBin(ofstream& out) const {
    out.write((char*)&id, sizeof(id));
    out.write((char*)&farmerId, sizeof(farmerId));
    out.write((char*)&diseaseId, sizeof(diseaseId));
    writeStrBin(out, date);
    writeStrBin(out, stage);
    out.write((char*)&affectedArea, sizeof(affectedArea));
    writeStrBin(out, symptoms);
    writeStrBin(out, notes);
    writeStrBin(out, status);
}
void ObservationReport::loadBin(ifstream& in) {
    in.read((char*)&id, sizeof(id)); name = "Rep_" + to_string(id);
    in.read((char*)&farmerId, sizeof(farmerId));
    in.read((char*)&diseaseId, sizeof(diseaseId));
    date = readStrBin(in);
    stage = readStrBin(in);
    in.read((char*)&affectedArea, sizeof(affectedArea));
    symptoms = readStrBin(in);
    notes = readStrBin(in);
    status = readStrBin(in);
}
