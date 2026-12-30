# Frequently Asked Questions

[中文](FAQ.md)

#### How to install?
Simply clone the repo and include header files.
```bash
git clone https://github.com/PCwqyy/PCLib.git
git clone https://gitee.com/pcwqyy/PClib.git
```
Example:
```cpp
#include"/Utility/Ansi.hpp"
```
Please add `-I /path/to/pclib/src` into compiling arguments.

#### Is there documentation?
Actually, yes.

PClib's documentation is written in comments in Doxygen format. However, the author has not yet found a satisfactory way to extract it into standalone Markdown documentation. ~~Please let me look into it a bit more—~~

#### How is AI used in this project?
It is used for the following purposes:
- Code review and robustness assurance
- Partial text translation
- English spelling and grammar checking
- Writing test cases

Nearly all code is typed by hand. ~~The author wants to experience the beauty of old-school programming~~

#### How to contribute?

Any contribution is welcome! You can get involved by:
1. Submitting issues to report bugs or propose new features
2. Submitting pull requests to fix problems
3. Improving the documentation (it's coming soon >_<)
~~Basically, anything goes~~

#### About the author?
The author is a Chinese high school senior (and an atheist)  who is not so good at English, so please forgive him when you find that he made some stupid mistakes (commonly misspellings).

~~Maybe I sound too formal to native speakers. If so, I apologize - it's just how we were taught English in Chinese high schools.~~

#### So, how the hell did version numbering work?

- For **release versions**:
  - Use the format `1.X.Y`
  - `X` = major version number
  - `Y` = minor version number; if `Y` is 0, it is omitted
  - Example: `1.2` `1.1.7`

- For **pre-release versions**  
  Add `rcZ` after `1.X.Y`

- For **snapshot versions**:
  - Use the format `YYvZZX` ~~inspired by Mojang's scheme~~
  - `YY` = year (two digits)
  - `ZZ` = major snapshot number within the year
  - `X` = minor snapshot number within the major snapshot
    - Assigned alphabetically (a, b, c, ...)
    - If the snapshot is broken or non‑runnable, mark it with `q`, `qq`, `q3`, `q4`, ... (such snapshots usually do not include a README)
  - Examples: `24v3a`, `25v15e`, `26v1q`, `24v5qq`, `24v5q5`

#### Why are some items in the feature list italicized?
Either they aren't robust enough to be really usable, or they aren't finished yet.
~~Simply put, they're there to pad the list~~