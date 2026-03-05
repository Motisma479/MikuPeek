#include "pch.hpp"
#include "App.hpp"

#include "RenderUtility/LogoRender.hpp"
#include "RenderUtility/UserInterface.hpp"

#include <format>

App::App(s32 argc, char** argv)
{
	_termData.Get();
	ParseArgs(argc, argv);
	if (_launchMode == 0)
	{
		_cpu.Get();
		_ram.Get();
		_disk.Get();
		_gpus = GPUData::GetAll();
		_net.Get();
	}
}


void App::Launch() const
{
	switch (_launchMode)
	{
	case 0:
		if (_termData.width <= 0)
			FileRender();
		else
			NormalRender();

		break;
	case 1:
		RenderHelp();
		break;
	case 2:
		RenderVersion();
		break;
	case 4:
		RenderDebug();
		break;
	default:
		break;
	}
}

void App::ParseArgs(s32 argc, char** argv)
{
	for (s32 i = 0; i < argc; i++)
	{
		std::string arg = argv[i];
		if (arg == "-h" || arg == "--help")
		{
			_launchMode = 1;
			break;
		}

		if (arg == "-v" || arg == "--version")
		{
			_launchMode = 2;
			break;
		}

		if (arg == "-d" || arg == "--debug")
		{
			_launchMode = 4;
			break;
		}

		if (arg == "-w" || arg == "--white")
		{
			_termData.colorSupport = false;
		}

		if (arg == "-u" || arg == "--unit")
		{
			if (i + 1 == argc)
			{
				std::cout << "no unit specified. using standard unit.";
				continue;
			}
			std::string unitStr = argv[i + 1];
			if (unitStr == "standard") _unit = 0;
			else if (unitStr == "standard")_unit = 1;
			else if (unitStr == "standard") _unit = 2;
			else
			{
				std::cout << "incorect unit specified. using standard unit.";
			}
		}
	}
}

void App::RenderHelp() const
{
	//std::cout << Color::RED << "Hello World " << Color::DEFAULT << MIKU_PEEK_VERSION << "\n" << Color::RED.String();
	std::cout << "usage: miku [option][arg] ...\nOptions:\n"
		<< "-h        / --help            : Show the help menu (this).\n"
		<< "-u <unit> / --unit <unit>     : Select units: standard (K), metric (\xc2\xb0\x43), imperial (\xc2\xb0\x46).\n"
		<< "-v        / --version         : Show the tool version.\n"
		<< "-w        / --white           : The tool wont use color."
		<< std::endl;
}

void App::RenderVersion() const
{
	std::cout << "v" << MIKU_PEEK_VERSION << std::endl;
}

void App::RenderDebug() const
{
	std::cout << "Terminal Data:\n    widht           : " << _termData.width
		<< "\n    unicode support : " << _termData.unicodeSupport
		<< "\n    color support   : " << _termData.colorSupport << "\n" << std::endl;

	std::cout << "Color Test:\n    " << Color::RED << "test " << Color::GREEN << "test " << Color::BLUE << "test " << Color::DEFAULT << "\n    "
		<< Color::YELLOW << "test " << Color::CYAN << "test " << Color::MAGENTA << "test " << Color::DEFAULT << "\n    "
		<< Color::ORANGE << "test " << Color::PURPLE << "test " << Color::DEFAULT << "\n    "
		<< Color::WHITE << "test " << Color::GRAY << "test " << Color::DARK_GRAY << "test " << Color::DEFAULT << "\n    "
		<< Color::BLACK << "test " << Color::DEFAULT << "\n    "
		<< Color::MIKU_CYAN << "test " << Color::MIKU_MAGENTA << "test " << Color::MIKU_GRAY << "test " << Color::DEFAULT << "\n    "
		<< Color::RED.Back() << "test " << Color::GREEN.Back() << "test " << Color::BLUE.Back() << "test " << Color::DEFAULT << "\n    "
		<< Color::YELLOW.Back() << "test " << Color::CYAN.Back() << "test " << Color::MAGENTA.Back() << "test " << Color::DEFAULT << "\n    "
		<< Color::ORANGE.Back() << "test " << Color::PURPLE.Back() << "test " << Color::DEFAULT << "\n    "
		<< Color::WHITE.Back() << "test " << Color::GRAY.Back() << "test " << Color::DARK_GRAY.Back() << "test " << Color::DEFAULT << "\n    "
		<< Color::BLACK.Back() << "test " << Color::DEFAULT << "\n    "
		<< Color::MIKU_CYAN.Back() << "test " << Color::MIKU_MAGENTA.Back() << "test " << Color::MIKU_GRAY.Back() << "test " << Color::DEFAULT << "\n" << std::endl;

	std::cout << "Rendrer Help:\n";
	RenderHelp();

	std::cout << "\nRendrer Version:\n";
	RenderVersion();

	std::cout << "\nRendrer Logo:\n";
	RenderLogo();

	std::cout << "\nRendrer Logo no color:\n";
	RenderLogoNoColor();

	std::cout << "\nRendrer Logo no unicode no color:\n";
	RenderLogoNoUnicodeNoColor();

	std::cout << "\nRendrer Title:\n";
	RenderTitle();

	std::cout << "\nRendrer Title no color:\n";
	RenderTitleNoColor();

	std::cout << "\nRendrer Title no unicode no color:\n";
	RenderTitleNoUnicodeNoColor();

	std::cout << "\nRendrer Header:\n";
	UI::DrawHeader("FOO", _termData);
}

