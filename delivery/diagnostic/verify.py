"""Native production-helper tests and diagnostic source-scope checks."""
from pathlib import Path
import re
import subprocess
ROOT = Path(__file__).resolve().parents[2]
HERE = Path(__file__).resolve().parent
BASE = 'e796fe36f897cb6f47de17c3d39a4e4fa4b7c2ce'
subprocess.run(['C:/DevCache/mingw64/bin/g++.exe', '-std=c++17', '-Wall', '-Wextra', '-Werror', '-static',
                str(HERE / 'test_led.cc'), '-o', str(HERE / 'test_led.exe')], check=True)
subprocess.run([str(HERE / 'test_led.exe')], check=True)
before = subprocess.check_output(['git', '-C', str(ROOT), 'show', f'{BASE}:firmware-bluetooth/src/main.cc']).decode()
after = (ROOT / 'firmware-bluetooth/src/main.cc').read_text()
# Existing transport calls must not be added, dropped or reordered.
pattern = r'\b(?:bt_[a-zA-Z0-9_]+|settings_[a-zA-Z0-9_]+|usbd_[a-zA-Z0-9_]+|hid_device_[a-zA-Z0-9_]+)\s*\('
assert re.findall(pattern, before) == re.findall(pattern, after), 'transport call sequence changed'
assert '// load_config(buffer);' in after
changed = subprocess.check_output(['git', '-C', str(ROOT), 'diff', '--name-only', BASE, '--', 'firmware', 'firmware-bluetooth', '.github']).decode().splitlines()
assert set(changed) <= {'firmware-bluetooth/src/main.cc', 'firmware-bluetooth/src/diagnostic_led.h', 'firmware-bluetooth/build.sh'}, changed
assert 'DT_NODELABEL(led1)' in after and 'diagnostic_progress(diagnostic::Phase::REPORT)' in after
assert after.count('gpio_pin_set_dt(&led0, diagnostic::red(state, now))') == 1
print('DIAGNOSTIC_CHECKS_PASS')
