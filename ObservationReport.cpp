#include "ObservationReport.h"
ObservationReport::ObservationReport(int id, int fId, int dId, const string& dt, const string& stg, double area, double maxAc, const string& sym, const string& n, const string& st)
    : BaseClass(id, "Rep_" + to_string(id), st), farmerId(fId), diseaseId(dId), date(dt), stage(stg), symptoms(sym), notes(n.empty() ? "None" : n), affectedArea(area) {
    if (fId <= 0 || dId <= 0 || dt.empty() || stg.empty() || sym.empty()) throw invalid_argument("Mandatory observation fields missing.");
    if (area <= 0.0) throw out_of_range("Affected area must be > 0.");
    if (area > maxAc) throw overflow_error("Affected area exceeds farm acreage capacity.");
}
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
    stringstream ss; if (!openLine(in, ss)) return;
    id = nextInt(ss); name = "Rep_" + to_string(id);
    farmerId = nextInt(ss); diseaseId = nextInt(ss); date = nextStr(ss); stage = nextStr(ss);
    affectedArea = nextDbl(ss); symptoms = nextStr(ss); notes = nextStr(ss); status = nextStr(ss, '\n');
}
void ObservationReport::saveBin(ofstream& out) const {
    writeBin(out, id); writeBin(out, farmerId); writeBin(out, diseaseId); writeStrBin(out, date); writeStrBin(out, stage);
    writeBin(out, affectedArea); writeStrBin(out, symptoms); writeStrBin(out, notes); writeStrBin(out, status);
}
void ObservationReport::loadBin(ifstream& in) {
    readBin(in, id); name = "Rep_" + to_string(id);
    readBin(in, farmerId); readBin(in, diseaseId); date = readStrBin(in); stage = readStrBin(in);
    readBin(in, affectedArea); symptoms = readStrBin(in); notes = readStrBin(in); status = readStrBin(in);
}
