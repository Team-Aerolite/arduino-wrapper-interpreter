#!/usr/bin/env python3
import argparse, re, pathlib, sys

DEFAULT_FN_MAP = {
  "setupPwmPin": "pwm_utils_mega2560.ino",
  "setPwmFrequencyMega": "pwm_utils_mega2560.ino",
  "writePwmValue": "pwm_utils_mega2560.ino",
  "readAdcInputs": "channel_helpers.ino",
  "printAdcValues": "channel_helpers.ino",
}

ARDUINO_BUILTINS = set("pinMode digitalWrite digitalRead analogWrite analogRead delay millis micros attachInterrupt detachInterrupt tone noTone shiftIn shiftOut pulseIn".split())
CALL_RE = re.compile(r'(?<![#\w])([A-Za-z_]\w*)\s*\(')

def find_undefined_calls(src):
  calls = set(m.group(1) for m in CALL_RE.finditer(src))
  calls -= {"if","for","while","switch","setup","loop","return","sizeof","min","max","Serial"}
  calls -= ARDUINO_BUILTINS
  return calls

def ensure_include(src):
  if "#include <Arduino.h>" in src or '#include "Arduino.h"' in src:
    return src
  return '\n' + src

def main():
  ap = argparse.ArgumentParser()
  ap.add_argument("input")
  ap.add_argument("-o", "--output", required=True)
  ap.add_argument("--snippets", default="./snippets")
  args = ap.parse_args()

  src_path = pathlib.Path(args.input)
  out_path = pathlib.Path(args.output)
  snip_dir = pathlib.Path(args.snippets)

  src = src_path.read_text(encoding="utf-8")

  used = find_undefined_calls(src)
  to_inject = []
  used_snips = set()

  for fn in sorted(used):
    if fn in DEFAULT_FN_MAP:
      fname = DEFAULT_FN_MAP[fn]
      if fname not in used_snips:
        used_snips.add(fname)
        p = snip_dir / fname
        if p.exists():
          to_inject.append(p.read_text(encoding="utf-8"))
        else:
          print(f"[WARN] Missing snippet for {fn}: {p}", file=sys.stderr)

  src = ensure_include(src)
  if to_inject:
    src = src + "\n\n// ===== Wrapper-Injected Implementations =====\n\n" + "\n\n".join(to_inject) + "\n"

  out_path.write_text(src, encoding="utf-8")
  print(f"Wrote {out_path}")

if __name__ == "__main__":
  main()
