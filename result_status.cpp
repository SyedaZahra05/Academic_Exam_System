#include "result.h"

string resultText(const ExamNotice& e) {
    if (e.status == 1) return "-";
    return e.isResultPublished ? "Published" : "Not Published";
}