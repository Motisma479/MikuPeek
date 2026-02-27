#pragma once
#include <cmath>
#include <iostream>
#include <string>
#include <vector>

//used mainly for the data read
#ifdef _WIN32
#include <winSock2.h>
#include <windows.h>
#else
#include <fstream>
#endif

#include "Core/Types.hpp"
#include "Core/TerminalData.hpp"
#include "RenderUtility/Color.hpp"