void App::NormalRender() const
{
	std::string unit = "";
	f64 transformedValue = 0;

	if (!_termData.unicodeSupport)
	{
		RenderLogoNoUnicodeNoColor();
		std::cout << '\n';
		RenderTitleNoUnicodeNoColor();
	}
	else if (!_termData.colorSupport)
	{
 		RenderLogoNoColor();
		std::cout << '\n';
		RenderTitleNoColor();
	}	
	else
	{
		RenderLogo();
		std::cout << '\n';
		RenderTitle();
	}
	

	UI::DrawHeader("CPU", _termData);
	std::cout << " name          : " << _cpu.name
		<< "\n sockets       : " << _cpu.sockets
		<< "\n physicalCores : " << _cpu.physicalCores
		<< "\n logicalCores  : " << _cpu.logicalCores
		<< "\n baseFrequency : " << (_cpu.baseFrequency >= 1000 ? std::format("{:.3f} GHz", (_cpu.baseFrequency / 1000.f)) : std::format("{:.3f} MHz", _cpu.baseFrequency)) << std::endl;

	UI::DrawHeader("RAM/Memory", _termData);
	UI::ReduceByteValue(_ram.total, transformedValue, unit);
	std::cout << std::format(" Total     : {:>7.3f} {}", transformedValue, unit);
	UI::ReduceByteValue(_ram.total - _ram.available, transformedValue, unit);
	std::cout << std::format("\n In use    : {:>7.3f} {}", transformedValue, unit);
	UI::ReduceByteValue(_ram.available, transformedValue, unit);
	std::cout << std::format("\n Available : {:>7.3f} {}", transformedValue, unit) << std::endl;
	UI::DrawSeparator(_termData);
	UI::DrawProgressbar(_termData, _ram.total, _ram.available);

	UI::DrawHeader("Disk", _termData);
	UI::ReduceByteValue(_disk.total, transformedValue, unit);
	std::cout << std::format(" Total     : {:>7.3f} {}", transformedValue, unit);
	UI::ReduceByteValue(_disk.total - _disk.available, transformedValue, unit);
	std::cout << std::format("\n In use    : {:>7.3f} {}", transformedValue, unit);
	UI::ReduceByteValue(_disk.available, transformedValue, unit);
	std::cout << std::format("\n Available : {:>7.3f} {}", transformedValue, unit) << std::endl;
	UI::DrawSeparator(_termData);
	UI::DrawProgressbar(_termData, _disk.total, _disk.available);

	UI::DrawHeader("GPU", _termData);
	if (_gpus.size() != 0)
		for (int i = 0; i < _gpus.size(); ++i)
		{
			const GPUData& gpu = _gpus[i];
			std::cout << " name           : " << gpu.name;
			UI::ReduceByteValue(gpu.dedicatedVRAM, transformedValue, unit);
			std::cout << std::format("\n dedicated VRAM : {:>7.3f} {}", transformedValue, unit);
			UI::ReduceByteValue(gpu.sharedVRAM, transformedValue, unit);
			std::cout << std::format("\n shared VRAM    : {:>7.3f} {}", transformedValue, unit) << std::endl;
			if (i + 1 != _gpus.size()) UI::DrawSeparator(_termData);
		}
	else
	{
		if (_termData.unicodeSupport)
		{
			if(_termData.colorSupport)
				std::cout << " "  << Color::YELLOW << "\xF0\x9F\x99\xBC \xF0\x9F\x99\xBC \xF0\x9F\x99\xBC  NO GPU DETECTED \xF0\x9F\x99\xBC \xF0\x9F\x99\xBC \xF0\x9F\x99\xBC" << Color::DEFAULT << std::endl;
			else
 				std::cout << " \xF0\x9F\x99\xBC \xF0\x9F\x99\xBC \xF0\x9F\x99\xBC  NO GPU DETECTED \xF0\x9F\x99\xBC \xF0\x9F\x99\xBC \xF0\x9F\x99\xBC" << std::endl;
		}
		else
			std::cout << " NO GPU DETECTED" << std::endl;
	}

	UI::DrawHeader("Network", _termData);
	std::cout << " name            : " << _net.name
		<< "\n adapter name    : " << _net.adapterName << "\n";

	if (_net.ssid.length() != 0)
		std::cout << " ssid            : " << _net.ssid << "\n";

	if(_net.dnsName.length() != 0)
		std::cout << " dns name        : " << _net.dnsName << "\n";

	std::cout<< " connection type : " << _net.type << "\n";
	
	std::cout << " " << UI::AddPadding("ipv6 address    : ", _termData) << _net.ipv6Address
		<< "\n " << UI::AddPadding("ipv4 address    : ", _termData) << _net.ipv4Address
		<< "\n " << UI::AddPadding("subnet mask     : ", _termData) << _net.subnetMask
		<< "\n " << UI::AddPadding("default gateway : ", _termData) << _net.defaultGateway << std::endl;
}

