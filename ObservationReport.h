#pragma once
#include "BaseClass.h"
class ObservationReport : public BaseClass {
    int farmerId, diseaseId;
    string date, stage, symptoms, notes;
    double affectedArea;
public:
    ObservationReport() : BaseClass(), farmerId(0), diseaseId(0), notes("None"), affectedArea(0) {}
    ObservationReport(int id, int fId, int dId, const string& dt, const string& stg, double area, double maxAc, const string& sym, const string& n = "None", const string& st = "Reported");
    ObservationReport(const ObservationReport& o) : BaseClass(o), farmerId(o.farmerId), diseaseId(o.diseaseId), date(o.date), stage(o.stage), symptoms(o.symptoms), notes(o.notes), affectedArea(o.affectedArea) {}
    ~ObservationReport() override {}
    int getFarmerId() const { return farmerId; }
    int getDiseaseId() const { return diseaseId; }
    string getDate() const { return date; }
    string getStage() const { return stage; }
    string getSymptoms() const { return symptoms; }
    string getNotes() const { return notes; }
    double getAffectedArea() const { return affectedArea; }
    string getType() const override { return "ObservationReport"; }
    void updateStatus(const string& newSt);
    void display() const override;
    void saveText(ofstream& out) const;
    void loadText(ifstream& in);
    void saveBin(ofstream& out) const;
    void loadBin(ifstream& in);
};
