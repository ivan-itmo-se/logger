#include <log/logger.h>

int main() {
    logr::SetColorTheme(logr::themes::kCyberpunk);
    logr::info << "INFO";
    logr::error << "ERROR";
    logr::warning << "WARNING";
    logr::sys >> "system part" << "SYSTEM";
    logr::test >> "Megatest" << "TEST";
    logr::out << logr::SetBackColor(0xFF00FF) << "TEXT";
    logr::out << logr::SetBackColor(0xFFAAFF) << "TEXT";
    logr::out << logr::SetBackColor(0xFF0000) << "TEXT";
    logr::line << " same line text" << std::endl;

    for (int i = 0; i < logr::kThemesNumber; i++) {
        logr::SetColorTheme(i);
        logr::info << logr::GetThemeName(i) << " theme";
        logr::error << "ERROR";
        logr::warning << "WARNING";
        logr::sys >> "???" << "SYSTEM";
        logr::out << "Some text... ";
        logr::line << "same line text...";
        logr::test >> (logr::GetThemeName(i) + " theme test") << "TEST";
        logr::out << logr::endl;
    }

    std::vector<bool> vec_example = {true, false, true};
    logr::out << vec_example << logr::endl;

    std::map<int, bool> map_example = {{1, true}, {2, false}};
    logr::out << map_example << logr::endl;

    logr::out << nullptr << logr::endl;

    int amogus[3] = {1, 2, 3};
    logr::out << amogus << logr::endl;

    std::span<int> amogus_span {amogus};
    logr::out << amogus_span << logr::endl;
    
    return 0;
}