# logger
Header-only C++20 crossplatform console logger with 10 built-in themes and a simple stream-like API.

## Features
- Header-only lib
- 10 built-in color themes (Default, CGSG TAM, VS Code Dark+, Dracula, Solarized Light, Monokai, Gruvbox Dark, Nord, Catppuccin Mocha, Cyberpunk)
- Stream-like API: `logr::info << "text" << logr::endl;`
- Colored output on Windows and Linux
- Optional debug-only outputs (`logr::debug_*`) compiled out in release
- Fatal errors throw `std::runtime_error` (killing programm, hehe)

## Requirements
- C++20 (uses `<format>`)
- CMake >= 3.24
- Linux or Windows

## Installation

### As a subdirectory (FetchContent)

```cmake
include(FetchContent)

FetchContent_Declare(
    logger
    GIT_REPOSITORY https://github.com/ivan-itmo-se/logger.git
    GIT_TAG v1.0.0
)
FetchContent_MakeAvailable(logger)

target_link_libraries(your_app PRIVATE logger::logger)
```

## Usage

```cpp
#include <log/logger.h>

int main() {
    logr::sys << "System message";
    logr::info << "Some info";
    logr::warning << "Something might be wrong";
    logr::error << "Something failed";
    logr::out << "Just output" << logr::endl;

    // Change theme at runtime
    logr::SetTheme(logr::themes::kDracula);
    logr::info << "Now in Dracula";

    // Custom colors
    logr::info << logr::SetColor(0xFF0000, 0x000000) << "red on black" << logr::SetDef();

    return 0;
}
```

**More examples are in `examples/example.cpp`**

## Available outputs
| Logger type | Purpose |
|---|---|
| `logr::info` | Informational messages |
| `logr::warning` | Warnings |
| `logr::error` | Errors |
| `logr::sys` | System messages |
| `logr::test` | Test output |
| `logr::out` | Plain output (no printing name, no timestamp) |
| `logr::line` | Output no previous line (no newline, no timestamp) |
| `logr::fatal` | Fatal errors — prints and throws `std::runtime_error` |
| `logr::debug_*` | Same as above, but compiled out in release builds |

- **All outputs except `logr::line` are starting from new strings. If you need, it can be disabled(and enabled back) by using `logr::DisableNewLine()`(`logr::EnableNewLine()` for unabling)**

- **All outputs except `logr::line` and `logr::out` output time in beginning. If you need, it can be disabled(and enabled back) by using `logr::HideTime()`(`logr::ShowTime()` for unabling)**

## Available features

### Stream-like output

All outputs (`logr::info`, `logr::error`, `logr::out`, …) support `operator<<` for the following types:

| Type | Example |
|---|---|
| `std::string` | `logr::info << std::string("text");` |
| `const char*` | `logr::info << "text";` |
| `char` | `logr::info << 'x';` |
| `int` | `logr::info << 42;` |
| `float` | `logr::info << 3.14f;` |
| `double` | `logr::info << 3.14;` |
| `bool` | `logr::info << true;` (prints `true` / `false`) |
| pointer | `logr::info << ptr;` (prints address) |
| `nullptr` | `logr::info << nullptr;` (prints `nullptr`) |
| `std::vector` | `logr::info << std_vec;` (print `{first, ..., last}`)|
| `std::span` | `logr::info << std_span;` (print `{first, ..., last}`)|
| `std::map` | `logr::info << std_map;` (print `{[index, value], ...}`)|
| `std::endl` | `logr::info << std::endl;` |
| `logr::endl` | `logr::info << logr::endl;` (same as `'\n'`) |
| `detail::logger_str`(see the doc below) | `logr::info << logr::SetColor(0xFF0000);` |

### Setting colors

**There are three equivalent ways to color text.**

#### 1. `logr::SetColor(...)` - setting colors (foreground + background)

**Colors are packed as `0xRRGGBB`.**

```cpp
logr::info << logr::SetColor(0xFF0000, 0x000000) << "red on black";
logr::info << logr::SetDef() << "back to default";
```

