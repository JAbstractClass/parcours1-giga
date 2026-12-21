"""Exportiert das Blender-Modell fuer das Dashboard (modell/parcours1.glb, Draco-komprimiert).
  /Applications/Blender.app/Contents/MacOS/Blender -b blender/murmelbahn_parcours1_v3.blend --python tools/modell_export.py
Extras je Teil: s = Bauschritt, k = Bahnsegment, b = Ast hinter einer Weiche. Szene: bahn = Segmente + Titel der Schritte."""
import bpy, json, os, re, importlib.util
R = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..")
spec = importlib.util.spec_from_file_location("design", os.path.join(R, "blender", "design_v3.py"))
d = importlib.util.module_from_spec(spec); spec.loader.exec_module(d)
AST = {"linie_links": "w1", "steil75": "w1", "65": "w1", "U64": "w1", "67": "w1",
       "zurueck_hinten": "w2", "U_hinten": "w2", "steil_links": "w2", "W1_links": "h1", "W1_J": "h2"}
TITEL = {s.get("titel"): s["name"] for s in d.SEGMENTE if s["typ"] != "element"}
for o in list(bpy.data.objects):
    st = next((int(m.group(1)) for c in o.users_collection if (m := re.match(r"Schritt (\d+)", c.name))), None)
    # Kette und Kugeln bewegt das Dashboard selbst
    if o.type != "MESH" or st is None or o.name.startswith(("Kugel ", "Kette (", "Mitnehmer")):
        bpy.data.objects.remove(o); continue
    for k in list(o.keys()): del o[k]
    o["s"] = st
    if o.name in TITEL:
        o["k"] = TITEL[o.name]
    # auch Halter und Stuetzen gehoeren zum Ast ihrer Schiene
    ast = next((AST[n] for t, n in TITEL.items() if t and n in AST and o.name.startswith(t)), None)
    if ast: o["b"] = ast
sc = bpy.context.scene
sc["bahn"] = json.dumps({"seg": {s["name"]: [[round(v, 1) for v in p] for p in s["pts"]] for s in d.SEGMENTE if s["typ"] != "element"},
                         "titel": d.TITEL}, separators=(",", ":"))
bpy.ops.export_scene.gltf(filepath=os.path.join(R, "modell", "parcours1.glb"), export_format="GLB", export_extras=True,
    export_cameras=False, export_lights=False, export_yup=True, export_normals=True, export_texcoords=False, export_apply=True,
    export_animations=False, export_draco_mesh_compression_enable=True, export_draco_mesh_compression_level=7,
    export_draco_position_quantization=13, export_draco_normal_quantization=8)
