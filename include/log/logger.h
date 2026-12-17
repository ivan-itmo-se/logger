#ifndef LOG_LOGGER_H_
#define LOG_LOGGER_H_

#include <iostream>
#include <ostream>
#include <string>
#include <format>
#include <chrono>

#include <vector>
#include <span>
#include <map>

#include <cstdio>
#include <cstdlib>

#include <cstddef>

#ifdef _WIN32
    #include <windows.h>
#else
    #include <unistd.h>
    #include <sys/stat.h>
    #include <sys/types.h>
    #include <csignal>
#endif

/* Logger namespace */
namespace logr {

namespace detail {
#ifdef _WIN32
inline bool CreateConsole() {
    if (GetConsoleWindow() != nullptr) {
        return false;
    }

    AllocConsole();
    SetConsoleTitleA("<| LOGGER |>");

    std::freopen("CONOUT$", "w", stdout);
    std::freopen("CONOUT$", "w", stderr);
    std::freopen("CONIN$", "r", stdin);

    std::system("@chcp 1251 > nul");

    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_FONT_INFOEX Font{};
    Font.cbSize = sizeof(CONSOLE_FONT_INFOEX);

    if (GetCurrentConsoleFontEx(hConsole, FALSE, &Font)) {
        Font.FontWeight = 1000;
        Font.dwFontSize.Y = 18;
        SetCurrentConsoleFontEx(hConsole, FALSE, &Font);
    }
    std::ios::sync_with_stdio(true);

    return true;
}

inline void DestroyConsole() {
    if (GetConsoleWindow() == nullptr) {
        return;
    }
    std::fclose(stdout);
    std::fclose(stderr);
    std::fclose(stdin);
    FreeConsole();
}
#elif defined(__linux__)
inline bool CreateConsole() {
    if (isatty(fileno(stdout))) {
        return false;
    }

    if (!isatty(fileno(stderr))) {
        return false;
    }

    std::signal(SIGPIPE, SIG_IGN);

    std::string fifo_path = "/tmp/logger_console_" + std::to_string(getpid()) + ".fifo";
    unlink(fifo_path.c_str());

    if (mkfifo(fifo_path.c_str(), 0666) != 0) {
        return false;
    }

    pid_t pid = fork();
    if (pid == 0) {
        std::string shell_cmd = "cat " + fifo_path + "; rm -f " + fifo_path;

        execlp("x-terminal-emulator", "x-terminal-emulator", "-T", "<| LOGGER |>", "-e", "sh", "-c", shell_cmd.c_str(), nullptr);
        execlp("gnome-terminal", "gnome-terminal", "--title=<| LOGGER |>", "--", "sh", "-c", shell_cmd.c_str(), nullptr);
        execlp("konsole", "konsole", "-p", "tabtitle=<| LOGGER |>", "-e", "sh", "-c", shell_cmd.c_str(), nullptr);
        execlp("xterm", "xterm", "-title", "<| LOGGER |>", "-fa", "Monospace", "-fs", "12", "-e", "sh", "-c", shell_cmd.c_str(), nullptr);

        _exit(1);
    } else if (pid > 0) {
        std::freopen(fifo_path.c_str(), "w", stdout);
        std::freopen(fifo_path.c_str(), "w", stderr);
        std::setvbuf(stdout, nullptr, _IONBF, 0);
        std::setvbuf(stderr, nullptr, _IONBF, 0);
        std::ios::sync_with_stdio(true);
    }
    return true;
}

inline void DestroyConsole() {
    std::fclose(stdout);
    std::fclose(stderr);
}
#endif // _WIN32 / __linux__

/* Logger string structure */
struct logger_str {
    std::string str;

    bool is_fore;
    bool is_back;
}; /* End of 'logger_str' structure */

} // namespace detail

typedef unsigned char byte;
typedef unsigned long color;

/* detail::logger_str string outputting function.
 * ARGUMENTS:
 *   - ouputting stream:
 *       std::ostream& cout;
 *   - logger string:
 *       const detail::logger_str log_str;
 * RETURNS:
 *   (std::ostream&) out stream.
 */
inline std::ostream& operator<<(std::ostream& cout, const detail::logger_str log_str) {
    cout << log_str.str;
    return cout;
} // End of 'operator<<' function

#define LOGGER_COLOR_BYTE0(C) ((logr::byte)(((logr::color)(C))))
#define LOGGER_COLOR_BYTE1(C) ((logr::byte)(((logr::color)(C) >> 8)))
#define LOGGER_COLOR_BYTE2(C) ((logr::byte)(((logr::color)(C) >> 16)))
#define LOGGER_COLOR_BYTE3(C) ((logr::byte)(((logr::color)(C) >> 24)))

/* Themes indexes */
namespace themes {
    const int kDefaultTheme    = 0; // Default theme (soft dark blue)
    const int kTAMColors       = 1; // CGSG TAM logger color theme (high-contrast dark)
    const int kVSCodeDark      = 2; // VS Code Dark+ (neutral dark gray)
    const int kDracula         = 3; // Dracula (purple-tinted dark)
    const int kSolarizedLight  = 4; // Solarized Light (warm cream, light)
    const int kMonokai         = 5; // Monokai (warm dark, vivid accents)
    const int kGruvboxDark     = 6; // Gruvbox Dark (warm retro dark)
    const int kNord            = 7; // Nord (cool arctic dark)
    const int kCatppuccinMocha = 8; // Catppucin Mocha (pastel dark, low contrast)
    const int kCyberpunk       = 9; // Cyberpank (neon high-contrast dark)
} // themes namespace

inline int current_theme_index = themes::kDefaultTheme; // Color theme index
inline const int kThemesNumber = 10; // Number of color themes
inline bool new_line_disabled = false; // Flag is new line in output disabled
inline bool show_time = true; // Flag is show time in outputs
    
/* Colors arrays.
 * Color array index - corresponding theme index.
 * Order: Default, TAMColors, VSCodeDark, Dracula, SolarizedLight, Monokai, GruvboxDark, Nord, CatppuccinMocha, Cyberpunk.
 * Using: `logr::colors_arrays::<color name - 'k...'>[logr::current_theme_index / logr::themes::<theme name - 'k...'>]`
 */
namespace colors_arrays {
    const color kDefaultBack[10] = {0x141620, 0x030818, 0x1E1E1E, 0x282A36, 0xFDF6E3, 0x272822, 0x282828, 0x2E3440, 0x1E1E2E, 0x0A0014};
    const color kDefaultFore[10] = {0xF0FAFF, 0xFFFFFF, 0xD4D4D4, 0xF8F8F2, 0x657B83, 0xF8F8F2, 0xEBDBB2, 0xD8DEE9, 0xCDD6F4, 0xE0F7FF};
    const color kTimeFore[10]    = {0x7AA2F7, 0x00FF33, 0x23D18B, 0xBD93F9, 0x268BD2, 0x66D9EF, 0x83A598, 0x88C0D0, 0x89B4FA, 0x00E5FF};

