# Operating Systems Labs

Operating systems lab implementations covering scheduling, processes, and resource management concepts.

## Overview

This repository groups selected lab work from an introductory operating systems course. The public version focuses on the source code while excluding submission archives, compiled binaries, and most course handouts.

## Contents

- `Lab 0B - C Hello World`: introductory C setup and first program
- `Lab 0C - Makefile`: multi-file C program with a simple makefile-based build
- `Lab 0D - UNIX-like Commands`: documentation-only lab retained locally, but course handouts are excluded from the published repo
- `Lab 1 - System Call`: file-copy program and short notes on the traced system calls
- `Lab 2`: process-based and thread-based programs for computing average, minimum, and maximum values
- `Lab 3 - CPU Scheduling Algorithms`: FCFS, SJF, Round Robin, and non-preemptive priority scheduling implementations
- `Lab 4 - Banker's Algorithm`: resource-allocation safety check implementation

## How To Run

- Open the lab folder you want to build.
- Compile the C source for that lab with `gcc`.
- Use the included `makefile` in `Lab 0C - Makefile` and `Lab 1 - System Call` where applicable.
- Run the resulting executable from the same folder.

## Context

COMP 322+L - Intro to Operating Systems (CSUN)

These labs were completed as part of an introductory operating systems course. The work focuses on basic C programming in an OS context, file handling, process and thread behavior, CPU scheduling concepts, and resource-allocation safety.

## Notes

- Source files have been extracted from original submission archives and moved into top-level lab folders so the code is easier to access and review.
- Full submission archives (zip/tar), compiled binaries, and instructor materials are excluded to keep the public repository focused.
