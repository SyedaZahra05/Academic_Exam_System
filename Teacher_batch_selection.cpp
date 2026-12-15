#include "teacher.h"

void selectBatch(BatchSel& b) {
    b.dept = readNonEmpty("  Enter department: ");
    b.batch = readPositiveInt("  Enter batch: ");
    b.section = readSection("  Enter section: ");
    b.set = true;
}

BatchSel batchToUse(const BatchSel& current) {     // the dashboard's batch, or ask for one
    if (current.set) return current;
    BatchSel b = {"", 0, 'A', false};
    cout << "  (No batch filter selected - please enter the batch.)\n";
    selectBatch(b);
    return b;
}