    const color kInfoBack[10]    = {0x233EFB, 0x0060DD, 0x2472C8, 0x6272A4, 0x2AA198, 0x66D9EF, 0x458588, 0x5E81AC, 0x89B4FA, 0x00A8FF};
    const color kInfoText[10]    = {0xF0FAFF, 0xFFFFFF, 0xD4D4D4, 0xF8F8F2, 0x657B83, 0xF8F8F2, 0xEBDBB2, 0xD8DEE9, 0xCDD6F4, 0xE0F7FF};
    
    const color kErrorBack[10]   = {0xFB4A4A, 0xEE3000, 0xCD3131, 0xFF5555, 0xDC322F, 0xF92672, 0xCC241D, 0xBF616A, 0xF38BA8, 0xFF2A6D};
    const color kErrorText[10]   = {0xF0FAFF, 0xFFFFFF, 0xD4D4D4, 0xF8F8F2, 0x657B83, 0xF8F8F2, 0xEBDBB2, 0xD8DEE9, 0xCDD6F4, 0xE0F7FF};
    
    const color kWarningFore[10] = {0xBAB4A8, 0xAAA498, 0xAAA498, 0x282A36, 0x073642, 0x272822, 0x282828, 0x2E3440, 0x1E1E2E, 0x0A0014};
    const color kWarningBack[10] = {0xE0C97F, 0xFFFE00, 0xF5F543, 0xF1FA8C, 0xB58900, 0xE6DB74, 0xD79921, 0xEBCB8B, 0xF9E2AF, 0xFFD400};
    const color kWarningText[10] = {0xFBF5E9, 0xFFFFFF, 0xD4D4D4, 0xF8F8F2, 0x657B83, 0xF8F8F2, 0xEBDBB2, 0xD8DEE9, 0xCDD6F4, 0xE0F7FF};
    
    const color kSysBack[10]     = {0x4C8B6A, 0x008808, 0x0DBC79, 0x50FA7B, 0x859900, 0xA6E22E, 0x98971A, 0xA3BE8C, 0xA6E3A1, 0x00FF88};
    const color kSysText[10]     = {0xF0FAFF, 0xFFFFFF, 0xD4D4D4, 0xF8F8F2, 0x657B83, 0xF8F8F2, 0xEBDBB2, 0xD8DEE9, 0xCDD6F4, 0xE0F7FF};
    
    const color kTestBack[10]    = {0x8A5BB6, 0x8900DA, 0xBC3FBC, 0xFF79C6, 0x6C71C4, 0xAE81FF, 0xB16286, 0xB48EAD, 0xCBA6F7, 0xB14AFF};
    const color kTestText[10]    = {0xF0FAFF, 0xFFFFFF, 0xD4D4D4, 0xF8F8F2, 0x657B83, 0xF8F8F2, 0xEBDBB2, 0xD8DEE9, 0xCDD6F4, 0xE0F7FF};
} // namespace colors_arrays

// --- Fatal colors ---
namespace {
    const color kFatalNameFore = 0xF5E6E6; // Fatal output foreground color
    const color kFatalNameBack = 0xA83232; // Fatal output background color
    const color kFatalTextFore = 0xE07070; // Fatal output text foreground color
    const color kFatalTextBack = 0x1E1416; // Fatal output text background color
} // namespace colors

/* 'logger_base' handle class */
class logger_base
{
private:
    inline static color fore_color_ = colors_arrays::kDefaultFore[current_theme_index];
    inline static color back_color_ = colors_arrays::kDefaultBack[current_theme_index];

public:
    inline static bool is_colored = false;

    /* Class default constructor */
    logger_base() {
    } // End of 'logger_base' function

    /* Class destructor */
    ~logger_base() {
    } // End of '~logger_base' function

    /* Change output color function.
     * ARGUMENTS:
     *   - foreground and background colors (RGB in color pack):
     *       color new_fore_color, new_back_color;
     * RETURNS:
     *   (detail::logger_str) escape sequence that sets the color.
     */
    static detail::logger_str SetColor(const color new_fore_color, const color new_back_color = colors_arrays::kDefaultBack[current_theme_index]) {
        fore_color_ = new_fore_color;
        back_color_ = new_back_color;
        is_colored = true;
        return {std::format("\x1b[1m\x1b[38;2;{};{};{}m\x1b[48;2;{};{};{}m",
            LOGGER_COLOR_BYTE2(new_fore_color), LOGGER_COLOR_BYTE1(new_fore_color), LOGGER_COLOR_BYTE0(new_fore_color),
            LOGGER_COLOR_BYTE2(new_back_color), LOGGER_COLOR_BYTE1(new_back_color), LOGGER_COLOR_BYTE0(new_back_color)), true, true};
    } // End of 'SetColor' function

    /* Change foreground output color function.
     * ARGUMENTS:
     *   - foreground color (RGB in color pack):
     *       color new_fore_color;
     * RETURNS:
     *   (detail::logger_str) escape sequence that sets the color.
     */
    static detail::logger_str SetForeColor(const color new_fore_color) {
        return {.str = SetColor(new_fore_color, back_color_).str, .is_fore = true, .is_back = false};
    } // End of 'SetForeColor' function

    /* Change background output color function.
     * ARGUMENTS:
     *   - background color (RGB in color pack):
     *       color new_back_color;
     * RETURNS:
     *   (detail::logger_str) escape sequence that sets the color.
     */
    static detail::logger_str SetBackColor(const color new_back_color) {
        return {.str = SetColor(fore_color_, new_back_color).str, .is_fore = false, .is_back = true};
    } // End of 'SetBackColor' function

    /* Get foreground output color function.
     * ARGUMENTS: None.
     * RETURNS:
     *   (color) current foreground color.
     */
    static color GetForeColor() {
        return fore_color_;
    } // End of 'GetForeColor' function

    /* Get background output color function.
     * ARGUMENTS: None.
     * RETURNS:
     *   (color) current background color.
     */
    static color GetBackColor() {
        return back_color_;
    } // End of 'GetBackColor' function

