# PClib

<div style="text-align: center;">

[English](ReadMe-EN.md) | [中文](ReadMe.md) 

<!-- 快照 blueviolet，正式版 green -->
![lang](https://img.shields.io/badge/Standard-C++23-yellow?logo=cplusplus)
![version](https://img.shields.io/badge/Version-1.2.2-green)
[![github](https://img.shields.io/badge/Github-PClib-blue?&logo=github)](https://github.com/PCwqyy/PCLib)
[![gitee](https://img.shields.io/badge/Gitee-PClib-red?logo=gitee&color=%23C71D23)](https://gitee.com/pcwqyy/PClib)

</div>

This is a personal C++ library with an assortment of miscellaneous features.

## Features
- *Text interface and terminal tools*
- Color and ANSI control
- String and Unicode handling
- File and stream operations
- ANSI escape
- JSON data structures
- Containers and algorithms
- Various utility classes
- *Math support*
- Exception handling
- *(Experimental) Strong/weak type interconversion*
- (Windows) TCP communication
- (Windows) Console extensions
- And more...

## Install
See in [FAQ](./doc/FAQ-EN.md#how-to-contribute)
## Demonstrantions
See [here](./demo/).
## Contact
Email: w123567910@outlook.com  
Blogs: [www.cnblogs.com/PCwqyy](https://www.cnblogs.com/PCwqyy)
## License
The project uses [MIT License](https://opensource.org/licenses/MIT).
## FAQ
Click [here](./doc/FAQ-EN.md)
# PClib 1.2.2 Release
- Chainable stream views
- Chainable file streams
- JSON object container
- JSON serializer/parser
- Reflection-based interconversion between weak and strong JSON types ![lang](https://img.shields.io/badge/Experimental-C++26-yellow?logo=cplusplus)

### In development...
~~Yes, I changed my mind again~~
| Feature | Planned Version | Sublibrary |
|-|-|-|
| HTTP library (linked with curl) | 1.2.3 | Network |
| Refactor the TCP library | 1.2.3 | Network |
| Modularize all libraries | 1.2.4 | - |
| Clean up obsolete classes in legacy libraries | 1.2.4 | Container |
| Harden legacy components | 1.2.4 | Container |
| Refactor the Command library with reference to Minecraft source code | 1.2.5 | Container |
| Refactor the TUI library into a DOM structure | 1.3 | TUI |

# Change Log
[History](./doc/ChangeLogHistory-EN.md)

## 26v1a
- Significantly revised [`Exception.hpp`](./src/Exception.hpp)  
Now supports streaming, mandatory handling, type inheritance, and more.
## 26v2a
- Split the TUI header files
- Extracted [`StrUtils.hpp`](./src/Utility/StrUtils.hpp)  
- Improved error handling in [`Color.hpp`](./src/Container/Color.hpp)  
- Modified [`Exception.hpp`](./src/Exception.hpp)  
  Now supports type inheritance, allowing multiple types to be caught simultaneously
### New Demo: [Color](./demo/Color/)
- Demonstrates how to use the `Color` class

## 26v3a
- Removed `Multinclude.hpp`
- Refactored [`File.hpp`](./src/Utility/File.hpp)
- Improved the constant lookup class [`EnumLookup`](./src/Utility/EnumLookup.hpp)

Currently, [`File.hpp`](./src/Utility/File.hpp) is untested. The TUI is temporarily broken due to changes in [`EnumLookup`](./src/Utility/EnumLookup.hpp) and will be fixed in the next snapshot.

## 26v4a
Well, I'm going to put off fixing the TUI library...
### Renamed `Unicode.hpp` → `Unicodes.hpp`
- Refactored [`Unicodes.hpp`](./src/Utility/Unicodes.hpp): added conversions between UTF-8, UTF-16, and UTF-32, compatibility with `std::format`, and resolved cross-platform output issues
- Planning to write [`Meta.hpp`](./src/Experimental/Meta.hpp), which will use the C++26 reflection library

## 26v5a
- **Removed `VarSet.hpp`, `Sortting.hpp`, `IO.hpp`, and the fragile containers in [`Containers.hpp`](./src/Container/Containers.hpp) that can be replaced by the standard library**
- **Removed `Window.hpp`, because I never want to deal with WinAPI again**
- Modified `Meta.hpp`
- Added [`demo/Demos`](./demo/Demos/) for lightweight demos
- [`File.hpp`](./src/Utility/File.hpp) has completed initial testing
- **Removed all relative `#include`s, switched to absolute path addressing**
# 1.2.1
Congratulations! 1.2.1 is finally released  
~~The first major release of my senior year of high school~~
## 26v6a
- Introduced [`Json.hpp`](./src/Experimental/Json.hpp), which includes a reflection serializer; the serialization part has been implemented so far
## 26v7a
- Modified most interface names in [`Json.hpp`](./src/Experimental/Json.hpp) and added JSON styling options
## 26v8a
- Renamed `Json.hpp` to [`Weak.hpp`](./src/Experimental/Weak.hpp)
- Added [`Json.hpp`](./src/Container/Json.hpp), containing the JSON DOM class `pc::json::Value`
- ~~The implementation in [`Weak.hpp`](./src/Experimental/Weak.hpp) is planned to be changed to convert arbitrary types into `pc::json::Value` and wrap them as `Weak` class objects~~ Finished
- **Added the `pc::` namespace to [`Color`](./src/Container/Color.hpp) and [`strutil::`](./src/Utility/StrUtils.hpp)**
## 26v9a
- **Removed all macros from [`Exception.hpp`](./src/Exception.hpp) and replaced them with `constexpr` constants**  
  Renaming rule: `pcXPT_XXXX` -> `pc::xpt::XXXX`
- Moved the details and constants from `pc::Exception` into the `pc::exception` (alias: `pc::xpt`) namespace, while retaining the original `pc::Excetion` and `pc::Exeptioner` interfaces
## 26v10a
- Added the `pc::json::BasicValue` class as the base class of `pc::json::Value` and `pc::json::Weak`
- Changed the implementation in [`Weak.hpp`](./src/Experimental/Weak.hpp) to convert arbitrary types into `pc::json::Weak`
## 26v11a
- **Brought [`EnumLookup.hpp`](./src/Utility/EnumLookup.hpp) into the `pc` namespace**
- **Renamed all constants in `pc::file::Mode`**
- **Rewrote [`StrUtils.hpp`](./src/Utility/StrUtils.hpp)**, adding support for UTF-16 & UTF-32
- **Renamed all `pc::unicode::UTFxxtoxx`-series functions to `UTFtoxx`**, and added the function `Convert<TpFrom, TpTo>`
### New file [`Stream.hpp`](./src/Container/Stream.hpp)
- Contains view versions of many `std::ios`-derived classes, with all interfaces wrapped as chainable
- Planning to change the implementation of [`File.hpp`](./src/Utility/File.hpp) next
- ~~[TODO] No comments yet~~ Completed
## 26v12a
- Completed testing for [`Stream.hpp`](./src/Container/Stream.hpp) and filled in the comments
## 26v13a
- Rewrote the parsing part in [`Ansi.hpp`](./src/Utility/Ansi.hpp)
- Fixed errors in [`Color.hpp`](./src/Container/Color.hpp)
### New file [`Parser.hpp`](./src/Utility/Parser.hpp)
- Utility streaming parser base class, intended to be inherited from
## 26v14a
- Added `unicode::Parse(str)` for parsing strings containing `\uXXXX`
### New file [`TestLib.hpp`](./src/TestLib.hpp)
- PCLib testing library!  
~~Honestly, shouldn't this have existed long ago?~~
- Provides test-related functionality in the form of macros, such as timing, error handling, result comparison, etc.
## 26v15a
- JSON parser  
  Interface: `BasicValue::FromJson(str)`
- Changed the interface for JSON values when holding tuples or dictionaries
## 26v15b
- Updated some demos to adapt to the new interfaces so they work correctly
## 26v16a
- Completed weak-to-strong conversion (the `pc::json::ToXXX` series)
- Completed stress testing for `Json` and `Weak`
- Renamed the JSON parser interface `BasicValue::FromJson(str)` → `Decode(str)`  
  Added the JSON serializer interface `Encode(val)``
## 26v17a
- Completed the `File` refactoring
# 1.2.2
On the last day of 2026, we release! 1.2.2!  
Here are the new features: chainable stream views, file streams, JSON container and serializer/parser, and reflection-based interconversion between weak and strong JSON types.
<!--记得改徽章的版本！-->