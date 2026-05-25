import xml.etree.ElementTree as ET
import random
import math
from dataclasses import dataclass, field
from typing import Optional

SPHERE = "assets/models/sphere_1_30_30.3d" # ./build/generator/cg-generator sphere 1 10 10 sphere.3d
TORUS  = "assets/models/torus.3d" # ./build/generator/cg-generator torus 1.2 1.6 10 10 torus.3d

@dataclass
class Moon:
    orbit_radius: float
    size: float
    orbit_period: float


@dataclass
class Ring:
    inner_scale: float
    outer_scale: float
    rotation_period: float = 20.0


@dataclass
class Planet:
    name: str
    orbit_au: float
    orbit_period: float
    size: float
    spin_period: float = 5.0
    moons: list = field(default_factory=list)
    ring: Optional[Ring] = None
    has_clouds: bool = False

    @property
    def orbit_radius(self) -> float:
        return AU_SCALE * math.sqrt(self.orbit_au)

AU_SCALE = 750.0
SIM_EARTH_YEAR = 30.0

PLANETS: list[Planet] = [
    Planet("mercury",  0.387,   0.24 * SIM_EARTH_YEAR, 9.5, spin_period=120.0,
           moons=[]),
    Planet("venus",    0.723,   0.62 * SIM_EARTH_YEAR, 23.75, spin_period=300.0,
           moons=[]),
    Planet("earth",    1.000,   1.00 * SIM_EARTH_YEAR, 25.0, spin_period=20.0,
           moons=[Moon(75.0, 6.75,  5.0)], has_clouds=True),
    Planet("mars",     1.524,   1.88 * SIM_EARTH_YEAR, 13.25, spin_period=20.5,
           moons=[Moon(50.0, 3.25,  3.0), Moon(62.5, 2.5,  4.5)]),
    Planet("jupiter",  5.204,  11.86 * SIM_EARTH_YEAR, 62.5, spin_period=8.3,
           moons=[Moon(112.5, 10.0,  6.0), Moon(137.5, 8.5, 10.0),
                  Moon(162.5, 7.25, 16.0), Moon(187.5, 6.5, 28.0)]),
    Planet("saturn",   9.583,  29.46 * SIM_EARTH_YEAR, 52.5, spin_period=9.0,
           moons=[Moon(187.5, 7.5,  8.0), Moon(212.5, 6.0, 14.0)],
           ring=Ring(inner_scale=87.5, outer_scale=150.0, rotation_period=15.0)),
    Planet("uranus",  19.191,  84.01 * SIM_EARTH_YEAR, 40.0, spin_period=14.3,
           moons=[Moon(125.0, 5.5,  7.0), Moon(95.0, 4.5, 11.0)],
           ring=Ring(inner_scale=55.0, outer_scale=95.0, rotation_period=25.0)),
    Planet("neptune", 30.070, 164.80 * SIM_EARTH_YEAR, 37.5, spin_period=13.4,
           moons=[Moon(87.5, 5.25,  9.0)]),
]

SUN_SIZE = 162.5
SUN_SPIN_PERIOD = 100.0

ASTEROID_BELT_AU_INNER = 2.2
ASTEROID_BELT_AU_OUTER = 3.2
ASTEROID_COUNT    = 60
ASTEROID_SIZE_MIN = 1.5
ASTEROID_SIZE_MAX = 4.5
ASTEROID_SEED     = 42

# Comet: Teapot Bezier model on a Catmull-Rom trajectory
COMET_PERIOD = 45.0
COMET_SCALE  = 10.0
COMET_MODEL  = "assets/models/teapot_bezier.3d"

COMET_POINTS = [
    ( 65,  0,   0),
    ( 48,  8,  22),
    ( 18,  0,  28),
    (  0, -8,  20),
    (-20,  0,   0),
    (  0,  8, -20),
    ( 18,  0, -28),
    ( 48, -8, -22),
]

# Camera: positioned above and back to see the whole expanded system
CAMERA_POS    = (0, 4500, 6000)
CAMERA_LOOKAT = (0, 0, 0)
CAMERA_FAR    = 30000





