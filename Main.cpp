#include <iostream>
#include <vector>
#include <fstream>
#include <cstring>
#include "BaseClass.h"
#include "Farmer.h"
#include "DiseaseCatalogue.h"
#include "ObservationReport.h"
#include "AdvisoryCatalogue.h"
#include "OfficerAssignment.h"
using namespace std;
int main(int argc, char* argv[]) {
    bool runTests = (argc > 1 && strcmp(argv[1], "--test") == 0);
    try {
        Farmer f1(1, "Karthik", "Madurai", "Paddy", 5.0, "9876543210");
        Farmer f2(2, "Meena", "Thanjavur", "Banana", 3.0, "9876543211");
        DiseaseCatalogue d1(1, "Blast", "Paddy", "Leaf spots", "High");
        ObservationReport r1(1, 1, 1, "2026-12-01", "Tillering", 2.0, f1.getAcreage(), "Lesions");
        AdvisoryCatalogue a1(1, "Spray", 1, "Apply fungicide", "KVK", 1000.0);
        OfficerAssignment o1(1, "Aravind", 1, 1, "2026-12-03", 2000.0);
        vector<BaseClass*> list = { &f1, &f2, &d1, &r1, &a1, &o1 };
        for (auto* item : list) item->display();
        if (runTests) {
            cout << "Farmer: " << f1.getName() << ", " << f1.getAcreage() << "ac\n";
            try { Farmer badF(3, "Ravi", "Salem", "Cotton", -1.0, "9876543212"); }
            catch (const exception& e) { cout << "Caught: " << e.what() << "\n"; }
            f2.setLocation("Trichy");
            f2.setAcreage(4.0);
            cout << "Updated F2: " << f2.getLocation() << ", " << f2.getAcreage() << "ac\n";
            d1.setSeverity("Critical");
            cout << "Disease severity: " << d1.getSeverity() << "\n";
            try { d1.setSeverity("Extreme"); }
            catch (const exception& e) { cout << "Caught: " << e.what() << "\n"; }
            try { ObservationReport badR(2, 1, 1, "2026-12-02", "Booting", 10.0, f1.getAcreage(), "Spots"); }
            catch (const exception& e) { cout << "Caught: " << e.what() << "\n"; }
            r1.updateStatus("AdvisoryIssued");
            cout << "Report status: " << r1.getStatus() << "\n";
            r1.updateStatus("Closed");
            try { r1.updateStatus("Reported"); }
            catch (const exception& e) { cout << "Caught: " << e.what() << "\n"; }
            cout << "Est (2ac): " << a1.calcEstimate(2.0) << "\n";
            cout << "Est w/ subsidy: " << a1.calcEstimate(2.0, 20.0) << "\n";
            try { a1.calcEstimate(2.0, 150.0); }
            catch (const exception& e) { cout << "Caught: " << e.what() << "\n"; }
            o1.recordPayment(800.0);
            cout << "Paid: " << o1.getPaidAmt() << ", Due: " << o1.getDue() << "\n";
            try { o1.recordPayment(5000.0); }
            catch (const exception& e) { cout << "Caught: " << e.what() << "\n"; }
            o1.recordFollowUp("Sprayed & checked", "FollowUpDone");
            cout << "Outcome: " << o1.getOutcome() << ", Status: " << o1.getStatus() << "\n";
            try { o1.cancel(); }
            catch (const exception& e) { cout << "Caught: " << e.what() << "\n"; }
            {
                ofstream out("test_farmer.txt");
                f1.saveText(out);
            }
            Farmer loadedF;
            {
                ifstream in("test_farmer.txt");
                loadedF.loadText(in);
            }
            cout << "Loaded text Farmer: " << loadedF.getName() << "\n";
            {
                ofstream bout("test_farmer.bin", ios::binary);
                f1.saveBin(bout);
            }
            Farmer binF;
            {
                ifstream bin("test_farmer.bin", ios::binary);
                binF.loadBin(bin);
            }
            cout << "Loaded bin Farmer: " << binF.getName() << "\n";
        }
    } catch (const exception& e) {
        cerr << "Error: " << e.what() << endl;
        return 1;
    }
    return 0;
}
