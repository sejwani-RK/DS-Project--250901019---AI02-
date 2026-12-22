#include <iostream>
#include "Package.h"

using namespace std;

int main() {

    Package p1(101, 5, 0);

    cout << "Package Management System" << endl;

    cout << "Package ID: " << p1.pkgID << endl;
    cout << "Priority: " << p1.priority << endl;
    cout << "Pending Dependencies: " << p1.pendingDeps << endl;

    if (p1.isReady()) {
        cout << "Package is Ready!" << endl;
    }
    else {
        cout << "Package is Not Ready!" << endl;
    }

    return 0;
}