def fstr(v: float) -> str:
    return f"{v:.4f}"


def make_model(filename: str, texture: Optional[str] = None, emissive: bool = False) -> ET.Element:
    models = ET.Element("models")
    model_el = ET.SubElement(models, "model")
    model_el.set("file", filename)
    
    if texture:
        tex_el = ET.SubElement(model_el, "texture")
        tex_el.set("file", texture)
        
    color_el = ET.SubElement(model_el, "color")
    amb = ET.SubElement(color_el, "ambient")
    amb.set("R", "100"); amb.set("G", "100"); amb.set("B", "100")
    diff = ET.SubElement(color_el, "diffuse")
    diff.set("R", "200"); diff.set("G", "200"); diff.set("B", "200")
    spec = ET.SubElement(color_el, "specular")
    spec.set("R", "0"); spec.set("G", "0"); spec.set("B", "0")
    
    emi = ET.SubElement(color_el, "emissive")
    if emissive:
        emi.set("R", "255"); emi.set("G", "255"); emi.set("B", "255")
    else:
        emi.set("R", "0"); emi.set("G", "0"); emi.set("B", "0")
        
    shin = ET.SubElement(color_el, "shininess")
    shin.set("value", "0" if emissive else "10")

    return models


def add_scale(parent: ET.Element, x: float, y: float, z: float) -> None:
    s = ET.SubElement(parent, "scale")
    s.set("x", fstr(x)); s.set("y", fstr(y)); s.set("z", fstr(z))


def add_rotate_static(parent: ET.Element, angle: float,
                      x: float = 0, y: float = 1, z: float = 0) -> None:
    r = ET.SubElement(parent, "rotate")
    r.set("angle", fstr(angle))
    r.set("x", fstr(x)); r.set("y", fstr(y)); r.set("z", fstr(z))


def add_rotate_timed(parent: ET.Element, period: float,
                     x: float = 0, y: float = 1, z: float = 0) -> None:
    r = ET.SubElement(parent, "rotate")
    r.set("time", fstr(period))
    r.set("x", fstr(x)); r.set("y", fstr(y)); r.set("z", fstr(z))


def add_translate(parent: ET.Element, x: float, y: float, z: float) -> None:
    t = ET.SubElement(parent, "translate")
    t.set("x", fstr(x)); t.set("y", fstr(y)); t.set("z", fstr(z))






def make_sphere_group(size: float, comment: str = None, texture: str = None, emissive: bool = False) -> ET.Element:
    group = ET.Element("group")
    if comment:
        group.append(ET.Comment(f" {comment} "))
    tf = ET.SubElement(group, "transform")
    # Orient the sphere vertically (poles on Y axis)
    add_rotate_static(tf, -90, x=1, y=0, z=0)
    add_scale(tf, size, size, size)
    group.append(make_model(SPHERE, texture, emissive))
    return group


def make_ring_group(ring: Ring, planet_name: str) -> ET.Element:
    group = ET.Element("group")
    group.append(ET.Comment(" ring "))
    tf = ET.SubElement(group, "transform")
    
    # Rotação contínua do anel
    add_rotate_timed(tf, ring.rotation_period, y=1)
    
    # Deitar o anel (eixo X)
    add_rotate_static(tf, 90, x=1, y=0, z=0)
    
    # Escala: largura e profundidade (X e Y), e achatamento (Z)
    s = ring.outer_scale / 2.0
    add_scale(tf, s, s, s * 0.05)
    
    group.append(make_model(TORUS, texture=f"assets/textures/{planet_name}_ring.jpg"))
    return group


