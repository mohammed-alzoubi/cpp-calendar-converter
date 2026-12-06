# C++ Calendar Converter

![C++ and Visual Studio](https://skillicons.dev/icons?i=cpp,visualstudio&theme=dark)

An academic C++20 repository focused on calendar/date conversions and date/time utilities. The source tree includes calendar headers, conversion implementation files, and GATS supporting test infrastructure.

## Project context

Completed as Computer Programming and Analysis coursework at Fanshawe College. Instructors supplied starter code, requirements, and supporting infrastructure; the student's work involved implementing, completing, debugging, and testing assignment tasks. Exact contribution boundaries for every file/function have not been reconstructed, so the repository is not presented as written entirely from scratch.

Original attribution and copyright notices are retained, including those in the supplied calendar/test infrastructure. No new license or redistribution permission is implied by this README.

## Repository structure

- `Khronos/include/khronos/`: calendar/date/time interfaces and utilities.
- `Khronos/libsrc/`: calendar and Julian-day conversion implementation files.
- `gatslib/`: supporting test infrastructure.
- `Khronos (student).slnx`: Visual Studio solution.

## Build

The committed C++ project specifies **C++20** and the **MSVC v145** toolset.

1. Install Visual Studio with the Desktop development with C++ workload and the required toolset/Windows SDK.
2. Open `Khronos (student).slnx`.
3. Select the intended configuration/platform and build the solution.
4. Run the appropriate project/test target available in the solution.

Release x64 built successfully in Visual Studio/MSBuild with MSVC v145. All 61 referenced source/header files were present. The supplied harness passed 116 of 119 test cases (159,715,182 of 159,715,188 checks). Six checks failed across Hebrew-to-Julian-day conversion, Julian-day-to-Hebrew conversion, and Vulcan string formatting. Two C4244 narrowing warnings were emitted. The harness exits successfully even when checks fail; use its reported results. Source was left unchanged during this documentation review.

## Learning focus

C++ interfaces, calendar representations, conversion logic, and working with an existing test framework.

## Scope

This is an academic learning project, not a production date/time library. No claim is made that every bundled algorithm or test was independently written by the repository owner.

