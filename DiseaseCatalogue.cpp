#include "DiseaseCatalogue.h"
DiseaseCatalogue::DiseaseCatalogue(int id, const string& name, const string& crop, const string& sym, const string& sev, const string& st)
    : BaseClass(id, name, st), crop(crop), symptoms(sym), severity(sev) {
    if (crop.empty() || sym.empty()) throw invalid_argument("Crop and symptoms mandatory.");
    setSeverity(sev);
}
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
    stringstream ss; if (!openLine(in, ss)) return;
    id = nextInt(ss); name = nextStr(ss); crop = nextStr(ss); symptoms = nextStr(ss); severity = nextStr(ss); status = nextStr(ss, '\n');
}
void DiseaseCatalogue::saveBin(ofstream& out) const {
    writeBin(out, id); writeStrBin(out, name); writeStrBin(out, crop); writeStrBin(out, symptoms); writeStrBin(out, severity); writeStrBin(out, status);
}
void DiseaseCatalogue::loadBin(ifstream& in) {
    readBin(in, id); name = readStrBin(in); crop = readStrBin(in); symptoms = readStrBin(in); severity = readStrBin(in); status = readStrBin(in);
}
