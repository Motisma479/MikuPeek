<img width="128" height="96" alt="miku_big" src="https://github.com/user-attachments/assets/32f282e5-f690-47bc-b36c-ccf75e0c7e2c" />

# MikuPeek

MikuPeek is a small Miku–themed performance monitoring tool for the command line.

It is written in [![C++20](https://img.shields.io/badge/C%2B%2B-v20-blue)](https://isocpp.org/) and displays system performance information directly from the terminal.

## Features
MikuPeek can display information about:
- CPU
- RAM
- Disk
- GPU
- Network

## Command Parameters:
|Short Verions|Long Version |Description                                           |
|-------------|-------------|------------------------------------------------------|
|-h           |--help       |Show the help menu.                                   |
|-u <unit>    |--unit <unit>|Select units: `standard (K)`, `metric (℃)`, `imperial (℉)`.|
|-v           |--version    |Show the tool version.                                |
|-w           |--white      |The tool wont use color.                              |

## JSON Output
You can redirect the output to a file to obtain JSON-formatted data:
``` bash
miku > out.json
```
This will export the collected system information in JSON format instead of the standard terminal display.

## Disclaimer
Aside from its name, ASCII logo, and color palette, it has no connection to Hatsune Miku or Crypton Future Media, Inc.  

This project is not affiliated with, endorsed by, or associated with Crypton Future Media, Inc.  
It is a non-commercial fan work.
