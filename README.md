# Taman Buaya Melaka Ticket System

A C++ console application for the Taman Buaya (crocodile park) in Melaka: ticket purchase with
age, nationality, student and OKU (PWD) pricing, a daily showtime schedule, general information,
a price table and a visitor rating saved to a text file.

Written by **Pua Khe Siang** (B032510172), FTMK, UTeM.

## Features
- Menu-driven interface with input validation (`cin.fail()` recovery)
- Pricing logic with student (20%) and OKU (40%) discounts
- Event schedule stored in an array and printed with a loop
- File I/O: visitor ratings appended to `feedback.txt`

## Build and run
```bash
g++ -o taman-buaya main.cpp
./taman-buaya
```
Or open `main.cpp` in Visual Studio as a console project.

## Sample run
See [`sample-run.txt`](sample-run.txt) for a full session (buying a student ticket and viewing the schedule).
