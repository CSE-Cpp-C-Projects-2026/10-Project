#include "Farmer.h"
#include <cstring>
Farmer::Farmer() : BaseClass(), acreage(0) { strcpy(meta.soil, "Loamy"); meta.irrCode = 1; }
Farmer::Farmer(int id, const string& name, const string& loc, const string& crop, double ac, const string& cnt, const string& st)
    : BaseClass(id, name, st), location(loc), crop(crop), contact(cnt), acreage(ac) {
    if (loc.empty() || crop.empty() || cnt.empty()) throw invalid_argument("Location, crop, and contact are mandatory.");
    if (ac <= 0.0 || ac > 10000.0) throw out_of_range("Acreage must be 0.01 - 10000.");
    strcpy(meta.soil, "Alluvial"); meta.irrCode = 2;
}
Farmer::Farmer(const Farmer& o) : BaseClass(o), location(o.location), crop(o.crop), contact(o.contact), acreage(o.acreage), meta(o.meta) {}
void Farmer::setLocation(const string& l) {
    if (l.empty()) throw invalid_argument("Location cannot be blank.");
    location = l;
}
void Farmer::setAcreage(double a) {
    if (a <= 0.0 || a > 10000.0) throw out_of_range("Invalid acreage.");
    acreage = a;
}
void Farmer::display() const {
    cout << "[Farmer " << id << "] " << name << " | " << location << " | " << crop << " | " << acreage << "ac | " << contact << " | " << status << endl;
}
void Farmer::saveText(ofstream& out) const {
    out << id << "|" << name << "|" << location << "|" << crop << "|" << acreage << "|" << contact << "|" << status << "\n";
}
void Farmer::loadText(ifstream& in) {
    stringstream ss; if (!openLine(in, ss)) return;
    id = nextInt(ss); name = nextStr(ss); location = nextStr(ss); crop = nextStr(ss);
    acreage = nextDbl(ss); contact = nextStr(ss); status = nextStr(ss, '\n');
}
void Farmer::saveBin(ofstream& out) const {
    writeBin(out, id); writeStrBin(out, name); writeStrBin(out, location); writeStrBin(out, crop);
    writeBin(out, acreage); writeStrBin(out, contact); writeStrBin(out, status);
}
void Farmer::loadBin(ifstream& in) {
    readBin(in, id); name = readStrBin(in); location = readStrBin(in); crop = readStrBin(in);
    readBin(in, acreage); contact = readStrBin(in); status = readStrBin(in);
}
ostream& operator<<(ostream& os, const Farmer& f) { return os << "Farmer#" << f.id << "(" << f.name << "," << f.acreage << "ac)"; }
void auditFarmer(const Farmer& f) { cout << "[Audit] Farmer " << f.id << " Soil:" << f.meta.soil << " Irr:" << f.meta.irrCode << endl; }
