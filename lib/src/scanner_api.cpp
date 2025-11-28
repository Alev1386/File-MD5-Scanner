#include "scanner_api.h"
#include "Scanner.h"

extern "C" SCANNER_API ScanReport scan_directory(
    const char *base_csv,
    const char *log_path,
    const char *scan_path,
    unsigned int threads)
{
    Scanner s(
        base_csv ? base_csv : "",
        log_path ? log_path : "",
        scan_path ? scan_path : "",
        threads);
    return s.run();
}
