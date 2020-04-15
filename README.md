UMANS (Unified Microscopic Agent Navigation Simulator)
=======================================================

![](doc/UMANS-Logo-Transparent-Medium.png)

UMANS (short for Unified Microscopic Agent Navigation Simulator) is an agent-based 
crowd-simulation engine that focuses on the local (a.k.a. "microscopic") aspects of navigation. 

Many algorithms for microscopic crowd simulation have been developed over the past decades.
However, each implementation has its own settings and details that can greatly influence the results. 
The purpose of UMANS is to reproduce as many existing algorithms as possible via one principle, 
while unifying as many overall settings as possible. 
This allows for a more honest and meaningful comparison of simulation algorithms.

UMANS was previously known as OCSR (Open Crowd Simulation Resources). 
Some parts of the project may still use this old name.
Since 2020, the term "OCSR" refers to the collective of open crowd-simulation resources developed at Inria Rennes. 
These resources include UMANS (a simulation engine) and ChAOS (a visualization application).

# Reference

The UMANS software has been described in the following scientific publication: 

> Wouter van Toll, Fabien Grzeskowiak, Axel López, Javad Amirian, Florian Berton, 
> Julien Bruneau, Beatriz Cabrero Daniel, Alberto Jovane, Julien Pettré.
>
> [*"Generalized Microscopic Crowd Simulation using Costs in Velocity Space"*](https://project.inria.fr/crowdscience/generalized-microscopic-crowd-simulation-using-costs-in-velocity-space-i3d-2020/). 
>
> In ACM SIGGRAPH Symposium on Interactive 3D Graphics and Games, 2020.


Please cite this publication when referring to UMANS in your work.

# Getting started

UMANS has three main applications that you can use:

- ***UMANS-ConsoleApplication***: A command-line-only program that can run a crowd-simulation scenario and save the results.
If you run this program without any arguments, it will print more detailed usage instructions. 
- ***UMANS-GUI***: A demo program with a (Qt) GUI, in which you can view a simulation and edit it with basic mouse and keyboard interaction. 
- ***UMANS-Library***: A dynamic library (a DLL on Windows, or an .so file on Linux) with an API that can be integrated into other software. 

To obtain these programs, you have two options: download the pre-built binaries, or compile the code yourself. 

### Option 1: Download the binaries

For downloadable pre-built binaries of UMANS, 
please visit the [Releases](https://gitlab.inria.fr/OCSR/UMANS/-/releases) page of this repository. 

### Option 2: Compile the code

To compile the UMANS codebase on your machine, perform the following steps:

1. Clone or download the code from [our GitLab repository](https://gitlab.inria.fr/OCSR/UMANS/).
2. Download and install [Qt](https://www.qt.io/) (optional) and [CMake](https://cmake.org/) (required).
(Qt is only needed if you want to compile the *UMANS-GUI* application.)
3. Use CMake to turn the codebase into a programming project for your IDE/compiler of choice. 
(You can also disable the UMANS-GUI project here. If you disable it, you do not need a Qt installation.)
4. Compile the code in your IDE/compiler.
This should build several applications (see the [Main projects](#main-projects) section).

### Input and output

The main **input** of a UMANS simulation is an **XML file** that describes agents, their start and goal positions, 
their navigation behavior, and optionally obstacles. 
Many working examples can be found in the [*examples*](https://gitlab.inria.fr/OCSR/UMANS/-/tree/master/examples) folder.

The main **output** of a UMANS simulation (or at least of the *UMANS-ConsoleApplication* program) 
is a **folder with CSV files**, where each file contains the trajectory of one agent in the crowd.
You can plot these trajectories in a tool of choice. 
You can also consider using the [ChAOS](https://gitlab.inria.fr/OCSR/ChAOS/) software 
to visualize the results with animated 3D characters.

The *UMANS-ConsoleApplication* program simply converts input (XML) to output (CSV).
By contrast, *UMANS-GUI* and *UMANS-Library* are meant for interactive purposes, so they do not produce any output files by default.

# Documentation

### For end users

For general users of UMANS, we are creating a [Wiki](https://gitlab.inria.fr/OCSR/UMANS/-/wikis/home) 
with basic information on how to use the software. We will extend this wiki over time.

### For programmers 

For those interested in using/extending the UMANS source code, 
most of the codebase has been carefully documented in a style compatible with [Doxygen](http://www.doxygen.nl/). 
This facilitates development in an IDE such as Visual Studio.
If you run Doxygen on the UMANS root folder, it wil generate a *html* folder with documentation. 
(This folder is not part of the repository on purpose.)

# Third-party code / licenses

UMANS relies on the following third-party code:

### Qt
- Website: https://www.qt.io/
- License: Open Source (https://doc.qt.io/Qt-5/opensourcelicense.html)

### nanoflann (kd-trees)
- Source code: https://github.com/jlblancoc/nanoflann
- License: BSD (https://github.com/jlblancoc/nanoflann/blob/master/COPYING)

### tinyxml (XML parsing)
- Source code: https://github.com/leethomason/tinyxml2
- License: zlib (https://github.com/leethomason/tinyxml2/blob/master/LICENSE.txt)

### ORCA (one of the collision-avoidance algorithms in UMANS)
- Source code: https://github.com/snape/RVO2
- License: Apache (https://github.com/snape/RVO2/blob/master/LICENSE)
  
### earcut (Polygon triangulation)
- Source code: https://github.com/mapbox/earcut.hpp
- License: ISC (https://github.com/mapbox/earcut.hpp/blob/master/LICENSE)

# Copyright statement

UMANS: Unified Microscopic Agent Navigation Simulator

Copyright (C) 2018-2020  Inria Rennes Bretagne Atlantique - Rainbow - Julien Pettré

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program. If not, see <https://www.gnu.org/licenses/>.

Contact: crowd_group@inria.fr

Website: https://project.inria.fr/crowdscience/

See the file AUTHORS.md for a list of all contributors.
