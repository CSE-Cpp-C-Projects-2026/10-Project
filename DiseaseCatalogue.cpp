#include "DiseaseCatalogue.h"
#include <sstream>
DiseaseCatalogue::DiseaseCatalogue() : BaseClass(), crop(""), symptoms(""), severity("Low") {}
DiseaseCatalogue::DiseaseCatalogue(int id, const string& name, const string& crop, const string& sym, const string& sev, const string& st)
    : BaseClass(id, name, st), crop(crop), symptoms(sym), severity(sev) {
    if (crop.empty() || sym.empty()) throw invalid_argument("Crop and symptoms mandatory.");
    if (sev != "Low" && sev != "Medium" && sev != "High" && sev != "Critical") throw invalid_argument("Invalid severity.");
}
DiseaseCatalogue::DiseaseCatalogue(const DiseaseCatalogue& o) : BaseClass(o), crop(o.crop), symptoms(o.symptoms), severity(o.severity) {}
DiseaseCatalogue::~DiseaseCatalogue() {}
void DiseaseCatalogue::setSeverity(const string& s) {
    if (s != "Low" && s != "Medium" && s != "High" && s != "Critical") throw invalid_argument("Invalid severity.");
    severity = s;
}
void DiseaseCatalogue::display() const {
    cout << "[Disease " << id << "] " << name << " | Crop:" << crop << " | Sev:" << severity << " | Sym:" << symptoms << " | " << status << endl;
}
void DiseaseCatalogue::saveText(ofstream& out) const {
    out << id << "|" << name << "|" << crop << "|" << symptoms << "|" << severity << "|" << status << "\n";
}
void DiseaseCatalogue::loadText(ifstream& in) {
    string line, tok;
    if (!getline(in, line) || line.empty()) return;
    stringstream ss(line);
    getline(ss, tok, '|'); id = stoi(tok);
    getline(ss, name, '|');
    getline(ss, crop, '|');
    getline(ss, symptoms, '|');
    getline(ss, severity, '|');
    getline(ss, status);
}
void DiseaseCatalogue::saveBin(ofstream& out) const {
    out.write((char*)&id, sizeof(id));
    writeStrBin(out, name);
    writeStrBin(out, crop);
    writeStrBin(out, symptoms);
    writeStrBin(out, severity);
    writeStrBin(out, status);
}
void DiseaseCatalogue::loadBin(ifstream& in) {
    in.read((char*)&id, sizeof(id));
    name = readStrBin(in);
    crop = readStrBin(in);
    symptoms = readStrBin(in);
    severity = readStrBin(in);
    status = readStrBin(in);
}