void App::FileRender() const
{
	std::cout << "{"
	<< "\n  \"data\": {"
	<< "\n    \"cpu\": {"
	<< "\n      \"name\": \"" << _cpu.name
	<< "\",\n      \"sockets\": " << _cpu.sockets
	<< ",\n      \"physical_cores\": " << _cpu.physicalCores
	<< ",\n      \"logical_cores\": " << _cpu.logicalCores
	<< ",\n      \"base_frequency\": " << _cpu.baseFrequency
	<< "\n    },"
	<< "\n    \"ram\": {"
	<< "\n      \"total\": " << _ram.total
	<< ",\n      \"in_use\": " << _ram.total - _ram.available
	<< ",\n      \"available\": " << _ram.available
	<< "\n    },"
	<< "\n    \"disk\": {"
	<< "\n      \"total\": " << _disk.total
	<< ",\n      \"in_use\": " << _disk.total - _disk.available
	<< ",\n      \"available\": " << _disk.available
	<< "\n    },"
	<< "\n    \"gpu\": [";

	for (int i = 0; i < _gpus.size(); ++i)
	{
		const GPUData& gpu = _gpus[i];
		std::cout << "\n      {"
			<< "\n        \"name\": \"" << gpu.name
			<< "\",\n        \"dedicated_vram\": " << gpu.dedicatedVRAM
			<< ",\n        \"shared_vram\": " << gpu.sharedVRAM
			<< (i + 1 != _gpus.size() ? "\n      }," :"\n      }");
	}

	std::cout << "\n    ],\n    \"network\": {"
	<< "\n      \"name\": \"" << _net.name
	<< "\",\n      \"adapter_name\": \"" << _net.adapterName
	<< "\",\n      \"ssid\": \"" << _net.ssid
	<< "\",\n      \"dns_name\": \"" << _net.adapterName
	<< "\",\n      \"connection_type\": \"" << _net.type
	<< "\",\n      \"ipv6\": \"" << _net.ipv6Address
	<< "\",\n      \"ipv4\": \"" << _net.ipv4Address
	<< "\",\n      \"subnet_mask\": \"" << _net.subnetMask
	<< "\",\n      \"default_gateway\": \"" << _net.defaultGateway
	<< "\"\n    }"
	<< "\n  },"
	<< "\n  \"miku version\": \"" << MIKU_PEEK_VERSION
	<< "\"\n}" << std::endl;
}