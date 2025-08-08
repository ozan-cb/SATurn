# satplan

A CMake project integrating the CaDiCaL SAT solver.

## Project Structure

- `main.cpp`: Main executable with example usage of CaDiCaL
- `CMakeLists.txt`: CMake configuration file
- `build.sh`: Build script for the project
- `cadical/`: Git submodule containing the CaDiCaL SAT solver

## Building the Project

To build the project, simply run:

```bash
./build.sh
```

This will:
1. Clean any previous build
2. Create a new build directory
3. Configure the project with CMake
4. Build the project with make

## Running the Executable

After building, you can run the executable:

```bash
./build/satplan
```

## CaDiCaL SAT Solver

This project uses the [CaDiCaL SAT solver](https://github.com/arminbiere/cadical) as a git submodule.
The solver is built independently and linked statically to the main executable.

For more information about CaDiCaL, see:
- [CaDiCaL GitHub Repository](https://github.com/arminbiere/cadical)
- [CaDiCaL BUILD.md](cadical/BUILD.md)
