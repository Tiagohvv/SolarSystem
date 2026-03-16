import xml.etree.ElementTree as ET
import random

SPHERE = "assets/models/sphere.3d"

TORUS = "assets/models/torus.3d"

# Planet data: (name, orbit_radius, orbit_angle_step, size, moons, ring)
# moons: list of (orbit_radius, size)
# ring: (inner_scale, outer_scale, y_squish) or None
PLANETS = [
    ("mercury",  10.0,  0,    0.4,  [],                                  None),
    ("venus",    13.0,  40,   0.9,  [],                                  None),
    ("earth",   17.0,  80,   1.0,  [(2.0, 0.27)],                       None),
    ("mars",    21.0, 130,   0.55, [(1.5, 0.18), (1.8, 0.15)],          None),
    ("jupiter", 30.0, 200,   2.5,  [(3.5, 0.35), (4.0, 0.30), (4.5, 0.25)], None),
    ("saturn",  39.0, 260,   2.1,  [(3.6, 0.28), (4.4, 0.22)],          (3.5, 6.0, 1.52)),
    ("uranus",  47.0, 310,   1.6,  [(2.5, 0.20), (3.2, 0.18)],          (2.2, 3.8, 0.08)),
    ("neptune", 55.0, 350,   1.5,  [(2.8, 0.19)],                       None),
]

# Asteroid belt: between Mars (17) and Jupiter (26)
ASTEROID_COUNT   = 40
ASTEROID_BELT_INNER = 20.0
ASTEROID_BELT_OUTER = 23.0
ASTEROID_SIZE_MIN   = 0.08
ASTEROID_SIZE_MAX   = 0.22

random.seed(0)


def indent(elem, level=0):
    """Pretty-print indentation for ElementTree."""
    pad = "\n" + "  " * level
    if len(elem):
        if not elem.text or not elem.text.strip():
            elem.text = pad + "  "
        if not elem.tail or not elem.tail.strip():
            elem.tail = pad
        for child in elem:
            indent(child, level + 1)
            if not child.tail or not child.tail.strip():
              child.tail = pad
    else:
        if level and (not elem.tail or not elem.tail.strip()):
            elem.tail = pad
    if not level:
        elem.tail = "\n"


def fstr(v):
    return f"{v:.4f}"


def make_model(filename):
    models = ET.Element("models")
    model = ET.SubElement(models, "model")
    model.set("file", filename)
    return models


def make_sphere_group(scale_x, scale_y, scale_z, comment=None):
    """A group containing a sphere scaled to the given size."""
    group = ET.Element("group")
    if comment:
        group.append(ET.Comment(comment))
    transform = ET.SubElement(group, "transform")
    scale_el = ET.SubElement(transform, "scale")
    scale_el.set("x", fstr(scale_x))
    scale_el.set("y", fstr(scale_y))
    scale_el.set("z", fstr(scale_z))
    group.append(make_model(SPHERE))
    return group


def make_ring_group(inner_scale, outer_scale, y_squish):
    """
    A torus scaled to look like a planetary ring:
      - outer_scale controls the overall radius (X/Z)
      - inner_scale controls the tube thickness (scaled relative to outer)
      - y_squish flattens it on the Y axis so it looks like a disc
    The torus is generated vertically, so we rotate it 90° around X first
    to lay it flat, then scale it.
    """
    group = ET.Element("group")
    group.append(ET.Comment(" ring "))
    transform = ET.SubElement(group, "transform")
    # Rotate 90° around X to lay the vertical torus flat (horizontal)
    rotate_el = ET.SubElement(transform, "rotate")
    rotate_el.set("angle", "90")
    rotate_el.set("x", "1")
    rotate_el.set("y", "0")
    rotate_el.set("z", "0")
    scale_el = ET.SubElement(transform, "scale")
    # X/Z spread the ring out wide, Y squishes it flat
    scale_el.set("x", fstr(outer_scale))
    scale_el.set("y", fstr(outer_scale))
    scale_el.set("z", fstr(y_squish))
    group.append(make_model(TORUS))
    return group


