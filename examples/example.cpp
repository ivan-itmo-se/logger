#include <log/logger.h>

int main() {
    log::SetColorTheme(log::themes::kCyberpunk);
    log::info << "INFO";
    log::error << "ERROR";
    log::warning << "WARNING";
    log::sys >> "system part" << "SYSTEM";
    log::test >> "Megatest" << "TEST";
    log::out << log::SetBackColor(0xFF00FF) << "TEXT";
    log::out << log::SetBackColor(0xFFAAFF) << "TEXT";
    log::out << log::SetBackColor(0xFF0000) << "TEXT";
    log::line << " same line text" << std::endl;

    for (int i = 0; i < log::kThemesNumber; i++) {
        log::SetColorTheme(i);
        log::info << log::GetThemeName(i) << " theme";
        log::error << "ERROR";
        log::warning << "WARNING";
        log::sys >> "???" << "SYSTEM";
        log::out << "Some text... ";
        log::line << "same line text...";
        log::test >> (log::GetThemeName(i) + " theme test") << "TEST";
        log::out << log::endl;
    }
    
    return 0;
}