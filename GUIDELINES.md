# NXP Project Guidelines

This repository contains the G5Fly NXP MCXA154 hardware project. No application firmware is supplied; the MCXA154 is intended to run a user Zephyr application. Use the NXP schematic and [DESIGN.md](DESIGN.md) as the references for pin assignments.

## Overview

All project components are centralized in a single library to ensure portability, reproducibility, and ease of maintenance.

```
hardware/common/libraries/
├── symbols/
│   └── G5FLY.kicad_sym
└── footprints/
    └── G5FLY.pretty/
```

All symbols and footprints used in the project must be defined in these libraries.
External or global KiCad libraries must not be used.

***

## Adding a New Component

When introducing a new component (e.g., from JLCPCB, SnapEDA, UltraLibrarian), follow the process below.

### 1. Import and Validate

Import the symbol and footprint using the preferred method.  
Verify correctness before integration:

* Pin mapping
* Orientation
* Footprint dimensions
* Datasheet consistency

***

### 2. Add Symbol to Project Library

1. Open the Symbol Editor
2. Open the project library:
   ```
   G5FLY.kicad_sym
   ```
3. Open the imported symbol
4. Copy the symbol and paste it into `G5FLY.kicad_sym`

The library already exists; new components must be added to it, not recreated.

Apply a consistent naming convention:

```
R_10k_0603
C_100nF_0603
MCXA154_LQFP64
USB_C_Receptacle
```

***

### 3. Add Footprint to Project Library

1. Open the Footprint Editor
2. Open the project footprint library:
   ```
   G5FLY.pretty
   ```
3. Copy the footprint and paste it into this library

Ensure consistency between symbol and footprint naming.

***

### 4. Add and Link 3D Model

All 3D models must be stored in:

```
hardware/common/3d_models/
```

Link the 3D model in the footprint using a relative path:

```
${KIPRJMOD}/../../../common/3d_models/component.step
```

Absolute paths must not be used.

***

### 5. Link Symbol, Footprint, and Fields

Ensure that:

* The symbol references the correct footprint
* The footprint references the correct 3D model
* The JLCPCB/LCSC part number is set in the `LCSC Part` field of the symbol (exact name: the Fabrication Toolkit ignores other names such as `JLCPCB`). See [PRODUCTION.md](PRODUCTION.md#3-part-numbers).
* Footprints that are only pads or holes (test points, mounting holes, programming pads) have the **Exclude from BOM** attribute

***

### 6. Verify Library Consistency

In the schematic editor:

```
Tools → Edit Symbol Library Links
```

Project-specific symbols must reference:

```
G5FLY
```

In the PCB editor:

```
Tools → Edit Footprint Library Links
```

Use the project footprint library for custom footprints. Verify any standard KiCad footprint dependency is installed and documented before sharing the project.

***

## Design Rules

The following rules apply to all components:

* Do not use absolute file paths
* Do not reference external plugin libraries directly
* Always copy components into the project libraries before use

***

# Version Management

## Directory Structure

Each hardware revision is stored independently:

```
hardware/versions/
├── v1/kicad/production
└── .....
```

Each hardware version contains:

**Required**
- `kicad/`: KiCad project files (`.kicad_pro`, `.kicad_sch`, `.kicad_pcb`)
- `kicad/production/`: files generated with the Fabrication Toolkit
  (Gerber and drill archive, BOM, positions/CPL)

**Optional**
- 3D model (STEP), board renders
- Assembly notes, when specific steps are required

Fabrication files must be regenerated from the KiCad project before tagging a release.
Components intentionally not assembled must have the DNP attribute in the schematic.
***

## Versioning Policy

### Immutable Releases

Released versions must not be modified after fabrication or validation.

Any change must result in a new version.

***

### Creating a New Version

To create a new revision:

```
cp -r v1 v2
```

All design modifications must be performed in the new version directory.

***

### Git Versioning

Each hardware revision must be tagged in Git:

```
v1.0
v2.0
```

Tags must correspond to manufacturable PCB versions.

***

### Recommended Workflow

* `main`: stable and released versions
* `dev`: ongoing development

Example:

```
git checkout -b dev
git commit -m "fix: correct pull-up resistor value"
git commit -m "feat: add ESD protection"
```

When ready:

```
git checkout main
git merge dev
git tag v2.0
```

***

## Objective

The repository must guarantee that any user can:

```
git clone
open project in KiCad
generate outputs
manufacture the board
```

and obtain identical hardware.

***

## Summary

* Single, centralized project library
* No external dependencies
* Fully versioned hardware revisions
* Reproducible and traceable fabrication data
* Consistent and maintainable structure for long-term development

***