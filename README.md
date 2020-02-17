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

# Getting started

To start using UMANS, perform the following steps:

1. Clone or download the code from [our GitLab repository](https://gitlab.inria.fr/OCSR/OCSR/).
2. Download and install [CMake](https://cmake.org/).
3. Use CMake to turn the codebase into a programming project for your IDE/compiler of choice. 
(This step only succeeds if the libraries from step 2 have been properly installed.)
4. Compile the code in your IDE/compiler.
This should build two applications (see the [Main projects](#main-projects) section).

# Main projects

In the source code of UMANS, the simulation engine itself is contained in a static library named *Engine*.
This library can be used to compile two main applications:

- *OCSR-ConsoleApplication*: A command-line-only program that can run a crowd-simulation scenario and report the results in various ways.
- *OCSR-Library*: A dynamic library with an API that can be integrated into other software (e.g. as a DLL).

# Third-party code / licenses

UMANS includes the following third-party code:

### nanoflann (kd-trees)
- Source code: https://github.com/jlblancoc/nanoflann
- License: BSD (https://github.com/jlblancoc/nanoflann/blob/master/COPYING)

### tinyxml (XML parsing)
- Source code: https://github.com/leethomason/tinyxml2
- License: zlib (https://github.com/leethomason/tinyxml2/blob/master/LICENSE.txt)

# Copyright statement

Crowd Simulator Engine
Copyright (C) 2018 - Inria Rennes - Rainbow - Julien Pettre

This program is free software; you can redistribute it and/or
modify it under the terms of the GNU General Public License
as published by the Free Software Foundation; either version 3
of the License, or (at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program. If not, see <https://www.gnu.org/licenses/>.

Authors: Axel Lopez Gandia, Javad Amirian, Florian Berton,
Julien Legros, Lucas Pelerin, Beatriz Cabrero Daniel, Fabien Grzeskowiak, 
Alicia Nicás Miquel, Alexandre Bonneau, Wouter Van toll, Benjamin Niay.

Contact: crowd_group@inria.fr