def make_planet_group(name, orbit_radius, orbit_angle_deg, size, moons, ring=None):
    """
    Orbit pattern (same as the XML example):
      rotate by orbit_angle around Y  →  translate along X by orbit_radius
    That places the planet at angle orbit_angle_deg on a circle of radius orbit_radius.
    The planet mesh is then scaled by `size`.
    """
    group = ET.Element("group")
    group.append(ET.Comment(f" {name} "))

    transform = ET.SubElement(group, "transform")

    rotate = ET.SubElement(transform, "rotate")
    rotate.set("angle", fstr(orbit_angle_deg))
    rotate.set("x", "0")
    rotate.set("y", "1")
    rotate.set("z", "0")

    translate = ET.SubElement(transform, "translate")
    translate.set("x", fstr(orbit_radius))
    translate.set("y", "0")
    translate.set("z", "0")

    # Planet sphere
    planet_sphere = make_sphere_group(size, size, size, comment=f" {name} body ")
    group.append(planet_sphere)

    # Ring (e.g. Saturn, Uranus)
    if ring is not None:
        inner_scale, outer_scale, y_squish = ring
        group.append(make_ring_group(inner_scale, outer_scale, y_squish))

    # Moons
    for i, (moon_orbit, moon_size) in enumerate(moons):
        moon_angle = (360.0 / max(len(moons), 1)) * i
        moon_group = make_planet_group(
            f"{name}_moon_{i+1}", moon_orbit, moon_angle, moon_size, []
        )
        group.append(moon_group)

    return group


def make_sun_group():
    return make_sphere_group(6.5, 6.5, 6.5, comment=" Sun ")


def make_asteroid(orbit_radius, orbit_angle_deg, size, y_offset):
    group = ET.Element("group")
    transform = ET.SubElement(group, "transform")

    rotate = ET.SubElement(transform, "rotate")
    rotate.set("angle", fstr(orbit_angle_deg))
    rotate.set("x", "0")
    rotate.set("y", "1")
    rotate.set("z", "0")

    translate = ET.SubElement(transform, "translate")
    translate.set("x", fstr(orbit_radius))
    translate.set("y", fstr(y_offset))
    translate.set("z", "0")

    scale_el = ET.SubElement(ET.SubElement(group, "transform"), "scale") \
        if False else None

    sphere_group = make_sphere_group(size, size, size)
    group.append(sphere_group)
    return group


def generate():
    world = ET.Element("world")

    window = ET.SubElement(world, "window")
    window.set("width", "1280")
    window.set("height", "720")

    camera = ET.SubElement(world, "camera")
    pos = ET.SubElement(camera, "position")
    pos.set("x", "0"); pos.set("y", "80"); pos.set("z", "80")
    look = ET.SubElement(camera, "lookAt")
    look.set("x", "0"); look.set("y", "0"); look.set("z", "0")
    up = ET.SubElement(camera, "up")
    up.set("x", "0"); up.set("y", "1"); up.set("z", "0")
    proj = ET.SubElement(camera, "projection")
    proj.set("fov", "60"); proj.set("near", "1"); proj.set("far", "2000")

    root_group = ET.SubElement(world, "group")
    root_group.append(ET.Comment(" Solar System "))

    # Sun at origin
    root_group.append(make_sun_group())

    # Planets
    for name, orbit_r, angle, size, moons, ring in PLANETS:
        root_group.append(make_planet_group(name, orbit_r, angle, size, moons, ring))

    # Asteroid belt
    belt_group = ET.Element("group")
    belt_group.append(ET.Comment(" Asteroid Belt "))
    for i in range(ASTEROID_COUNT):
        angle = random.uniform(0, 360)
        radius = random.uniform(ASTEROID_BELT_INNER, ASTEROID_BELT_OUTER)
        size = random.uniform(ASTEROID_SIZE_MIN, ASTEROID_SIZE_MAX)
        y_off = random.uniform(-0.3, 0.3)
        belt_group.append(make_asteroid(radius, angle, size, y_off))
    root_group.append(belt_group)

    indent(world)

    tree = ET.ElementTree(world)
    ET.indent(tree, space="  ")

    out_path = "assets/scenes/solar_system.xml"
    tree.write(out_path, encoding="unicode", xml_declaration=False)
    print(f"Written to {out_path}")


if __name__ == "__main__":
    generate()
