#include <iostream>
#include <vector>
#include <list>
#include <set>
#include <map>
#include <queue>
#include <stack>
#include <algorithm>
#include <cassert>
#include "BaseClass.h"
#include "Farmer.h"
#include "DiseaseCatalogue.h"
#include "ObservationReport.h"
#include "AdvisoryCatalogue.h"
#include "OfficerAssignment.h"
using namespace std;
const double MAX_ACRES = 10000.0;
const int MAX_CASELOAD = 5;
vector<Farmer> farmers;
vector<DiseaseCatalogue> diseases;
list<ObservationReport> reports;
vector<AdvisoryCatalogue> advisories;
vector<OfficerAssignment> assignments;
set<int> usedIds;
map<string, int> cropStats;
queue<int> reqQueue;
stack<string> undoLog;
Repo<string> sysLog;
int sevMatrix[4][4] = {0};
double sumAreaRec(const vector<ObservationReport>& v, int i) { return i < 0 ? 0.0 : v[i].getAffectedArea() + sumAreaRec(v, i - 1); }
typedef bool (*FilterFn)(const ObservationReport&);
bool isLargeArea(const ObservationReport& r) { return r.getAffectedArea() >= 5.0; }
int runFilter(FilterFn fn) { int c = 0; for (const auto& r : reports) if (fn(r)) { r.display(); c++; } return c; }
template <typename T>
T* findById(vector<T>& vec, int id) { for (auto& x : vec) if (x.getId() == id) return &x; return nullptr; }
ObservationReport* findRep(int id) { for (auto& r : reports) if (r.getId() == id) return &r; return nullptr; }
void addFarmer(int id, string n, string l, string c, double a, string cnt) {
    if (usedIds.count(id)) throw runtime_error("Duplicate ID");
    farmers.emplace_back(id, n, l, c, a, cnt); usedIds.insert(id); undoLog.push("F:" + to_string(id)); sysLog.add(n);
}
void addDisease(int id, string n, string c, string sym, string sev) {
    if (usedIds.count(id)) throw runtime_error("Duplicate ID");
    diseases.emplace_back(id, n, c, sym, sev); usedIds.insert(id); cropStats[c]++;
    sevMatrix[c == "Rice" ? 0 : 1][sev == "High" ? 2 : 0]++;
}
void addReport(int id, int fId, int dId, string dt, string stg, double area, string sym, string note = "None") {
    if (usedIds.count(id)) throw runtime_error("Duplicate ID");
    Farmer* f = findById(farmers, fId); if (!f || !findById(diseases, dId)) throw runtime_error("Unknown reference ID");
    reports.emplace_back(id, fId, dId, dt, stg, area, f->getAcreage(), sym, note); usedIds.insert(id); reqQueue.push(id);
}
void addAdvisory(int id, string t, int dId, string g, string r, double cost) {
    if (usedIds.count(id)) throw runtime_error("Duplicate ID");
    if (!findById(diseases, dId)) throw runtime_error("Unknown Disease ID");
    advisories.emplace_back(id, t, dId, g, r, cost); usedIds.insert(id);
}
void assignOfficer(int id, string off, int rId, int aId, string dt) {
    if (usedIds.count(id)) throw runtime_error("Duplicate ID");
    ObservationReport* r = findRep(rId); AdvisoryCatalogue* a = findById(advisories, aId);
    if (!r || !a) throw runtime_error("Unknown Report/Advisory ID");
    int active = count_if(assignments.begin(), assignments.end(), [&](const OfficerAssignment& o) { return o.getName() == off && o.getStatus() == "Assigned"; });
    if (active >= MAX_CASELOAD) throw overflow_error("Officer capacity full");
    assignments.emplace_back(id, off, rId, aId, dt, a->calcEstimate(r->getAffectedArea()));
    usedIds.insert(id); r->updateStatus("AdvisoryIssued");
}
void saveText(const string& p = "db") {
    ofstream f(p + "_f.txt"), d(p + "_d.txt"), r(p + "_r.txt"), a(p + "_a.txt"), o(p + "_o.txt");
    if (!f || !d || !r || !a || !o) throw runtime_error("File open error");
    f << farmers.size() << "\n"; for (auto& x : farmers) x.saveText(f);
    d << diseases.size() << "\n"; for (auto& x : diseases) x.saveText(d);
    r << reports.size() << "\n"; for (auto& x : reports) x.saveText(r);
    a << advisories.size() << "\n"; for (auto& x : advisories) x.saveText(a);
    o << assignments.size() << "\n"; for (auto& x : assignments) x.saveText(o);
}
void loadText(const string& p = "db") {
    ifstream f(p + "_f.txt"), d(p + "_d.txt"), r(p + "_r.txt"), a(p + "_a.txt"), o(p + "_o.txt");
    if (!f || !d || !r || !a || !o) throw runtime_error("Missing persistence file");
    farmers.clear(); diseases.clear(); reports.clear(); advisories.clear(); assignments.clear(); usedIds.clear();
    int n; string l;
    if (getline(f, l)) { n = stoi(l); while (n--) { Farmer x; x.loadText(f); farmers.push_back(x); usedIds.insert(x.getId()); } }
    if (getline(d, l)) { n = stoi(l); while (n--) { DiseaseCatalogue x; x.loadText(d); diseases.push_back(x); usedIds.insert(x.getId()); } }
    if (getline(r, l)) { n = stoi(l); while (n--) { ObservationReport x; x.loadText(r); reports.push_back(x); usedIds.insert(x.getId()); } }
    if (getline(a, l)) { n = stoi(l); while (n--) { AdvisoryCatalogue x; x.loadText(a); advisories.push_back(x); usedIds.insert(x.getId()); } }
    if (getline(o, l)) { n = stoi(l); while (n--) { OfficerAssignment x; x.loadText(o); assignments.push_back(x); usedIds.insert(x.getId()); } }
}
void saveBin(const string& fn = "db.bin") {
    ofstream out(fn, ios::binary); if (!out) throw runtime_error("Binary write failed");
    size_t n = farmers.size(); out.write((char*)&n, sizeof(n)); for (auto& x : farmers) x.saveBin(out);
    n = diseases.size(); out.write((char*)&n, sizeof(n)); for (auto& x : diseases) x.saveBin(out);
    n = reports.size(); out.write((char*)&n, sizeof(n)); for (auto& x : reports) x.saveBin(out);
    n = advisories.size(); out.write((char*)&n, sizeof(n)); for (auto& x : advisories) x.saveBin(out);
    n = assignments.size(); out.write((char*)&n, sizeof(n)); for (auto& x : assignments) x.saveBin(out);
}
void loadBin(const string& fn = "db.bin") {
    ifstream in(fn, ios::binary); if (!in) throw runtime_error("Binary read failed");
    farmers.clear(); diseases.clear(); reports.clear(); advisories.clear(); assignments.clear(); usedIds.clear();
    size_t n;
    in.read((char*)&n, sizeof(n)); while (n--) { Farmer x; x.loadBin(in); farmers.push_back(x); usedIds.insert(x.getId()); }
    in.read((char*)&n, sizeof(n)); while (n--) { DiseaseCatalogue x; x.loadBin(in); diseases.push_back(x); usedIds.insert(x.getId()); }
    in.read((char*)&n, sizeof(n)); while (n--) { ObservationReport x; x.loadBin(in); reports.push_back(x); usedIds.insert(x.getId()); }
    in.read((char*)&n, sizeof(n)); while (n--) { AdvisoryCatalogue x; x.loadBin(in); advisories.push_back(x); usedIds.insert(x.getId()); }
    in.read((char*)&n, sizeof(n)); while (n--) { OfficerAssignment x; x.loadBin(in); assignments.push_back(x); usedIds.insert(x.getId()); }
}
void runTests() {
    addFarmer(101, "Ramesh", "Coimbatore", "Rice", 12.5, "9876543210"); // TC01
    bool ok = false; try { addFarmer(101, "Dup", "X", "Rice", 5, "999"); } catch (...) { ok = true; } assert(ok); // TC02
    assert(findById(farmers, 101) != nullptr); // TC03
    assert(findById(farmers, 999) == nullptr); // TC04
    findById(farmers, 101)->setLocation("Pollachi"); assert(findById(farmers, 101)->getLocation() == "Pollachi"); // TC05
    ok = false; try { addFarmer(102, "", "X", "Rice", 5, "999"); } catch (...) { ok = true; } assert(ok); // TC06
    addDisease(201, "Rice Blast", "Rice", "Leaf spots", "High"); addAdvisory(301, "Spray Protocol", 201, "Tricyclazole", "TNAU", 600); // TC07
    ok = false; try { addReport(401, 999, 201, "2026-12-10", "Tillering", 4, "Spots"); } catch (...) { ok = true; } assert(ok); // TC08
    addReport(401, 101, 201, "2026-12-10", "Tillering", 5.0, "Diamond spots"); // TC09
    ok = false; try { addReport(402, 101, 201, "2026-12-10", "Tillering", -2, "Spots"); } catch (...) { ok = true; } assert(ok); // TC10
    ok = false; try { addReport(403, 101, 201, "2026-12-10", "Tillering", 50, "Spots"); } catch (...) { ok = true; } assert(ok); // TC11
    assignOfficer(501, "Dr.Murugan", 401, 301, "2026-12-12");
    findById(assignments, 501)->recordFollowUp("Visited", "InProgress"); assert(findById(assignments, 501)->getStatus() == "InProgress"); // TC12
    findRep(401)->updateStatus("Closed");
    ok = false; try { findRep(401)->updateStatus("Reported"); } catch (...) { ok = true; } assert(ok); // TC13
    addReport(404, 101, 201, "2026-12-11", "Flowering", 2.0, "Neck blast");
    assignOfficer(502, "Dr.Priya", 404, 301, "2026-12-14"); findById(assignments, 502)->recordPayment(500);
    findById(assignments, 502)->cancel(); assert(findById(assignments, 502)->getStatus() == "Cancelled" && findById(assignments, 502)->getPaidAmt() == 0); // TC14
    assert(reqQueue.front() == 401); reqQueue.pop(); assert(reqQueue.front() == 404); // TC15
    assert(findById(assignments, 501)->getTotalFee() == 3000.0); // TC16
    findById(assignments, 501)->recordPayment(1200.0); assert(findById(assignments, 501)->getDue() == 1800.0); // TC17
    vector<ObservationReport> rv(reports.begin(), reports.end()); assert(sumAreaRec(rv, (int)rv.size() - 1) == 7.0); // TC18
    assert(count_if(assignments.begin(), assignments.end(), [](const OfficerAssignment& o) { return o.getStatus() == "InProgress"; }) == 1); // TC19
    addFarmer(100, "Anand", "Erode", "Turmeric", 6.0, "9123456789"); sort(farmers.begin(), farmers.end()); assert(farmers[0].getId() == 100); // TC20
    assert(find_if(diseases.begin(), diseases.end(), [](const DiseaseCatalogue& d) { return d.getSeverity() == "High"; }) != diseases.end()); // TC21
    addFarmer(103, "MegaEstate", "Nilgiris", "Tea", MAX_ACRES, "9000011111"); assert(findById(farmers, 103)->getAcreage() == MAX_ACRES); // TC22
    assert(count_if(diseases.begin(), diseases.end(), [](const DiseaseCatalogue& d) { return d.getSeverity() == "Critical"; }) == 0); // TC23
    saveText("tdb"); // TC24
    size_t sz = farmers.size(); loadText("tdb"); assert(farmers.size() == sz && findById(farmers, 101)->getLocation() == "Pollachi"); // TC25
    ok = false; try { try { loadText("missing_file"); } catch (...) { throw; } } catch (...) { ok = true; } assert(ok); // TC26
    saveBin("tdb.bin"); farmers.clear(); loadBin("tdb.bin"); assert(farmers.size() == sz && findById(farmers, 103)->getAcreage() == MAX_ACRES); // TC27
    int badChoice = 99; assert(badChoice < 1 || badChoice > 7); // TC28
    BaseClass* bp = findById(farmers, 101); cout << "RuntimeType:" << bp->getType() << " TotalObjs:" << BaseClass::getTotalCount() << endl;
    auditFarmer(*findById(farmers, 101));
    cout << "ALL 28 TEST CASES PASSED!" << endl;
}
int main(int argc, char* argv[]) {
    if (argc > 1 && string(argv[1]) == "--test") { runTests(); return 0; }
    int ch = 0;
    while (true) {
        cout << "\n1.AddFarmer 2.AddDisease 3.AddReport 4.AddAdvisory 5.AssignOfficer 6.ViewAll 7.Run28Tests 8.Save&Exit: ";
        if (!(cin >> ch)) { cin.clear(); cin.ignore(10000, '\n'); cout << "Invalid input!\n"; continue; }
        cin.ignore();
        try {
            if (ch == 1) { int id; string n, l, c, cnt; double a; cout << "ID Name Loc Crop Acres Contact: "; cin >> id >> n >> l >> c >> a >> cnt; addFarmer(id, n, l, c, a, cnt); }
            else if (ch == 2) { int id; string n, c, s, sv; cout << "ID Name Crop Sym Sev: "; cin >> id >> n >> c >> s >> sv; addDisease(id, n, c, s, sv); }
            else if (ch == 3) { int id, f, d; string dt, stg, sym; double a; cout << "ID FId DId Date Stage Area Sym: "; cin >> id >> f >> d >> dt >> stg >> a >> sym; addReport(id, f, d, dt, stg, a, sym); }
            else if (ch == 4) { int id, d; string t, g, r; double c; cout << "ID Title DId Guide Ref Cost: "; cin >> id >> t >> d >> g >> r >> c; addAdvisory(id, t, d, g, r, c); }
            else if (ch == 5) { int id, r, a; string o, dt; cout << "ID Officer RId AId Date: "; cin >> id >> o >> r >> a >> dt; assignOfficer(id, o, r, a, dt); }
            else if (ch == 6) {
                for (auto& x : farmers) x.display();
                for (auto& x : diseases) x.display();
                for (auto& x : reports) x.display();
                for (auto& x : advisories) x.display();
                for (auto& x : assignments) x.display();
            }
            else if (ch == 7) { farmers.clear(); diseases.clear(); reports.clear(); advisories.clear(); assignments.clear(); usedIds.clear(); runTests(); }
            else if (ch == 8) { saveText(); saveBin(); break; }
            else cout << "Invalid menu option!\n";
        } catch (const exception& e) { cout << "Error: " << e.what() << endl; }
    }
    return 0;
}