    /* Change output color to default function.
     * ARGUMENTS: None.
     * RETURNS:
     *   (detail::logger_str) escape sequence that sets the default color.
     */
    static detail::logger_str SetDef() {
        detail::logger_str s = SetColor(colors_arrays::kDefaultFore[current_theme_index], colors_arrays::kDefaultBack[current_theme_index]);
        is_colored = false;
        return {.str = s.str, .is_fore = false, .is_back = false};
    } // End of 'SetDef' function

    /* Change output background color to default function.
     * ARGUMENTS: None.
     * RETURNS:
     *   (detail::logger_str) escape sequence that sets the default background.
     */
    static detail::logger_str SetDefBack() {
        return {.str = SetBackColor(colors_arrays::kDefaultBack[current_theme_index]).str, .is_fore = false, .is_back = false};
    } // End of 'SetDefBack' function

    /* Change output foreground color to default function.
     * ARGUMENTS: None.
     * RETURNS:
     *   (detail::logger_str) escape sequence that sets the default foreground.
     */
    static detail::logger_str SetDefFore() {
        return {.str = SetForeColor(colors_arrays::kDefaultFore[current_theme_index]).str, .is_fore = false, .is_back = false};
    } // End of 'SetDefFore' function

    /* Outputing time function.
     * ARGUMENTS: None.
     * RETURNS: None.
     */
    static void Time() {
        if (!show_time) {
            return;
        }

        std::cout << SetColor(colors_arrays::kTimeFore[current_theme_index], colors_arrays::kDefaultBack[current_theme_index]);
        std::time_t t_c = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
        std::cout << std::put_time(std::localtime(&t_c), "[%d.%m.%Y %H:%M:%S]");
        std::cout << SetDef();
    } // End of 'Time' function

    /* Outputing string function.
     * ARGUMENTS:
     *   - string to print:
     *       std::string str;
     *   - color of text:
     *       color new_fore_color;
     *   - color of background:
     *       color new_back_color;
     * RETURNS: None.
     */
    static void Log(std::string str, const color new_fore_color, const color new_back_color = colors_arrays::kDefaultBack[current_theme_index]) {
        std::cout << SetColor(new_fore_color, new_back_color);
        std::cout << str;
        std::cout << SetForeColor(colors_arrays::kDefaultFore[current_theme_index]);
    } // End of 'Log' function

}; // End of 'logger_base' class */

/* 'logger_rec' handle class */
class logger_rec : public logger_base
{
public:
    bool is_enabled = true;

    /* Class default constructor */
    logger_rec() : logger_base() {
    } // End of 'logger_rec' function

    /* Class constructor.
     * ARGUMENTS:
     *   - flag will be outputted or not:
     *       bool is_use;
     */
    logger_rec(bool is_use) : logger_base() {
        is_enabled = is_use;
    } // End of 'logger_rec' function

    /* Class destructor */
    ~logger_rec() {
    } // End of '~logger_rec' function

    /* Outputing std::vector function.
     * ARGUMENTS:
     *   - vector to print:
     *       const std::vector<T> vec;
     * RETURNS:
     *   (logger_rec& ) reference to this logger_rec.
     */
    template<typename T>
    logger_rec& operator<<(const std::vector<T>& vec) {
        if (!is_enabled) {
            return *this;
        }

        std::cout << "{";
        for (int i = 0; i < vec.size() - 1; i++) {
            std::cout << vec[i] << ", ";
        }
        std::cout << vec[vec.size() - 1] << "}";

        if (is_colored) {
            is_colored = false;
        }
        return *this;
    } // End of 'operator<<' function

    /* Outputing std::vector with bool values function.
     * ARGUMENTS:
     *   - vector to print:
     *       const std::vector<bool> vec;
     * RETURNS:
     *   (logger_rec& ) reference to this logger_rec.
     */
    logger_rec& operator<<(const std::vector<bool>& vec) {
        if (!is_enabled) {
            return *this;
        }

        std::cout << "{";
        for (int i = 0; i < vec.size() - 1; i++) {
            std::cout << (vec[i] ? "true" : "false") << ", ";
        }
        std::cout << (vec[vec.size() - 1] ? "true" : "false") << "}";

        if (is_colored) {
            is_colored = false;
        }
        return *this;
    } // End of 'operator<<' function

    /* Outputing std::span function.
     * ARGUMENTS:
     *   - span to print:
     *       const std::span<T> vec;
     * RETURNS:
     *   (logger_rec& ) reference to this logger_rec.
     */
    template<typename T>
    logger_rec& operator<<(const std::span<T>& vec) {
        if (!is_enabled) {
            return *this;
        }

        std::cout << "{";
        for (int i = 0; i < vec.size() - 1; i++) {
            std::cout << vec[i] << ", ";
        }
        std::cout << vec[vec.size() - 1] << "}";

        if (is_colored) {
            is_colored = false;
        }
        return *this;
    } // End of 'operator<<' function

    /* Outputing std::span with bool values function.
     * ARGUMENTS:
     *   - span to print:
     *       const std::span<bool> vec;
     * RETURNS:
     *   (logger_rec& ) reference to this logger_rec.
     */
    logger_rec& operator<<(const std::span<bool>& vec) {
        if (!is_enabled) {
            return *this;
        }

        std::cout << "{";
        for (int i = 0; i < vec.size() - 1; i++) {
            std::cout << (vec[i] ? "true" : "false") << ", ";
        }
        std::cout << (vec[vec.size() - 1] ? "true" : "false") << "}";

        if (is_colored) {
            is_colored = false;
        }
        return *this;
    } // End of 'operator<<' function

    /* Outputing string function.
     * ARGUMENTS:
     *   - string to print:
     *       std::string str;
     * RETURNS:
     *   (logger_rec& ) reference to this logger_rec.
     */
    logger_rec& operator<<(const std::string& str) {
        if (!is_enabled) {
            return *this;
        }
        std::cout << str;
        if (is_colored) {
            is_colored = false;
        }
        return *this;
    } // End of 'operator<<' function

    /* Outputing color setting string function.
     * ARGUMENTS:
     *   - setted color string to print:
     *       detail::logger_str str;
     * RETURNS:
     *   (logger_rec& ) reference to this logger_rec.
     */
    logger_rec& operator<<(const detail::logger_str str) {
        if (!is_enabled) {
            return *this;
        }
        std::cout << str;
        if (is_colored) {
            is_colored = false;
        }
        return *this;
    } // End of 'operator<<' function