- `logr::SetColor(fore, back)` — change foreground and background colors.
- `logr::SetForeColor(fore)` — change only foreground, keep current background.
- `logr::SetBackColor(back)` — change only background, keep current foreground.
- `logr::SetDef()` — reset both to the current theme defaults.
- `logr::SetDefFore()` — reset only foreground.
- `logr::SetDefBack()` — reset only background.

```cpp
logr::info << logr::SetForeColor(0x00FF00) << "green text";
logr::info << logr::SetBackColor(0x222222) << "dark background";
logr::info << logr::SetDefFore() << "default foreground";
logr::info << logr::SetDefBack() << "default background";
logr::info << logr::SetDef() << "fully default";
```

All of these functions return special type (`detail::logger_str`), so they also work with `std::cout` directly:

```cpp
std::cout << logr::SetColor(0x00FF00, 0x000000) << "green\n" << logr::SetDef();
```

> **Note:** `SetForeColor` / `SetBackColor` remember which channel they change. When streamed through a logger output (e.g. `logr::info`), the previous foreground/background is restored after the escape sequence is printed — so the body of the message keeps the logger's theme colors.

#### 2. Compact changing foreground color (`... >> color ...`)

Logger outputting overload `operator>>` to accept a `color` directly. This is equivalent to `<< logr::SetForeColor(color)` and is the most compact form.

```cpp
logr::info << "normal" >> 0xFF0000 << " red text";
logr::info << "normal" >> 0x00FF00 << " green text";
```

#### 3. Low-level escape sequence

If you need the raw escape sequence as a `std::string` (e.g. to pass to another library), `SetColor(...).str` holds it:

```cpp
std::string esc = logr::SetColor(0xFF0000, 0x000000).str;
```

### Getting current colors

```cpp
logr::color fg = logr::GetForeColor();
logr::color bg = logr::GetBackColor();
```

Both return the color last set by `SetColor` / `SetForeColor` / `SetBackColor` / `SetDef*`.

### One-shot color output

`logr::Log(str, fore, back = default_back)` prints a string with the given colors, then restores the default foreground:

```cpp
logr::Log("hello", 0x00FF00, 0x000000);
```

### Time stamp

`logr::Time()` prints `[dd.mm.yyyy hh:mm:ss]` in the theme's time color, followed by `SetDef()`. All tagged outputs (`logr::info`, `logr::warning`, …) call it automatically at the start of a new line.

```cpp
logr::line << logr::Time() << " - manual timestamp";
```

### Theme management

```cpp
logr::SetTheme(logr::themes::kDracula); // switch theme
logr::SetColorTheme(logr::themes::kNord); // same as SetTheme

int idx  = logr::current_theme_index; // current theme index
int cnt  = logr::kThemesNumber; // number of themes (10)

std::string name = logr::GetThemeName(logr::themes::kMonokai); // "Monokai"
std::string name2 = logr::GetColorThemeName(logr::current_theme_index); // return "Nord"
```

`SetTheme` normalizes the index (`-1` -> `kCyberpunk`, `11` -> `Default`).

**After switching, `SetDef()` is called automatically, so the next output uses the new theme's default colors.**

## Themes

```cpp
logr::SetTheme(logr::themes::kDefaultTheme);    // soft dark blue
logr::SetTheme(logr::themes::kTAMColors);       // high-contrast dark (from PML30 CGSG TAM project)
logr::SetTheme(logr::themes::kVSCodeDark);      // VS Code Dark+ colors
logr::SetTheme(logr::themes::kDracula);         // purple-tinted dark
logr::SetTheme(logr::themes::kSolarizedLight);  // warm cream, light
logr::SetTheme(logr::themes::kMonokai);         // warm dark, vivid accents
logr::SetTheme(logr::themes::kGruvboxDark);     // warm retro dark
logr::SetTheme(logr::themes::kNord);            // cool arctic dark
logr::SetTheme(logr::themes::kCatppuccinMocha); // pastel dark, low contrast
logr::SetTheme(logr::themes::kCyberpunk);       // neon high-contrast dark
```

## License
Let it be MIT.  
[LICENSE](LICENSE).