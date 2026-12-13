"""Only validated data crosses from a model response to the renderer."""
import json
import math

KINDS = {"building", "tree", "lamp", "railing", "path", "pond", "pavilion", "bridge"}
DEMO = {
    "title": "Lakeside snow walk",
    "camera": [[-4, 0, -4, 18], [0, 3, 5, 19], [4, 8, 2, 19]],
    "objects": [
        {"kind": "path", "pos": [0, 4], "size": [13, .05, 21], "color": "#727e83"},
        {"kind": "pond", "pos": [10, 14], "size": [12, .02, 14], "color": "#3d6068"},
        {"kind": "railing", "pos": [4, 14], "size": [.17, 1, 14], "color": "#76583c"},
        {"kind": "building", "pos": [-4, 24], "size": [15, 7, 8], "color": "#ab7864"},
        {"kind": "building", "pos": [-1, 36], "size": [18, 13, 8], "color": "#83949e"},
        {"kind": "pavilion", "pos": [11, 20], "size": [5, 4, 5], "color": "#854440"},
        {"kind": "lamp", "pos": [3, 10], "size": [.2, 3.7, .2], "color": "#3c464c"},
        *({"kind": "tree", "pos": [x, z], "size": [3.4, h, 3.4], "color": "#475b4e"}
          for x, z, h in [(-7, 7, 8), (-6, 14, 7), (6, 18, 9), (-12, 22, 8), (4, 23, 7), (17, 14, 8)])
    ],
    "uncertainties": ["Fictional example, not a verified real location."]
}

def ranged(xs, count, low, high, label):
    if not isinstance(xs, list) or len(xs) != count:
        raise ValueError(f"{label}: expected {count} numbers")
    if any(type(v) not in (int, float) or not math.isfinite(v) or not low <= v <= high for v in xs):
        raise ValueError(f"{label}: values must be finite and within [{low}, {high}]")
    return xs

def validate(v):
    if not isinstance(v, dict):
        raise ValueError("scene must be a JSON object")
    cam, objs = v.get("camera"), v.get("objects")
    if not isinstance(cam, list) or not 2 <= len(cam) <= 8:
        raise ValueError("camera must have 2–8 keyframes")
    for i, a in enumerate(cam):
        ranged(a, 4, -120, 120, f"camera[{i}]")
        if math.hypot(a[0] - a[2], a[1] - a[3]) < 1:
            raise ValueError(f"camera[{i}] must look at a point at least 1 m away")
    if not isinstance(objs, list) or not 1 <= len(objs) <= 100:
        raise ValueError("objects must have 1–100 items")
    for i, a in enumerate(objs):
        if not isinstance(a, dict) or a.get("kind") not in KINDS:
            raise ValueError(f"objects[{i}]: unknown kind")
        ranged(a.get("pos"), 2, -100, 100, f"objects[{i}].pos")
        ranged(a.get("size"), 3, .02, 50, f"objects[{i}].size")
        color = a.get("color")
        if not isinstance(color, str) or len(color) != 7 or not color.startswith("#"):
            raise ValueError(f"objects[{i}].color: expected #RRGGBB")
        try:
            int(color[1:], 16)
        except ValueError:
            raise ValueError(f"objects[{i}].color: expected #RRGGBB") from None
    notes = v.get("uncertainties", [])
    if not isinstance(notes, list) or len(notes) > 15 or any(not isinstance(x, str) or len(x) > 300 for x in notes):
        raise ValueError("uncertainties must be a short list of strings")
    title = v.get("title", "Snowwalk")
    if not isinstance(title, str) or len(title) > 160:
        raise ValueError("invalid scene title")
    return {"title": title, "camera": cam, "objects": [{k: a[k] for k in ("kind", "pos", "size", "color")} for a in objs],
            "uncertainties": notes}

def model_json(raw):
    raw = raw.strip()
    if raw.startswith("```") and raw.endswith("```"):
        raw = raw.split("\n", 1)[1].rsplit("```", 1)[0]
    return validate(json.loads(raw))
