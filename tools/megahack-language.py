"""Build a desktop Mega Hack language file from its translation project's langs folder."""
import argparse
import json
import re
from pathlib import Path

def load(path):
    obj = json.loads(path.read_text(encoding="utf-8-sig"))
    if not isinstance(obj, dict) or not all(isinstance(v, str) for v in obj.values()):
        raise ValueError(f"Expected a flat language file: {path}")
    return obj

def normalize(text):
    return " ".join(text.split()).lower()

def merge(english, korean):
    translations = {}
    source = Path(__file__).resolve().parents[1] / "src" / "megahack-strings.inc"
    for line in source.read_text(encoding="utf-8").splitlines():
        if line.startswith("{MegaUI, "):
            key, text = json.loads("[" + line[len("{MegaUI, "):-2] + "]")
            if key in translations or key != normalize(key) or not text:
                raise ValueError(f"Invalid or duplicate key: {key}")
            translations[key] = text
    merged = dict(korean)
    missing = []
    for key, original in english.items():
        if key.startswith("__"):
            continue
        prior = korean.get(key, "")
        # Only fill empty or still-English values and explicitly reviewed Korean phrases.
        value = translations.get(normalize(prior or original), prior)
        if not value.strip() or re.findall(r"\{[^}]*\}", original) != re.findall(r"\{[^}]*\}", value):
            missing.append(key)
        else:
            merged[key] = value
    if missing:
        raise ValueError("Check missing translations or format arguments: " + ", ".join(missing))
    return merged

if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("langs", type=Path)
    parser.add_argument("output", type=Path)
    args = parser.parse_args()
    english, korean = [load(args.langs / f"{code}.json") for code in ("en-GB", "ko-KR")]
    result = merge(english, korean)
    with args.output.open("x", encoding="utf-8") as f:
        json.dump(result, f, ensure_ascii=False, indent=2)
        f.write("\n")
    print(f"{len(result)} entries, {sum(not korean.get(k) for k in english)} filled, "
          f"{sum(bool(korean.get(k)) and korean[k]!=v for k,v in result.items())} revised")
