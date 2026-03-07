# 📋 Log Parser Studio

A Qt6 desktop application for parsing structured log files using visual regex pipelines.

> 🤖 **AI-Assisted Development** — This project was built through human–AI collaboration: ideas, requirements, and design decisions were driven by the author; the implementation was largely carried out by [GitHub Copilot](https://github.com/features/copilot).

## ✨ Features

- 🧩 **Visual Regex Builder** — click candidate blocks (Literal, Timestamp, Number, Topic, Whitespace, Separator, etc.) to assemble a regex pipeline visually
- 🔄 **Reverse Regex Parse** — paste a raw regex into the editor, and the pipeline / readable pattern auto-populate
- 🔍 **Live Preview** — loaded log lines are highlighted in real-time as you build the regex
- 🎯 **Show Matches Only** — filter the preview to display only matched lines
- 📊 **Dynamic Columns** — the parsed output table only shows columns that have actual data
- 💾 **CSV Export** — export parsed results to CSV with only the columns present in the data
- 📁 **Profile Save/Load** — save and restore rule configurations as JSON profiles
- ⚙️ **Unit Normalization** — optional field-level unit conversion (deg/s ↔ rad/s, g ↔ m/s², etc.)
- 📋 **Copy Regex** — copy the generated regex to the clipboard with one click; the readable pattern can be restored from any copied regex by pasting it back into the expression area

## 🖼️ Screenshot

![Log Parser Studio](misc/example_screenshot.png)

## 📦 Requirements

- **Qt 6** (tested with 6.10.2)
- **CMake** ≥ 3.16
- **C++17** compiler (Clang, GCC, MSVC)

## 🔨 Build

```bash
mkdir build && cd build
cmake .. -DCMAKE_PREFIX_PATH=/path/to/Qt/6.x.x/macos   # adjust for your Qt install
cmake --build .
```

On macOS with Qt installed at the default location:

```bash
cmake .. -DCMAKE_PREFIX_PATH=~/Qt/6.10.2/macos
cmake --build .
./LogParserStudio
```

## 🚀 Usage

1. 📂 **Open a log file** — click *Open Log* in the toolbar and select a `.log` or `.txt` file
2. 🧱 **Build a regex** — use the candidate buttons on the left panel to add blocks to the pipeline:
   - 🔤 **Literal** — exact text match (e.g. `IMU:`)
   - ⏱️ **Timestamp** — captures a numeric timestamp into a named group `(?<timestamp>...)`
   - 🔢 **Number** — captures a number, optionally with a name (e.g. `ax`, `gy`)
   - 🏷️ **Topic** — captures a topic string (e.g. `IMU`, `GNSS`)
   - ⬜ **Whitespace** — matches `\s+`
   - ➖ **Separator** — matches a character with optional surrounding whitespace
   - ❓ **Optional Group** — wraps content in `(?:...)?`
   - ✏️ **Custom Regex** — insert any raw regex fragment
3. 👀 **Preview matches** — the center panel highlights matched lines in yellow as you edit
4. ▶️ **Parse** — click *Parse* to extract structured data from all matched lines
5. 📊 **View results** — the right panel shows a table with dynamically detected columns
6. 📤 **Export** — click *Export CSV* to save parsed data to a CSV file
7. 💾 **Save profile** — click *Save Profile* to export your rule as a reusable JSON config

### 📋 Pasting a Regex

You can also paste an existing regex directly into the *Regex Expression* text area at the bottom of the left panel. The pipeline chips and readable pattern will automatically reconstruct from the pasted regex.

### 📋 Copying the Regex & Restoring the Readable Pattern

Click the **Copy Regex** button (next to the expression area) to copy the current generated regex to the clipboard. When you later paste that regex back into the expression area — on the same session or a different one — the app reverse-parses it and fully restores both the pipeline chips and the human-readable pattern, so you never lose context.

## 🗂️ Project Structure

```
LogParser/
├── CMakeLists.txt
├── app/                    # 🏠 Application entry point and main window
├── core/                   # ⚙️ Business logic (parsing, regex, export, normalization)
├── models/                 # 📊 Qt model for the parsed data table
├── widgets/                # 🖼️ UI components (rule builder, log preview, parse output)
└── test_data/              # 🧪 Sample log files for testing
```

## 📖 Example: Parsing BSP IMU Log

The included `test_data/bsp_imu_log.txt` contains simulated BSP/IMU log lines like:

```
[1.000] IMU: acc= 0.0052 -0.0038  9.8012  gyro= 0.0012 -0.0008  0.0003
[1.001] IMU: acc= 0.0061 -0.0042  9.8025  gyro= 0.0015 -0.0006  0.0001
```

### Step-by-step

1. 📂 **Open** → select `test_data/bsp_imu_log.txt`
2. 🧱 **Build the pipeline** by clicking these blocks in order:

   | # | Block Type | Value | Description |
   |---|-----------|-------|-------------|
   | 1 | Literal | `[` | Opening bracket |
   | 2 | Timestamp | *(empty)* | Captures `(?<timestamp>...)` |
   | 3 | Literal | `]` | Closing bracket |
   | 4 | Whitespace | | Matches `\s+` |
   | 5 | Topic | `IMU` | Captures `(?<topic>IMU)` |
   | 6 | Literal | `: acc=` | Field label |
   | 7 | Whitespace | | Space before value |
   | 8 | Number | `ax` | Captures `(?<ax>...)` |
   | 9 | Whitespace | | |
   | 10 | Number | `ay` | Captures `(?<ay>...)` |
   | 11 | Whitespace | | |
   | 12 | Number | `az` | Captures `(?<az>...)` |
   | 13 | Whitespace | | |
   | 14 | Literal | `gyro=` | Field label |
   | 15 | Whitespace | | |
   | 16 | Number | `gx` | Captures `(?<gx>...)` |
   | 17 | Whitespace | | |
   | 18 | Number | `gy` | Captures `(?<gy>...)` |
   | 19 | Whitespace | | |
   | 20 | Number | `gz` | Captures `(?<gz>...)` |

3. The generated regex will be:

   ```
   \[(?<timestamp>[-+]?\d+(?:\.\d+)?)\]\s+(?<topic>IMU):\s+acc=\s+(?<ax>[-+]?\d+(?:\.\d+)?)\s+(?<ay>[-+]?\d+(?:\.\d+)?)\s+(?<az>[-+]?\d+(?:\.\d+)?)\s+gyro=\s+(?<gx>[-+]?\d+(?:\.\d+)?)\s+(?<gy>[-+]?\d+(?:\.\d+)?)\s+(?<gz>[-+]?\d+(?:\.\d+)?)
   ```

4. ▶️ Click **Parse** — the right panel shows a table with columns: `topic`, `timestamp`, `ax`, `ay`, `az`, `gx`, `gy`, `gz`
5. 📤 Click **Export CSV** to save results

### 💡 Quick alternative

Instead of building the pipeline step by step, you can paste the regex above directly into the *Regex Expression* text area — the pipeline chips will auto-populate.

## ⚖️ License

This project's source code is released under the **MIT License** — see [LICENSE](LICENSE) for details.

### Third-party: Qt Framework

This application is built with the [Qt Framework](https://www.qt.io/), which is available under the **GNU Lesser General Public License v3 (LGPLv3)**. If you distribute a compiled binary of this application, you must comply with the Qt LGPL terms, which include:

- Making it possible for end users to relink the application against a modified version of Qt
- Providing a copy of or a link to the Qt LGPL license text

Qt may alternatively be used under a **commercial Qt license** if you have purchased one from The Qt Company.

For more details see the [Qt Licensing page](https://www.qt.io/licensing/).