    /* Outputing string function.
     * ARGUMENTS:
     *   - string to print:
     *       const char* chs;
     * RETURNS:
     *   (logger_rec& ) reference to this logger_rec.
     */
    logger_rec& operator<<(const char* chs) {
        if (!is_enabled) {
            return *this;
        }
        std::cout << chs;
        if (is_colored) {
            is_colored = false;
        }
        return *this;
    } // End of 'operator<<' function

    /* Change foreground color of output function.
     * ARGUMENTS:
     *   - new foreground color:
     *       color new_color;
     * RETURNS:
     *   (logger_rec& ) reference to this logger_rec.
     */
    logger_rec& operator>>(const color new_color) {
        color save_back = GetBackColor();
        std::cout << SetColor(new_color, save_back);
        return *this;
    } // End of 'operator>>' function

    /* Outputing float function.
     * ARGUMENTS:
     *   - value to print:
     *       float f;
     * RETURNS:
     *   (logger_rec& ) reference to this logger_rec.
     */
    logger_rec& operator<<(const float f) {
        if (!is_enabled) {
            return *this;
        }
        std::cout << f;
        if (is_colored) {
            is_colored = false;
        }
        return *this;
    } // End of 'operator<<' function

    /* Outputing double function.
     * ARGUMENTS:
     *   - value to print:
     *       double d;
     * RETURNS:
     *   (logger_rec& ) reference to this logger_rec.
     */
    logger_rec& operator<<(const double d) {
        if (!is_enabled) {
            return *this;
        }
        std::cout << d;
        if (is_colored) {
            is_colored = false;
        }
        return *this;
    } // End of 'operator<<' function

    /* Outputing int function.
     * ARGUMENTS:
     *   - value to print:
     *       int i;
     * RETURNS:
     *   (logger_rec& ) reference to this logger_rec.
     */
    logger_rec& operator<<(const int i) {
        if (!is_enabled) {
            return *this;
        }
        std::cout << i;
        if (is_colored) {
            is_colored = false;
        }
        return *this;
    } // End of 'operator<<' function

    /* Outputing bool function.
     * ARGUMENTS:
     *   - value to print:
     *       bool b;
     * RETURNS:
     *   (logger_rec& ) reference to this logger_rec.
     */
    logger_rec& operator<<(const bool b) {
        if (!is_enabled) {
            return *this;
        }
        if (b) {
            std::cout << "true";
        } else {
            std::cout << "false";
        }
        if (is_colored) {
            is_colored = false;
        }
        return *this;
    } // End of 'operator<<' function

    /* Outputing single char value function.
     * ARGUMENTS:
     *   - single char to print:
     *       const char ch;
     * RETURNS:
     *   (logger_rec& ) reference to this logger_rec.
     */
    logger_rec& operator<<(const char ch) {
        if (!is_enabled) {
            return *this;
        }
        std::cout << ch;
        if (is_colored) {
            is_colored = false;
        }
        return *this;
    } // End of 'operator<<' function

    /* Outputing std::endl function.
     * ARGUMENTS:
     *   - function of print:
     *       std::ostream& ((*func)(std::ostream& ));
     * RETURNS:
     *   (logger_rec& ) reference to logger_rec.
     */
    logger_rec& operator<<(std::ostream& ((*func)(std::ostream& ))) {
        if (!is_enabled) {
            return *this;
        }  
        std::cout << std::endl;
        if (is_colored) {
            is_colored = false;
        }        
        return *this;
    } // End of 'operator<<' function

    /* Outputing nullptr function.
     * ARGUMENTS:
     *   - nullptr:
     *       const std::nullptr_t null_value;
     * RETURNS:
     *   (logger_rec& ) reference to logger_rec.
     */
    logger_rec& operator<<(const std::nullptr_t null_value) {
        if (!is_enabled) {
            return *this;
        }  
        std::cout << "nullptr";
        if (is_colored) {
            is_colored = false;
        }        
        return *this;
    } // End of 'operator<<' function

    /* Outputing pointer function.
     * ARGUMENTS:
     *   - pointer to print:
     *       const T* ptr;
     * RETURNS:
     *   (logger_rec& ) reference to this logger_rec.
     */
    template<typename T>
    logger_rec& operator<<(const T* ptr) {
        if (!is_enabled) {
            return *this;
        }

        if (ptr == nullptr) {
            std::cout << "nullptr";
        } else {
            std::cout << ptr;
        }

        if (is_colored) {
            is_colored = false;
        }
        return *this;
    } // End of 'operator<<' function

    /* Outputing std::map function.
     * ARGUMENTS:
     *   - map to print:
     *       const std::map<T1, T2> vec;
     * RETURNS:
     *   (logger_rec& ) reference to this logger_rec.
     */
    template<typename T1, typename T2>
    logger_rec& operator<<(const std::map<T1, T2>& map) {
        if (!is_enabled) {
            return *this;
        }

        std::cout << "{";
        int i = 0;
        for (auto& elem : map) {
            if (i == map.size() - 1) {
                *this << "[" << elem.first << ", " << elem.second << "]";
                continue;    
            }
            *this << "[" << elem.first << ", " << elem.second << "], ";
            i++;
        }
        std::cout << "}";

        if (is_colored) {
            is_colored = false;
        }
        return *this;
    } // End of 'operator<<' function

}; // End of 'logger_rec' class */

/* 'logger_fatal' handle class */
class logger_fatal : public logger_base
{
public:
    /* Class default constructor */
    logger_fatal() : logger_base() {
    } // End of 'logger_fatal' function

    /* Class destructor */
    ~logger_fatal() {
    } // End of '~logger_fatal' function

    /* Outputing string function.
     * ARGUMENTS:
     *   - string to print:
     *       std::string str;
     * RETURNS:
     *   (logger_fatal& ) reference to this logger.
     */
    logger_fatal& operator<<(const std::string& str) {
        std::cout << std::endl;
        Time();
        std::cout << SetColor(kFatalNameFore, kFatalNameBack);
        std::cout << "|FATAL ERROR|";
        std::cout << SetColor(kFatalTextFore, kFatalTextBack);
        std::cout << " > ";
        std::cout << str << std::endl;
        std::cout << SetDef();
        throw std::runtime_error(str);
        return *this;
    } // End of 'operator<<' function