def make_iss_group() -> ET.Element:
    iss_group = ET.Element("group")
    iss_group.set("name", "ISS")
    iss_group.append(ET.Comment(" ISS Station "))
    
    iss_tf = ET.SubElement(iss_group, "transform")
    # Orbiting period 8.0s, tilt it slightly
    add_rotate_static(iss_tf, 15, x=0, y=0, z=1) # orbital plane tilt
    add_rotate_timed(iss_tf, 8.0) # fast orbit
    add_translate(iss_tf, 31.25, 0, 0) # orbit radius (Earth is size 25.0)
    add_scale(iss_tf, 0.15, 0.15, 0.15) # scale ISS relative to Earth
    
    # 1. Central Module (Core) - Cylinder along Z, length 4.0, radius 0.4
    core_group = ET.SubElement(iss_group, "group")
    core_tf = ET.SubElement(core_group, "transform")
    add_translate(core_tf, 0, 0, -2.0)
    add_rotate_static(core_tf, 90, x=1, y=0, z=0)
    add_scale(core_tf, 0.4, 4.0, 0.4)
    core_group.append(make_model("assets/models/cylinder.3d", texture="assets/textures/metal.jpg"))
    
    # 2. Front Capping Cupola (Sphere at Z = 2.0, radius 0.45)
    front_cupola = ET.SubElement(iss_group, "group")
    fc_tf = ET.SubElement(front_cupola, "transform")
    add_translate(fc_tf, 0, 0, 2.0)
    add_scale(fc_tf, 0.45, 0.45, 0.45)
    front_cupola.append(make_model("assets/models/sphere_1_30_30.3d", texture="assets/textures/metal.jpg"))
    
    # 3. Back Capping Cupola (Sphere at Z = -2.0, radius 0.45)
    back_cupola = ET.SubElement(iss_group, "group")
    bc_tf = ET.SubElement(back_cupola, "transform")
    add_translate(bc_tf, 0, 0, -2.0)
    add_scale(bc_tf, 0.45, 0.45, 0.45)
    back_cupola.append(make_model("assets/models/sphere_1_30_30.3d", texture="assets/textures/metal.jpg"))
    
    # 4. Cross Module (Truss) - Cylinder along X, length 6.0, radius 0.2
    cross_group = ET.SubElement(iss_group, "group")
    cross_tf = ET.SubElement(cross_group, "transform")
    add_translate(cross_tf, 3.0, 0, 0)
    add_rotate_static(cross_tf, 90, x=0, y=0, z=1)
    add_scale(cross_tf, 0.2, 6.0, 0.2)
    cross_group.append(make_model("assets/models/cylinder.3d", texture="assets/textures/metal.jpg"))
    
    # 5. Solar Panel Left - Emerging from the end of the Truss at X = -3.0
    left_panel = ET.SubElement(iss_group, "group")
    lp_tf = ET.SubElement(left_panel, "transform")
    add_translate(lp_tf, -4.0, 0, 0)
    add_scale(lp_tf, 2.0, 0.02, 0.8)
    left_panel.append(make_model("assets/models/box.3d", texture="assets/textures/solarPanel.jpg"))
    
    # 6. Solar Panel Right - Emerging from the end of the Truss at X = 3.0
    right_panel = ET.SubElement(iss_group, "group")
    rp_tf = ET.SubElement(right_panel, "transform")
    add_translate(rp_tf, 4.0, 0, 0)
    add_scale(rp_tf, 2.0, 0.02, 0.8)
    right_panel.append(make_model("assets/models/box.3d", texture="assets/textures/solarPanel.jpg"))
    
    # 7. Top Radiator Panel - Emerging vertically from Core at Z = -1.0
    top_radiator = ET.SubElement(iss_group, "group")
    tr_tf = ET.SubElement(top_radiator, "transform")
    add_translate(tr_tf, 0, 1.15, -1.0)
    add_scale(tr_tf, 0.02, 1.5, 0.5)
    top_radiator.append(make_model("assets/models/box.3d", texture="assets/textures/metal.jpg"))
    
    # 8. Bottom Radiator Panel - Emerging vertically from Core at Z = -1.0
    bottom_radiator = ET.SubElement(iss_group, "group")
    br_tf = ET.SubElement(bottom_radiator, "transform")
    add_translate(br_tf, 0, -1.15, -1.0)
    add_scale(br_tf, 0.02, 1.5, 0.5)
    bottom_radiator.append(make_model("assets/models/box.3d", texture="assets/textures/metal.jpg"))
    
    return iss_group




