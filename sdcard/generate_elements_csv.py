import json
import csv

# Load JSON file
with open("PeriodicTableJSON.json", "r", encoding="utf-8") as f:
    data = json.load(f)

elements = data["elements"]

# Helper functions
def format_value(value, suffix="", default="N/A"):
    if value is None:
        return default
    return f"{value}{suffix}"

def format_list(lst):
    if not lst:
        return "N/A"
    return ",".join([f"{'+' if x > 0 else ''}{x}" for x in lst])

def get_first(lst):
    if not lst:
        return "N/A"
    return lst[0]

# Create CSV
with open("elements.csv", "w", newline="", encoding="utf-8") as file:
    writer = csv.writer(file, delimiter=';')

    # Header
    writer.writerow([
        "atomicNumber","symbol","name","atomicMass","electronConfig",
        "electronegativity","oxidationStates","density","meltingPoint",
        "boilingPoint","atomicRadius","ionizationEnergy","electronAffinity",
        "stateOfMatter","group","period","block"
    ])

    for e in elements:
        writer.writerow([
            e.get("number"),
            e.get("symbol"),
            e.get("name", "").upper(),

            # atomic mass
            e.get("atomic_mass", "N/A"),

            # electron config
            e.get("electron_configuration", "N/A"),

            # electronegativity
            e.get("electronegativity_pauling") if e.get("electronegativity_pauling") else "N/A",

            # oxidation states
            format_list(e.get("oxidation_states")),

            # density
            format_value(e.get("density"), " g/cm3"),

            # melting point
            format_value(e.get("melt"), " C"),

            # boiling point
            format_value(e.get("boil"), " C"),

            # atomic radius
            format_value(e.get("atomic_radius"), " pm"),

            # ionization energy (first value)
            format_value(get_first(e.get("ionization_energies")), " eV"),

            # electron affinity
            format_value(e.get("electron_affinity"), " eV"),

            # state of matter
            e.get("phase", "N/A"),

            # group
            e.get("group", "N/A"),

            # period
            e.get("period", "N/A"),

            # block
            e.get("block", "N/A"),
        ])

print("✅ CSV file generated: periodic_table.csv")