    /* Outputing string function.
     * ARGUMENTS:
     *   - string to print:
     *       const char* chs;
     * RETURNS:
     *   (logger_fatal& ) reference to this logger.
     */
    logger_fatal& operator<<(const char* chs) {
        std::cout << std::endl;
        Time();
        std::cout << SetColor(kFatalNameFore, kFatalNameBack);
        std::cout << "|FATAL ERROR|";
        std::cout << SetColor(kFatalTextFore, kFatalTextBack);
        std::cout << " > ";
        std::cout << chs << std::endl;
        std::cout << SetDef();
        throw std::runtime_error(chs);
        return *this;
    } // End of 'operator<<' function

}; // End of 'logger_fatal' class */

/* 'logger_output' handle class */
class logger_output : public logger_base
{
private:
    bool is_new_line_ = true;
    std::string name_;
    std::string sub_name_ = "";
    const color* fore_color_;
    const color* back_color_ = colors_arrays::kDefaultBack;
    const color* text_color_ = colors_arrays::kDefaultFore;

    bool is_enabled_ = true;

    logger_rec logger_rec_;
public:
    /* Class default constructor */
    logger_output() : name_(""), fore_color_(colors_arrays::kDefaultFore), back_color_(colors_arrays::kDefaultBack), text_color_(colors_arrays::kDefaultFore), sub_name_("") {
    } // End of 'logger_output' function

    /* Class constructor.
     * ARGUMENTS:
     *   - name of output:
     *       std::string str;
     *   - output colors:
     *       const color* fore, back, text;
     *   - flag for starting output from new line:
     *       bool is_n_line;
     *   - flag for debug only output:
     *       bool is_only_debug;
     */
    logger_output(std::string str, const color* fore = colors_arrays::kDefaultFore, const color* back = colors_arrays::kDefaultBack, const color* text = colors_arrays::kDefaultFore, bool is_n_line = true, bool is_only_debug = false)
        : is_new_line_(is_n_line), name_(str), fore_color_(fore), back_color_(back), text_color_(text), sub_name_("") {
        if (is_only_debug) {
            is_enabled_ = false;
        }
        #ifdef _DEBUG
        is_enabled_ = true;
        #endif // _DEBUG
        logger_rec_.is_enabled = is_enabled_;
    } // End of 'logger_output' function

    /* Class constructor.
     * ARGUMENTS:
     *   - name of output:
     *       const char* chs;
     *   - output colors:
     *       const color* fore, back, text;
     *   - flag for starting output from new line:
     *       bool is_n_line;
     *   - flag for debug only output:
     *       bool is_only_debug;
     */
    logger_output(const char* chs, const color* fore = colors_arrays::kDefaultFore, const color* back = colors_arrays::kDefaultBack, const color* text = colors_arrays::kDefaultFore, bool is_n_line = true, bool is_only_debug = false)
        : is_new_line_(is_n_line), fore_color_(fore), back_color_(back), text_color_(text), sub_name_("") {
        name_ = chs;

        if (is_only_debug) {
            is_enabled_ = false;
        }
        #ifdef _DEBUG
        is_enabled_ = true;
        #endif // _DEBUG
        logger_rec_.is_enabled = is_enabled_;
    } // End of 'logger_output' function

    /* Class constructor.
     * ARGUMENTS:
     *   - name of output:
     *       std::string str;
     *   - output colors:
     *       const color fore, back, text;
     *   - flag for starting output from new line:
     *       bool is_n_line;
     *   - flag for debug only output:
     *       bool is_only_debug;
     */
    logger_output(std::string str, const color fore = colors_arrays::kDefaultFore[current_theme_index], const color back = colors_arrays::kDefaultBack[current_theme_index], const color text = colors_arrays::kDefaultFore[current_theme_index], bool is_n_line = true, bool is_only_debug = false)
        : is_new_line_(is_n_line), name_(str), sub_name_("") {
        color new_colors[kThemesNumber];
        for (int i = 0; i < kThemesNumber; i++) {
            new_colors[i] = fore;
        }
        fore_color_ = new_colors;

        for (int i = 0; i < kThemesNumber; i++) {
            new_colors[i] = back;
        }
        back_color_ = new_colors;

        for (int i = 0; i < kThemesNumber; i++) {
            new_colors[i] = text;
        }
        text_color_ = new_colors;

        if (is_only_debug) {
            is_enabled_ = false;
        }
        #ifdef _DEBUG
        is_enabled_ = true;
        #endif // _DEBUG
        logger_rec_.is_enabled = is_enabled_;
    } // End of 'logger_output' function

    /* Class constructor.
     * ARGUMENTS:
     *   - name of output:
     *       const char* chs;
     *   - output colors:
     *       const color fore, back, text;
     *   - flag for starting output from new line:
     *       bool is_n_line;
     *   - flag for debug only output:
     *       bool is_only_debug;
     */
    logger_output(const char* chs, const color fore = colors_arrays::kDefaultFore[current_theme_index], const color back = colors_arrays::kDefaultBack[current_theme_index], const color text = colors_arrays::kDefaultFore[current_theme_index], bool is_n_line = true, bool is_only_debug = false)
        : is_new_line_(is_n_line), sub_name_("") {
        color new_colors[kThemesNumber];
        for (int i = 0; i < kThemesNumber; i++) {
            new_colors[i] = fore;
        }
        fore_color_ = new_colors;

        for (int i = 0; i < kThemesNumber; i++) {
            new_colors[i] = back;
        }
        back_color_ = new_colors;

        for (int i = 0; i < kThemesNumber; i++) {
            new_colors[i] = text;
        }
        text_color_ = new_colors;

        name_ = chs;

        if (is_only_debug) {
            is_enabled_ = false;
        }
        #ifdef _DEBUG
        is_enabled_ = true;
        #endif // _DEBUG
        logger_rec_.is_enabled = is_enabled_;
    } // End of 'logger_output' function

    /* Add subname type of output function.
     * ARGUMENTS:
     *   - new name:
     *       const char* chs;
     * RETURNS:
     *   (logger_output& ) reference to this logger_output.
     */
    logger_output& operator>>(const char* chs) {
        sub_name_ = chs;
        return *this;
    } // End of 'operator>>' function

    /* Change foreground color of output function.
     * ARGUMENTS:
     *   - new foreground color:
     *       const color new_color;
     * RETURNS:
     *   (logger_rec& ) reference to final logger_rec.
     */
    logger_rec& operator>>(const color new_color) {
        return ((*this) << "" >> new_color);
    } // End of 'operator>>' function

