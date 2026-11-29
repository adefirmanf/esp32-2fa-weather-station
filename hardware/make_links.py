# Rebuild one-click web links after editing case.scad or board.tsx:  python3 make_links.py
import json, gzip, base64, pathlib
here = pathlib.Path(__file__).parent
def enc(obj): return base64.b64encode(gzip.compress(json.dumps(obj).encode())).decode()
scad = (here / "case/case.scad").read_text()
tsx = (here / "pcb/board.tsx").read_text()
links = {}
for part in ["assembly", "top", "bottom", "knob"]:
    src = scad.replace('PART = "assembly";', f'PART = "{part}";')
    links[f"case_{part}"] = "https://openscad.ochafik.com/#" + enc({
        "params": {"activePath": "/case.scad", "sources": [{"path": "/case.scad", "content": src}],
                   "features": ["lazy-union"], "exportFormat2D": "svg", "exportFormat3D": "stl"},
        "view": {"layout": {"mode": "multi", "editor": True, "viewer": True, "customizer": False},
                 "color": "#2a7d8c", "showAxes": True}})
links["pcb"] = "https://tscircuit.com/editor#data:application/gzip;base64," + enc({"index.tsx": tsx})
(here / "links.json").write_text(json.dumps(links, indent=2))
print({k: len(v) for k, v in links.items()})
