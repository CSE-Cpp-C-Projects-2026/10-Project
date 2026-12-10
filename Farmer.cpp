#include "Farmer.h"
#include <cstring>
#include <sstream>
Farmer::Farmer() : BaseClass(), location(""), crop(""), contact(""), acreage(0) {
    strcpy(meta.soil, "Loamy");
    meta.irrCode = 1;
}
Farmer::Farmer(int id, const string& name, const string& loc, const string& crop, double ac, const string& cnt, const string& st)
    : BaseClass(id, name, st), location(loc), crop(crop), contact(cnt), acreage(ac) {
    if (loc.empty() || crop.empty() || cnt.empty()) throw invalid_argument("Location, crop, and contact are mandatory.");
    if (ac <= 0.0 || ac > 10000.0) throw out_of_range("Acreage must be 0.01 - 10000.");
    strcpy(meta.soil, "Alluvial");
    meta.irrCode = 2;
}
Farmer::Farmer(const Farmer& o) : BaseClass(o), location(o.location), crop(o.crop), contact(o.contact), acreage(o.acreage), meta(o.meta) {}
Farmer::~Farmer() {}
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
    string line, tok;
    if (!getline(in, line) || line.empty()) return;
    stringstream ss(line);
    getline(ss, tok, '|'); id = stoi(tok);
    getline(ss, name, '|');
    getline(ss, location, '|');
    getline(ss, crop, '|');
    getline(ss, tok, '|'); acreage = stod(tok);
    getline(ss, contact, '|');
    getline(ss, status);
}
void Farmer::saveBin(ofstream& out) const {
    out.write((char*)&id, sizeof(id));
    writeStrBin(out, name);
    writeStrBin(out, location);
    writeStrBin(out, crop);
    out.write((char*)&acreage, sizeof(acreage));
    writeStrBin(out, contact);
    writeStrBin(out, status);
}
void Farmer::loadBin(ifstream& in) {
    in.read((char*)&id, sizeof(id));
    name = readStrBin(in);
    location = readStrBin(in);
    crop = readStrBin(in);
    in.read((char*)&acreage, sizeof(acreage));
    contact = readStrBin(in);
    status = readStrBin(in);
}
ostream& operator<<(ostream& os, const Farmer& f) { return os << "Farmer#" << f.id << "(" << f.name << "," << f.acreage << "ac)"; }
void auditFarmer(const Farmer& f) { cout << "[Audit] Farmer " << f.id << " Soil:" << f.meta.soil << " Irr:" << f.meta.irrCode << endl; }