    /* Add subname type of output function.
     * ARGUMENTS:
     *   - new name:
     *       const std::string str;
     * RETURNS:
     *   (logger_output& ) reference to this logger_output.
     */
    logger_output& operator>>(const std::string str) {
        sub_name_ = str;
        return *this;
    } // End of 'operator>>' function

    /* Outputing name of type of output function.
     * ARGUMENTS: None.
     * RETURNS: None.
     */
    void OutputName() {
        std::cout << SetDef();
        if (is_new_line_ && name_ != "") {
            if (!new_line_disabled) {
                std::cout << std::endl;
            }
            Time();
        } else if (is_new_line_ && !new_line_disabled) {
            std::cout << std::endl;
        }
        if (name_ != "") {
            std::cout << SetColor(fore_color_[current_theme_index], back_color_[current_theme_index]);
            std::cout << "<|" << name_ << "|";
            if (sub_name_ != "") {
                std::cout << "->[" << sub_name_ << "]";
                sub_name_ = "";
            }
            std::cout << ">";
        }
        std::cout << SetDef();
        if (is_new_line_ && name_ != "") {
            std::cout << " | ";
            std::cout << SetColor(text_color_[current_theme_index], colors_arrays::kDefaultBack[current_theme_index]);
        }
    } // End of 'OutputName' function

    /* Outputing std::vector function.
     * ARGUMENTS:
     *   - vector to print:
     *       const std::vector<T> vec;
     * RETURNS:
     *   (logger_rec& ) reference to logger_rec.
     */
    template<typename T>
    logger_rec& operator<<(const std::vector<T>& vec) {
        if (!is_enabled_) {
            return logger_rec_;
        }
        OutputName();

        std::cout << "{";
        for (int i = 0; i < vec.size() - 1; i++) {
            std::cout << vec[i] << ", ";
        }
        std::cout << vec[vec.size() - 1] << "}";

        return logger_rec_;
    } // End of 'operator<<' function

    /* Outputing std::vector with bool values function.
     * ARGUMENTS:
     *   - vector to print:
     *       const std::vector<bool> vec;
     * RETURNS:
     *   (logger_rec& ) reference to logger_rec.
     */
    logger_rec& operator<<(const std::vector<bool>& vec) {
        if (!is_enabled_) {
            return logger_rec_;
        }
        OutputName();

        std::cout << "{";
        for (int i = 0; i < vec.size() - 1; i++) {
            std::cout << (vec[i] ? "true" : "false") << ", ";
        }
        std::cout << (vec[vec.size() - 1] ? "true" : "false") << "}";

        return logger_rec_;
    } // End of 'operator<<' function

    /* Outputing std::span function.
     * ARGUMENTS:
     *   - span to print:
     *       const std::span<T> vec;
     * RETURNS:
     *   (logger_rec& ) reference to logger_rec.
     */
    template<typename T>
    logger_rec& operator<<(const std::span<T>& vec) {
        if (!is_enabled_) {
            return logger_rec_;
        }
        OutputName();

        std::cout << "{";
        for (int i = 0; i < vec.size() - 1; i++) {
            std::cout << vec[i] << ", ";
        }
        std::cout << vec[vec.size() - 1] << "}";

        return logger_rec_;
    } // End of 'operator<<' function

    /* Outputing std::span with bool values function.
     * ARGUMENTS:
     *   - span to print:
     *       const std::span<bool> vec;
     * RETURNS:
     *   (logger_rec& ) reference to logger_rec.
     */
    logger_rec& operator<<(const std::span<bool>& vec) {
        if (!is_enabled_) {
            return logger_rec_;
        }
        OutputName();

        std::cout << "{";
        for (int i = 0; i < vec.size() - 1; i++) {
            std::cout << (vec[i] ? "true" : "false") << ", ";
        }
        std::cout << (vec[vec.size() - 1] ? "true" : "false") << "}";

        return logger_rec_;
    } // End of 'operator<<' function

    /* Outputing string function.
     * ARGUMENTS:
     *   - string to print:
     *       const char* chs;
     * RETURNS:
     *   (logger_rec& ) reference to logger_rec.
     */
    logger_rec& operator<<(const char* chs) {
        if (!is_enabled_) {
            return logger_rec_;
        }
        OutputName();
        std::cout << chs;
        return logger_rec_;
    } // End of 'operator<<' function

    /* Outputing color setting string function.
     * ARGUMENTS:
     *   - setted color string to print:
     *       detail::logger_str str;
     * RETURNS:
     *   (logger_rec& ) reference to logger_rec.
     */
    logger_rec& operator<<(const detail::logger_str str) {
        if (!is_enabled_) {
            return logger_rec_;
        }
        color save_back = GetBackColor();
        color save_fore = GetForeColor();
        OutputName();
        std::cout << str;
        std::cout << SetDef();
        if (str.is_back && str.is_fore) {
            std::cout << SetColor(save_fore, save_back);
        } else if (str.is_back) {
            std::cout << SetBackColor(save_back);
        } else if (str.is_fore) {
            std::cout << SetForeColor(save_fore);
        }
        return logger_rec_;
    } // End of 'operator<<' function

    /* Outputing string function.
     * ARGUMENTS:
     *   - string to print:
     *       std::string str;
     * RETURNS:
     *   (logger_rec& ) reference to logger_rec.
     */
    logger_rec& operator<<(const std::string str) {
        if (!is_enabled_) {
            return logger_rec_;
        }
        OutputName();
        std::cout << str;
        return logger_rec_;
    } // End of 'operator<<' function

    /* Outputing int value function.
     * ARGUMENTS:
     *   - value to print:
     *       int i;
     * RETURNS:
     *   (logger_rec& ) reference to logger_rec.
     */
    logger_rec& operator<<(const int i) {
        if (!is_enabled_) {
            return logger_rec_;
        }
        OutputName();
        std::cout << i;
        return logger_rec_;
    } // End of 'operator<<' function

    /* Outputing double value function.
     * ARGUMENTS:
     *   - value to print:
     *       double d;
     * RETURNS:
     *   (logger_rec& ) reference to logger_rec.
     */
    logger_rec& operator<<(const double d) {
        if (!is_enabled_) {
            return logger_rec_;
        }
        OutputName();
        std::cout << d;
        return logger_rec_;
    } // End of 'operator<<' function

    /* Outputing float value function.
     * ARGUMENTS:
     *   - value to print:
     *       float f;
     * RETURNS:
     *   (logger_rec& ) reference to logger_rec.
     */
    logger_rec& operator<<(const float f) {
        if (!is_enabled_) {
            return logger_rec_;
        }
        OutputName();
        std::cout << f;
        return logger_rec_;
    } // End of 'operator<<' function

