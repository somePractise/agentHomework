import os
import xml.etree.ElementTree as ET


def parse_int(value, default=0):
    if value is None:
        return default
    value = value.strip()
    if value.lower().startswith("0x"):
        return int(value, 16)
    return int(value, 10)


def parse_bool(value, default=False):
    if value is None:
        return default
    return value.strip().lower() in ("1", "true", "yes", "on")


def load_modules(arxml_path):
    tree = ET.parse(arxml_path)
    root = tree.getroot()
    modules = {}
    for module in root.findall(".//MODULE"):
        name = module.get("SHORT-NAME")
        if not name:
            name = module.findtext("SHORT-NAME")
        if name:
            modules[name] = module
    return modules


def load_modules_from_paths(paths):
    modules = {}
    for path in paths:
        tree = ET.parse(path)
        root = tree.getroot()
        for module in root.findall(".//MODULE"):
            name = module.get("SHORT-NAME")
            if not name:
                name = module.findtext("SHORT-NAME")
            if name:
                if name in modules:
                    raise ValueError(f"Duplicate module '{name}' found in {path}")
                modules[name] = module
    return modules


def load_modules_from_dir(dir_path):
    paths = sorted(
        os.path.join(dir_path, filename)
        for filename in os.listdir(dir_path)
        if filename.lower().endswith(".arxml")
    )
    return load_modules_from_paths(paths)


def get_text(module, tag, default=None):
    if module is None:
        return default
    elem = module.find(tag)
    if elem is None or elem.text is None:
        return default
    return elem.text.strip()


def iter_children(module, path, tag):
    if module is None:
        return []
    parent = module.find(path)
    if parent is None:
        return []
    return list(parent.findall(tag))
