// Portable test runner: builds and runs on Linux/macOS/Windows (no Windows API needed).
int runAnalyzerTests();
int runApiTests();
int main() {
    const int analyzerFailures = runAnalyzerTests();
    const int apiFailures = runApiTests();
    return (analyzerFailures + apiFailures) == 0 ? 0 : 1;
}