    /* Outputing bool value function.
     * ARGUMENTS:
     *   - value to print:
     *       bool b;
     * RETURNS:
     *   (logger_rec& ) reference to logger_rec.
     */
    logger_rec& operator<<(const bool b) {
        if (!is_enabled_) {
            return logger_rec_;
        }
        OutputName();
        if (b) {
            std::cout << "true";
        } else {
            std::cout << "false";
        }
        return logger_rec_;
    } // End of 'operator<<' function

    /* Outputing single char value function.
     * ARGUMENTS:
     *   - single char to print:
     *       const char ch;
     * RETURNS:
     *   (logger_rec& ) reference to logger_rec.
     */
    logger_rec& operator<<(const char ch) {
        if (!is_enabled_) {
            return logger_rec_;
        }
        OutputName();
        std::cout << ch;
        return logger_rec_;
    } // End of 'operator<<' function

    /* Outputing std::endl function.
     * ARGUMENTS:
     *   - function of print:
     *       std::ostream& ((*func)(std::ostream& ));
     * RETURNS:
     *   (logger_rec& ) reference to logger_rec.
     */
    logger_rec& operator<<(std::ostream& ((*func)(std::ostream& ))) {
        if (!is_enabled_) {
            return logger_rec_;
        }
        OutputName();
        std::cout << std::endl;
        return logger_rec_;
    } // End of 'operator<<' function

    /* Outputing nullptr function.
     * ARGUMENTS:
     *   - nullptr to print:
     *       const std::nullptr_t null_value;
     * RETURNS:
     *   (logger_rec& ) reference to logger_rec.
     */
    logger_rec& operator<<(const std::nullptr_t null_value) {
        if (!is_enabled_) {
            return logger_rec_;
        }
        OutputName();
        std::cout << "nullptr";
        return logger_rec_;
    } // End of 'operator<<' function

    /* Outputing pointer function.
     * ARGUMENTS:
     *   - pointer to print:
     *       const T* ptr;
     * RETURNS:
     *   (logger_rec& ) reference to this logger_rec.
     */
    template<typename T>
    logger_rec& operator<<(const T* ptr) {
        if (!is_enabled_) {
            return logger_rec_;
        }
        OutputName();

        if (ptr == nullptr) {
            std::cout << "nullptr";
        } else {
            std::cout << ptr;
        }

        return logger_rec_;
    } // End of 'operator<<' function

    /* Outputing std::map function.
     * ARGUMENTS:
     *   - map to print:
     *       const std::map<T1, T2> vec;
     * RETURNS:
     *   (logger_rec& ) reference to this logger_rec.
     */
    template<typename T1, typename T2>
    logger_rec& operator<<(const std::map<T1, T2>& map) {
        if (!is_enabled_) {
            return logger_rec_;
        }
        OutputName();
        
        std::cout << "{";
        int i = 0;
        for (auto& elem : map) {
            if (i == map.size() - 1) {
                logger_rec_ << "[" << elem.first << ", " << elem.second << "]";
                continue;    
            }
            logger_rec_ << "[" << elem.first << ", " << elem.second << "], ";
            i++;
        }
        std::cout << "}";

        return logger_rec_;
    } // End of 'operator<<' function

}; // End of 'logger_output' class */

/* 'logger_console' handle class */
class logger_console
{
    inline static bool is_console_created_ = false;
public:
    /* Class default constructor */
    logger_console() {
        if (is_console_created_) {
            return;
        }
        is_console_created_ = true;
        if (detail::CreateConsole()) {
            std::cout << logger_base::SetColor(colors_arrays::kTimeFore[current_theme_index], colors_arrays::kDefaultBack[current_theme_index]);
            std::time_t t_c = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
            std::cout << std::put_time(std::localtime(&t_c), "[%d.%m.%Y %H:%M:%S]") << "<LOGGER CREATED>\n" << logger_base::SetDef();
        }
    } // End of 'logger_console' function

