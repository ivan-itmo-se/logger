# logger
Header-only C++20 crossplatform console logger with 10 built-in themes and a simple stream-like API.

## Features
- Header-only lib
- 10 built-in color themes (Default, CGSG TAM, VS Code Dark+, Dracula, Solarized Light, Monokai, Gruvbox Dark, Nord, Catppuccin Mocha, Cyberpunk)
- Stream-like API: `log::info << "text" << log::endl;`
- Colored output on Windows and Linux
- Optional debug-only outputs (`log::debug_*`) compiled out in release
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
    log::sys << "System message";
    log::info << "Some info";
    log::warning << "Something might be wrong";
    log::error << "Something failed";
    log::out << "Just output" << log::endl;

    // Change theme at runtime
    log::SetTheme(log::themes::kDracula);
    log::info << "Now in Dracula";

    // Custom colors
    log::info << log::SetColor(0xFF0000, 0x000000) << "red on black" << log::SetDef();

    return 0;
}
```

**More examples are in `examples/example.cpp`**

## Available outputs
| Logger type | Purpose |
|---|---|
| `log::info` | Informational messages |
| `log::warning` | Warnings |
| `log::error` | Errors |
| `log::sys` | System messages |
| `log::test` | Test output |
| `log::out` | Plain output (no printing name, no timestamp) |
| `log::line` | Output no previous line (no newline, no timestamp) |
| `log::fatal` | Fatal errors — prints and throws `std::runtime_error` |
| `log::debug_*` | Same as above, but compiled out in release builds |

**All outputs except log::line are starting from new strings. If you need, it can be disabled(and unabled back) by using `log::DisableNewLine()`(`log::UnableNewLine()` for unabling)**

## Available features

### Stream-like output

All outputs (`log::info`, `log::error`, `log::out`, …) support `operator<<` for the following types:

| Type | Example |
|---|---|
| `std::string` | `log::info << std::string("text");` |
| `const char*` | `log::info << "text";` |
| `char` | `log::info << 'x';` |
| `int` | `log::info << 42;` |
| `float` | `log::info << 3.14f;` |
| `double` | `log::info << 3.14;` |
| `bool` | `log::info << true;` (prints `true` / `false`) |
| `std::endl` | `log::info << std::endl;` |
| `log::endl` | `log::info << log::endl;` (same as `'\n'`) |
| `detail::logger_str`(see the doc below) | `log::info << log::SetColor(0xFF0000);` |

### Setting colors

**There are three equivalent ways to color text.**

#### 1. `log::SetColor(...)` - setting colors (foreground + background)

**Colors are packed as `0xRRGGBB`.**

```cpp
log::info << log::SetColor(0xFF0000, 0x000000) << "red on black";
log::info << log::SetDef() << "back to default";
```

- `log::SetColor(fore, back)` — change foreground and background colors.
- `log::SetForeColor(fore)` — change only foreground, keep current background.
- `log::SetBackColor(back)` — change only background, keep current foreground.
- `log::SetDef()` — reset both to the current theme defaults.
- `log::SetDefFore()` — reset only foreground.
- `log::SetDefBack()` — reset only background.

```cpp
log::info << log::SetForeColor(0x00FF00) << "green text";
log::info << log::SetBackColor(0x222222) << "dark background";
log::info << log::SetDefFore() << "default foreground";
log::info << log::SetDefBack() << "default background";
log::info << log::SetDef() << "fully default";
```

All of these functions return special type (`detail::logger_str`), so they also work with `std::cout` directly:

```cpp
std::cout << log::SetColor(0x00FF00, 0x000000) << "green\n" << log::SetDef();
```

> **Note:** `SetForeColor` / `SetBackColor` remember which channel they change. When streamed through a logger output (e.g. `log::info`), the previous foreground/background is restored after the escape sequence is printed — so the body of the message keeps the logger's theme colors.

#### 2. Compact changing foreground color (`... >> color ...`)

Logger outputting overload `operator>>` to accept a `color` directly. This is equivalent to `<< log::SetForeColor(color)` and is the most compact form.

```cpp
log::info << "normal" >> 0xFF0000 << " red text";
log::info << "normal" >> 0x00FF00 << " green text";
```

#### 3. Low-level escape sequence

If you need the raw escape sequence as a `std::string` (e.g. to pass to another library), `SetColor(...).str` holds it:

```cpp
std::string esc = log::SetColor(0xFF0000, 0x000000).str;
```

### Getting current colors

```cpp
log::color fg = log::GetForeColor();
log::color bg = log::GetBackColor();
```

Both return the color last set by `SetColor` / `SetForeColor` / `SetBackColor` / `SetDef*`.

### One-shot color output

`log::Log(str, fore, back = default_back)` prints a string with the given colors, then restores the default foreground:

```cpp
log::Log("hello", 0x00FF00, 0x000000);
```

### Time stamp

`log::Time()` prints `[dd.mm.yyyy hh:mm:ss]` in the theme's time color, followed by `SetDef()`. All tagged outputs (`log::info`, `log::warning`, …) call it automatically at the start of a new line.

```cpp
log::line << log::Time() << " - manual timestamp";
```

### Theme management

```cpp
log::SetTheme(log::themes::kDracula); // switch theme
log::SetColorTheme(log::themes::kNord); // same as SetTheme

int idx  = log::current_theme_index; // current theme index
int cnt  = log::kThemesNumber; // number of themes (10)

std::string name = log::GetThemeName(log::themes::kMonokai); // "Monokai"
std::string name2 = log::GetColorThemeName(log::current_theme_index); // return "Nord"
```

`SetTheme` normalizes the index (`-1` -> `kCyberpunk`, `11` -> `Default`).

**After switching, `SetDef()` is called automatically, so the next output uses the new theme's default colors.**

## Themes

```cpp
log::SetTheme(log::themes::kDefaultTheme);    // soft dark blue
log::SetTheme(log::themes::kTAMColors);       // high-contrast dark (from PML30 CGSG TAM project)
log::SetTheme(log::themes::kVSCodeDark);      // VS Code Dark+ colors
log::SetTheme(log::themes::kDracula);         // purple-tinted dark
log::SetTheme(log::themes::kSolarizedLight);  // warm cream, light
log::SetTheme(log::themes::kMonokai);         // warm dark, vivid accents
log::SetTheme(log::themes::kGruvboxDark);     // warm retro dark
log::SetTheme(log::themes::kNord);            // cool arctic dark
log::SetTheme(log::themes::kCatppuccinMocha); // pastel dark, low contrast
log::SetTheme(log::themes::kCyberpunk);       // neon high-contrast dark
```

## License
Let it be MIT.  
[LICENSE](LICENSE).