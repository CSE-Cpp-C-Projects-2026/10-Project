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
            // TC01: Farmer creation & getters
            cout << "[TC01] Farmer: " << f1.getName() << ", " << f1.getAcreage() << "ac\n";

            // TC02: Farmer invalid acreage exception
            try { Farmer badF(3, "Ravi", "Salem", "Cotton", -1.0, "9876543212"); }
            catch (const exception& e) { cout << "[TC02] Caught: " << e.what() << "\n"; }

            // TC03: Farmer setLocation & setAcreage
            f2.setLocation("Trichy");
            f2.setAcreage(4.0);
            cout << "[TC03] Updated F2: " << f2.getLocation() << ", " << f2.getAcreage() << "ac\n";

            // TC04: Disease catalogue severity update
            d1.setSeverity("Critical");
            cout << "[TC04] Disease severity: " << d1.getSeverity() << "\n";

            // TC05: Disease invalid severity exception
            try { d1.setSeverity("Extreme"); }
            catch (const exception& e) { cout << "[TC05] Caught: " << e.what() << "\n"; }

            // TC06: Observation area > farmer acreage exception
            try { ObservationReport badR(2, 1, 1, "2026-12-02", "Booting", 10.0, f1.getAcreage(), "Spots"); }
            catch (const exception& e) { cout << "[TC06] Caught: " << e.what() << "\n"; }

            // TC07: Observation valid status update
            r1.updateStatus("AdvisoryIssued");
            cout << "[TC07] Report status: " << r1.getStatus() << "\n";

            // TC08: Observation close & reopen exception
            r1.updateStatus("Closed");
            try { r1.updateStatus("Reported"); }
            catch (const exception& e) { cout << "[TC08] Caught: " << e.what() << "\n"; }

            // TC09: Advisory estimate without subsidy
            cout << "[TC09] Est (2ac): " << a1.calcEstimate(2.0) << "\n";

            // TC10: Advisory estimate with 20% subsidy
            cout << "[TC10] Est w/ subsidy: " << a1.calcEstimate(2.0, 20.0) << "\n";

            // TC11: Advisory invalid subsidy exception
            try { a1.calcEstimate(2.0, 150.0); }
            catch (const exception& e) { cout << "[TC11] Caught: " << e.what() << "\n"; }

            // TC12: Officer payment & due check
            o1.recordPayment(800.0);
            cout << "[TC12] Paid: " << o1.getPaidAmt() << ", Due: " << o1.getDue() << "\n";

            // TC13: Officer overpayment exception
            try { o1.recordPayment(5000.0); }
            catch (const exception& e) { cout << "[TC13] Caught: " << e.what() << "\n"; }

            // TC14: Officer follow-up update
            o1.recordFollowUp("Sprayed & checked", "FollowUpDone");
            cout << "[TC14] Outcome: " << o1.getOutcome() << ", Status: " << o1.getStatus() << "\n";

            // TC15: Officer cancel with existing payment exception
            try { o1.cancel(); }
            catch (const exception& e) { cout << "[TC15] Caught: " << e.what() << "\n"; }

            // TC16: Text save & load round-trip on Farmer
            {
                ofstream out("test_farmer.txt");
                f1.saveText(out);
            }
            Farmer loadedF;
            {
                ifstream in("test_farmer.txt");
                loadedF.loadText(in);
            }
            cout << "[TC16] Loaded text Farmer: " << loadedF.getName() << "\n";

            // TC17: Binary save & load round-trip on Farmer
            {
                ofstream bout("test_farmer.bin", ios::binary);
                f1.saveBin(bout);
            }
            Farmer binF;
            {
                ifstream bin("test_farmer.bin", ios::binary);
                binF.loadBin(bin);
            }
            cout << "[TC17] Loaded bin Farmer: " << binF.getName() << "\n";
        }
    } catch (const exception& e) {
        cerr << "Error: " << e.what() << endl;
        return 1;
    }

    return 0;
}