    /* Class destructor */
    ~logger_console() {
        if (!is_console_created_) {
            return;
        }
        is_console_created_ = false;
        detail::DestroyConsole();
    } // End of '~logger_console' function
}; // End of 'logger_console' class */

inline logger_console console_;

inline logger_fatal fatal; // Fatal error output (with terminating)

inline logger_output info    = logger_output("INFO",    colors_arrays::kDefaultFore, colors_arrays::kInfoBack,    colors_arrays::kDefaultFore, true);
inline logger_output error   = logger_output("ERROR",   colors_arrays::kDefaultFore, colors_arrays::kErrorBack,   colors_arrays::kDefaultFore, true);
inline logger_output warning = logger_output("WARNING", colors_arrays::kWarningFore, colors_arrays::kWarningBack, colors_arrays::kDefaultFore, true);
inline logger_output sys     = logger_output("SYSTEM",  colors_arrays::kDefaultFore, colors_arrays::kSysBack,     colors_arrays::kDefaultFore, true);
inline logger_output out     = logger_output("",        colors_arrays::kDefaultFore, colors_arrays::kDefaultBack, colors_arrays::kDefaultFore, true);
inline logger_output line    = logger_output("",        colors_arrays::kDefaultFore, colors_arrays::kDefaultBack, colors_arrays::kDefaultFore, false);
inline logger_output test    = logger_output("TEST",    colors_arrays::kDefaultFore, colors_arrays::kTestBack,    colors_arrays::kDefaultFore, true);

/* Output for debug mode only */
inline logger_output debug_info    = logger_output("INFO (DEBUG)",    colors_arrays::kDefaultFore, colors_arrays::kInfoBack,    colors_arrays::kDefaultFore, true,  true);
inline logger_output debug_error   = logger_output("ERROR (DEBUG)",   colors_arrays::kDefaultFore, colors_arrays::kErrorBack,   colors_arrays::kDefaultFore, true,  true);
inline logger_output debug_warning = logger_output("WARNING (DEBUG)", colors_arrays::kWarningFore, colors_arrays::kWarningBack, colors_arrays::kDefaultFore, true,  true);
inline logger_output debug_sys     = logger_output("SYSTEM (DEBUG)",  colors_arrays::kDefaultFore, colors_arrays::kSysBack,     colors_arrays::kDefaultFore, true,  true);
inline logger_output debug_out     = logger_output("",                colors_arrays::kDefaultFore, colors_arrays::kDefaultBack, colors_arrays::kDefaultFore, true,  true);
inline logger_output debug_line    = logger_output("",                colors_arrays::kDefaultFore, colors_arrays::kDefaultBack, colors_arrays::kDefaultFore, false, true);
inline logger_output debug_test    = logger_output("TEST (DEBUG)",    colors_arrays::kDefaultFore, colors_arrays::kTestBack,    colors_arrays::kDefaultFore, true,  true);

inline const char endl = '\n'; // Analog of `std::endl`

// --- Logger namespace functions ---

/* Change logger output colors function.
 * ARGUMENTS:
 *   - foreground and background colors (RGB in color pack 0xRRGGBB):
 *       + color fore, back;
 * 
 * RETURNS:
 *   (detail::logger_str) escape sequence that sets the color.
 */
inline detail::logger_str SetColor(color fore, color back = colors_arrays::kDefaultBack[current_theme_index]) {
    return logger_base::SetColor(fore, back);
} // End of 'SetColor' function

/* Change logger foreground color function.
 * ARGUMENTS:
 *   - foreground color (RGB in color pack 0xRRGGBB):
 *       + color fore;
 * 
 * RETURNS:
 *   (detail::logger_str) escape sequence that sets the color.
 */
inline detail::logger_str SetForeColor(color fore) {
    return logger_base::SetForeColor(fore);
} // End of 'SetForeColor' function

/* Change logger background color function.
 * ARGUMENTS:
 *   - background color (RGB in color pack 0xRRGGBB):
 *       + color fore;
 * 
 * RETURNS:
 *   (detail::logger_str) escape sequence that sets the color.
 */
inline detail::logger_str SetBackColor(color back) {
    return logger_base::SetBackColor(back);
} // End of 'SetBackColor' function

/* Get logger foreground color function.
 * ARGUMENTS: None.
 * RETURNS:
 *   (color) current foreground color.
 */
inline color GetForeColor() {
    return logger_base::GetForeColor();
} // End of 'GetForeColor' function

/* Get logger background color function.
 * ARGUMENTS: None.
 * RETURNS:
 *   (color) current background color.
 */
inline color GetBackColor() {
    return logger_base::GetBackColor();
} // End of 'GetBackColor' function

/* Set logger default colors function.
 * ARGUMENTS: None.
 * RETURNS:
 *   (detail::logger_str) escape sequence that sets the color.
 */
inline detail::logger_str SetDef() {
    return logger_base::SetDef();
} // End of 'SetDef' function

/* Set logger default background color function.
 * ARGUMENTS: None.
 * RETURNS:
 *   (detail::logger_str) escape sequence that sets the color.
 */
inline detail::logger_str SetDefBack() {
    return logger_base::SetDefBack();
} // End of 'SetDefBack' function

/* Set logger default foreground color function.
 * ARGUMENTS: None.
 * RETURNS:
 *   (detail::logger_str) escape sequence that sets the color.
 */
inline detail::logger_str SetDefFore() {
    return logger_base::SetDefFore();
} // End of 'SetDefFore' function

/* Outputing time function.
 * ARGUMENTS: None.
 * RETURNS: None.
 */
inline void Time() {
    logger_base::Time();
} // End of 'Time' function

/* Outputing string function.
 * ARGUMENTS:
 *   - string to print:
 *       + std::string str;
 *   - color of text:
 *       + color new_fore_color;
 *   - color of background:
 *       + color new_back_color;
 * 
 * RETURNS: None.
 */
inline void Log(std::string str, color fore, color back = colors_arrays::kDefaultBack[current_theme_index]) {
    logger_base::Log(str, fore, back);
} // End of 'Log' function

/* Set logger color theme function.
 * ARGUMENTS:
 *   - theme index
 *       +int theme_index;
 * 
 * RETURNS: None.
 */
inline void SetTheme(int theme_index = 0) {
    current_theme_index = ((theme_index % kThemesNumber) + kThemesNumber) % kThemesNumber;
    logger_base::SetDef();
} // End of 'SetTheme' function.

/* Set logger color theme function.
 * ARGUMENTS:
 *   - theme index
 *       + int theme_index;
 * 
 * RETURNS: None.
 */
inline void SetColorTheme(int theme_index = 0) {
    SetTheme(theme_index);
} // End of 'SetColorTheme' function

/* Get logger color theme name function.
 * ARGUMENTS:
 *   - theme index
 *       +int theme_index;
 * 
 * RETURNS:
 *   (std::string) theme name.
 */
inline std::string GetThemeName(int theme_index = 0) {
    int cur_theme_index = theme_index % kThemesNumber;
    switch (cur_theme_index)
    {
        case themes::kDefaultTheme:
            return "Default";
        case themes::kTAMColors:
            return "CGSG TAM colors";
        case themes::kDracula:
            return "Dracula";
        case themes::kGruvboxDark:
            return "Gruvbox dark";
        case themes::kMonokai:
            return "Monokai";
        case themes::kNord:
            return "Nord";
        case themes::kSolarizedLight:
            return "Solarized light";
        case themes::kVSCodeDark:
            return "VS Code Dark+";
        case themes::kCatppuccinMocha:
            return "Catppuccin Mocha";
        case themes::kCyberpunk:
            return "Cyberpunk";
        default:
            return "Unknown theme!";
    }
} // End of 'GetThemeName' function.

/* Get logger color theme name function.
 * ARGUMENTS:
 *   - theme index
 *       +int theme_index;
 * 
 * RETURNS:
 *   (std::string) theme name.
 */
inline std::string GetColorThemeName(int theme_index = 0) {
    return GetThemeName(theme_index);
} // End of 'GetColorThemeName' function.

/* Disable new lines in logger outputs function.
 * ARGUMENTS: None.
 * RETURNS: None.
 */
inline void DisableNewLine() {
    new_line_disabled = true;
} // End of 'DisableNewLine' function.

/* Enable new lines in logger outputs function.
 * ARGUMENTS: None.
 * RETURNS: None.
 */
inline void EnableNewLine() {
    new_line_disabled = false;
} // End of 'EnableNewLine' function.

/* Disable showing time in logger outputs function.
 * ARGUMENTS: None.
 * RETURNS: None.
 */
inline void HideTime() {
    show_time = false;
} // End of 'HideTime' function.

/* Enable showing time in logger outputs function.
 * ARGUMENTS: None.
 * RETURNS: None.
 */
inline void ShowTime() {
    show_time = true;
} // End of 'ShowTime' function.

} // namespace logr

#endif /* LOG_LOGGER_H_ */
