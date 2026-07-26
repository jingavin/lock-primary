#include "monitor_info/monitor_info.h"
#include <iostream>
using namespace std;

int main() {

    displayMonitorInfo();

    if (!lockCursorToPrimaryMonitor())
    {
        cerr << "Could not lock cursor." << endl;
        return 1;
    }

    cout << "Cursor locked. Press Enter to unlock.\n";
    cin.get();

    unlockCursor();
  return 0;
}