def make_moon_group(moon: Moon, index: int) -> ET.Element:
    group = ET.Element("group")
    group.append(ET.Comment(f" moon {index + 1} "))
    tf = ET.SubElement(group, "transform")
    add_rotate_timed(tf, moon.orbit_period)
    add_translate(tf, moon.orbit_radius, 0, 0)
    group.append(make_sphere_group(moon.size, texture="assets/textures/moon.jpg"))
    return group


def make_planet_group(planet: Planet) -> ET.Element:
    group = ET.Element("group")
    group.set("name", planet.name.capitalize())
    group.append(ET.Comment(f" {planet.name} "))
    tf = ET.SubElement(group, "transform")

    # --- Orbital motion ---
    if planet.orbit_period > 0:
        add_rotate_timed(tf, planet.orbit_period)
    else:
        add_rotate_static(tf, 0)
    add_translate(tf, planet.orbit_radius, 0, 0)

    # --- Planet body (nested group for self-rotation) ---
    spin_group = ET.Element("group")
    spin_group.append(ET.Comment(f" {planet.name} body "))
    spin_tf = ET.SubElement(spin_group, "transform")
    add_rotate_timed(spin_tf, planet.spin_period)
    # Orient the sphere vertically
    add_rotate_static(spin_tf, -90, x=1, y=0, z=0)
    add_scale(spin_tf, planet.size, planet.size, planet.size)
    spin_group.append(make_model(SPHERE, texture=f"assets/textures/{planet.name}.jpg"))
    group.append(spin_group)

    # --- Clouds ---
    if planet.has_clouds:
        clouds_group = ET.Element("group")
        clouds_group.append(ET.Comment(f" {planet.name} clouds "))
        clouds_tf = ET.SubElement(clouds_group, "transform")
        # Nuvens rodam um pouco mais depressa que o planeta
        add_rotate_timed(clouds_tf, planet.spin_period * 0.8)
        add_rotate_static(clouds_tf, -90, x=1, y=0, z=0)
        # Larger than the planet to avoid Z-fighting
        cloud_size = planet.size * 1.03
        add_scale(clouds_tf, cloud_size, cloud_size, cloud_size)
        clouds_group.append(make_model(SPHERE, texture=f"assets/textures/{planet.name}_clouds.png"))
        group.append(clouds_group)

    # --- Ring (shares the orbital position, not the spin) ---
    if planet.ring is not None:
        group.append(make_ring_group(planet.ring, planet.name))

    # --- Moons (also share the orbital position) ---
    for i, moon in enumerate(planet.moons):
        group.append(make_moon_group(moon, i))

    # --- ISS for Earth ---
    if planet.name == "earth":
        group.append(make_iss_group())

    return group


def make_asteroid_group(orbit_radius: float, orbit_period: float,
                         initial_angle: float, size: float,
                         y_offset: float) -> ET.Element:
    group = ET.Element("group")
    tf = ET.SubElement(group, "transform")
    add_rotate_static(tf, initial_angle)   # spread asteroids around the belt
    add_rotate_timed(tf, orbit_period)     # continuous orbit
    add_translate(tf, orbit_radius, y_offset, 0)
    group.append(make_sphere_group(size, texture="assets/textures/asteroid.jpg"))
    return group


def make_comet_group() -> ET.Element:
    group = ET.Element("group")
    group.append(ET.Comment(" Comet (Teapot Bezier) "))
    tf = ET.SubElement(group, "transform")

    translate = ET.SubElement(tf, "translate")
    translate.set("time", fstr(COMET_PERIOD))
    translate.set("align", "true")
    for x, y, z in COMET_POINTS:
        p = ET.SubElement(translate, "point")
        p.set("x", fstr(x * 25.0)); p.set("y", fstr(y * 25.0)); p.set("z", fstr(z * 25.0))

    add_rotate_static(tf, -90, x=1, y=0, z=0)
    add_scale(tf, COMET_SCALE, COMET_SCALE, COMET_SCALE)
    group.append(make_model(COMET_MODEL, texture="assets/textures/comet.jpg"))
    return group





