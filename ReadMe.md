# Arduino Wrapper Interpreter — Quick README

## What it does

Takes a **small “wrapper” sketch** (where you just call your modular functions) and generates a **full Arduino sketch** by injecting the needed function implementations from a **snippets** folder.

## Folder layout

```
arduino_wrapper_interpreter/
├─ wrapper_interpreter.py
├─ snippets/
│  ├─ pwm_utils_mega2560.ino         # setupPwmPin, setPwmFrequencyMega, writePwmValue
│  └─ channel_helpers.ino            # setPwmFrequency, initChannelOutputs, readAdcInputs, printAdcValues
├─ examples/
│  ├─ minimal_file1.ino              # your PWM-only example
│  └─ minimal_file2.ino              # your PWM+ADC example
└─ generated/                        # outputs go here
```

## Requirements

* Python 3.8+
* Arduino IDE (to open the generated `.ino`)

## Usage

From the `arduino_wrapper_interpreter` folder:

```bash
# Expand a small wrapper sketch into a full sketch
python wrapper_interpreter.py examples/minimal_file1.ino -o generated/full_file1.ino --snippets ./snippets

python wrapper_interpreter.py examples/minimal_file2.ino -o generated/full_file2.ino --snippets ./snippets
```

Open the produced file(s) in `generated/` with the Arduino IDE and upload.

## How it decides what to inject

* The script scans your wrapper sketch for function calls.
* For each known function name, it pulls in the matching snippet **once**.

Default mapping (edit inside `wrapper_interpreter.py`):

* `setupPwmPin`, `setPwmFrequencyMega`, `writePwmValue` → `snippets/pwm_utils_mega2560.ino`
* `readAdcInputs`, `printAdcValues` → `snippets/channel_helpers.ino`
