"""Verify the asset bank used by the checked-in gameplay assembly."""
import hashlib
import json
from pathlib import Path

root = Path(__file__).resolve().parents[1]
contract = json.loads((root / "gameplay/asset-contract.json").read_text())
for name in ("voice-bank/voices.h", "voice-bank/voices.bin"):
    digest = hashlib.sha256((root / ".build" / name).read_bytes()).hexdigest()
    if digest != contract[name]:
        raise SystemExit(f"{name} differs from the gameplay assembly asset contract.")
print("PASS gameplay assembly asset contract")