def build_camera() -> ET.Element:
    cx, cy, cz = CAMERA_POS
    camera = ET.Element("camera")
    pos = ET.SubElement(camera, "position")
    pos.set("x", fstr(cx)); pos.set("y", fstr(cy)); pos.set("z", fstr(cz))
    look = ET.SubElement(camera, "lookAt")
    look.set("x", "0"); look.set("y", "0"); look.set("z", "0")
    up = ET.SubElement(camera, "up")
    up.set("x", "0"); up.set("y", "1"); up.set("z", "0")
    proj = ET.SubElement(camera, "projection")
    proj.set("fov", "60"); proj.set("near", "1"); proj.set("far", fstr(CAMERA_FAR))
    return camera


def generate(output_path: str = "assets/scenes/solar_system.xml") -> None:
    world = ET.Element("world")

    window = ET.SubElement(world, "window")
    window.set("width", "1280"); window.set("height", "720")

    world.append(build_camera())
    
    lights = ET.SubElement(world, "lights")
    light = ET.SubElement(lights, "light")
    light.set("type", "point")
    light.set("posX", "0"); light.set("posY", "0"); light.set("posZ", "0")

    root_group = ET.SubElement(world, "group")
    root_group.append(ET.Comment(" Solar System "))

    # --- Skybox ---
    skybox_group = ET.SubElement(root_group, "group")
    skybox_group.append(ET.Comment("Skybox"))
    skybox_tf = ET.SubElement(skybox_group, "transform")
    add_scale(skybox_tf, -20000, 20000, 20000)
    skybox_group.append(make_model(SPHERE, texture="assets/textures/stars.jpg", emissive=True))


    # Sun at origin (with self-rotation)
    sun_group = ET.SubElement(root_group, "group")
    sun_group.set("name", "Sun")
    sun_group.append(ET.Comment(" Sun "))
    sun_tf = ET.SubElement(sun_group, "transform")
    add_rotate_timed(sun_tf, SUN_SPIN_PERIOD)
    # Orient the sphere vertically
    add_rotate_static(sun_tf, -90, x=1, y=0, z=0)
    add_scale(sun_tf, SUN_SIZE, SUN_SIZE, SUN_SIZE)
    sun_group.append(make_model(SPHERE, texture="assets/textures/sun.jpg", emissive=True))


    # Planets (with animated orbits)
    for planet in PLANETS:
        root_group.append(make_planet_group(planet))

    # Asteroid belt
    rng = random.Random(ASTEROID_SEED)
    belt_inner = AU_SCALE * math.sqrt(ASTEROID_BELT_AU_INNER)
    belt_outer = AU_SCALE * math.sqrt(ASTEROID_BELT_AU_OUTER)
    belt_group = ET.Element("group")
    belt_group.append(ET.Comment(" Asteroid Belt "))
    for _ in range(ASTEROID_COUNT):
        r_au          = rng.uniform(ASTEROID_BELT_AU_INNER, ASTEROID_BELT_AU_OUTER)
        radius        = AU_SCALE * math.sqrt(r_au)
        period        = SIM_EARTH_YEAR * (r_au ** 1.5)
        initial_angle = rng.uniform(0, 360)
        size          = rng.uniform(ASTEROID_SIZE_MIN, ASTEROID_SIZE_MAX)
        y_off         = rng.uniform(-10.0, 10.0)
        belt_group.append(make_asteroid_group(radius, period, initial_angle, size, y_off))
    root_group.append(belt_group)

    # Comet
    root_group.append(make_comet_group())

    ET.indent(world, space="  ")
    ET.ElementTree(world).write(output_path, encoding="unicode", xml_declaration=False)
    print(f"Written to {output_path}")

    # Print a summary for verification
    print("\nOrbit radii (scene units):")
    for p in PLANETS:
        print(f"  {p.name:<10} {p.orbit_au:.3f} AU → {p.orbit_radius:.1f} units"
              f"  (period: {p.orbit_period:.1f}s)")
    print(f"\n  Asteroid belt: {belt_inner:.1f} – {belt_outer:.1f} units")
    print(f"  Comet period: {COMET_PERIOD}s")


if __name__ == "__main__":
    generate()
