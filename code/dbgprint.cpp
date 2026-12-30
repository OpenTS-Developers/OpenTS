/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2025 Electronic Arts Inc.
 * Copyright 2026 OpenTS contributors
 *
 * Contains material derived from Electronic Arts source code.
 * Modified by OpenTS contributors, 2026.
 * EA's GPLv3 Section 7 additional terms and supplemental warranty
 * disclaimers apply; see LICENSE.md.
 ******************************************************************************/

#include "always.h"

#include "dbgprint.h"

#include "opents_build.h"

#ifdef _WIN32
#include "win.h"

#include <conio.h>
#include <shellapi.h>
#else
#include <unistd.h>
#endif

#ifdef __APPLE__
#include <libxml/parser.h>
#endif

#include <atomic>
#include <chrono>
#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <ctime>
#include <filesystem>
#include <format>
#include <fstream>
#include <iostream>
#include <mutex>
#include <optional>
#include <regex>
#include <string>
#include <system_error>
#include <thread>
#include <vector>

#define CONSOLE_WINDOW_NAME "Debug Console"

#ifdef _DEBUG
static char const BuildType[] = "debug";
#else
static char const BuildType[] = "release";
#endif

static char const DebugTruncationNotice[] = "\n\n*** Log size limit reached. Nothing further will be written to this file. ***\n";

static constexpr size_t DEBUG_MESSAGE_MAX = 4096;
static constexpr unsigned DEBUG_LOG_MAX_AGE_DAYS = 14;
static constexpr uint64_t DEBUG_LOG_MAX_BYTES = (uint64_t)64 * 1024 * 1024;
// Room for the notice at the end.
static constexpr uint64_t DEBUG_LOG_NOTICE_RESERVE = sizeof(DebugTruncationNotice) - 1;
static constexpr uint64_t DEBUG_LOG_BUDGET = DEBUG_LOG_MAX_BYTES - DEBUG_LOG_NOTICE_RESERVE;
static constexpr size_t DEBUG_CONSOLE_REPLAY_MAX = 64 * 1024;

typedef std::chrono::time_point<std::chrono::system_clock> system_time_point;

class EarlyInitMessage
{
	public:
		EarlyInitMessage(const system_time_point & timestamp_utc_in, const std::string_view & text_in, bool with_prefix_in) :
			timestamp_utc(timestamp_utc_in),
			text(text_in),
			with_prefix(with_prefix_in)
		{
		}

		system_time_point timestamp_utc;
		std::string text;
		bool with_prefix;
};

// Lock the mutex before you call a function with _Locked in its name.
class DebugPrint
{
	private:
		DebugPrint() :
			Initialized(false),
			Destroyed(false),
			AtLineStart(true),
			ConsoleActive(false),
			File(NULL),
			FileBytesWritten(0),
#ifdef _WIN32
			DebugConsole(INVALID_HANDLE_VALUE),
			ConsoleBufFill(0),
#endif
			UTCtoLocal(std::chrono::seconds(0)),
			ArgsConsoleRequested(false),
			ArgsFullCommandLine(u8"(unknown)")
		{
		}

		~DebugPrint()
		{
			std::lock_guard<std::recursive_mutex> lock(Lock);

			if (!Initialized && EarlyLogReplay.has_value()) {
				std::cerr << "Warning: Messages logged with DebugString(), but Debug_Init() was never called!" << std::endl;
			}
#ifdef _WIN32
			Flush_Console_Locked();
#endif
			if (File) {
				fclose(File);
				File = NULL;
			}
			Destroyed = true;
		}

	public:
		static DebugPrint & instance(void)
		{
			static DebugPrint global_state;
			return global_state;
		}

		template<typename T>
		void Debug_Command_Line_Parse(int argc, const T * argv[]);
		std::filesystem::path Get_Logging_Directory(void);
		bool Enable_Console_Locked(void);
#ifdef _WIN32
		void Flush_Console_Locked(void);
#endif
		void Init_Locked(void);
		void Write_Text_Locked(char const * text, size_t length);
		void Write_Message_Locked(char const * buffer, size_t length, bool with_prefix, const system_time_point * msg_ts = NULL);
		void Write_Banner_Locked(const system_time_point & started_utc);
		void Emit(char const * buffer, size_t length, bool with_prefix);

		// Recursive, because these functions may write to the log themselves.
		std::recursive_mutex Lock;
		bool Initialized;
		std::atomic<bool> Destroyed;
		bool AtLineStart;
		bool ConsoleActive;
		std::filesystem::path Directory;
		std::filesystem::path FilePath;
		FILE * File;
		uint64_t FileBytesWritten;

#ifdef _WIN32
		HANDLE DebugConsole;
		char ConsoleBuf[BUFSIZ];
		size_t ConsoleBufFill;
#endif

		// Isn't updated if daylight saving time starts or ends during the game.
		std::chrono::seconds UTCtoLocal;

		// From the command line.
		bool ArgsConsoleRequested;
		std::u8string ArgsUserDirectory;
		std::u8string ArgsFullCommandLine;

		// Messages from before Debug_Init.
		std::optional<std::vector<EarlyInitMessage>> EarlyLogReplay;

		// The start of the log, for a console that is opened later.
		std::optional<std::string> ConsoleReplay;
};

static void Assign_Arg_String(std::u8string & arg_str, const std::u8string_view & value, const std::u8string_view & defVal)
{
	(void)defVal;
	arg_str = value;
}

#ifdef _WIN32
static void Assign_Arg_String(std::u8string & arg_str, const std::wstring_view & val_str, const std::u8string_view & defVal)
{
	int buf_siz = WideCharToMultiByte(CP_UTF8, 0, val_str.data(), val_str.size(), NULL, 0, NULL, NULL);
	if (buf_siz > 0) {
		arg_str.resize(buf_siz);
		int conv_count = WideCharToMultiByte(CP_UTF8, 0, val_str.data(), val_str.size(), reinterpret_cast<char *>(arg_str.data()), arg_str.size(), NULL, NULL);
		if (conv_count > 0) {
			if ((size_t)conv_count < arg_str.size()) {
				arg_str.resize(conv_count);
			}

			return;
		}
	}
	arg_str = defVal;
}
#endif

template<typename T>
// The log starts before the game reads the command line, so we look for our options here.
void DebugPrint::Debug_Command_Line_Parse(int argc, const T * argv[])
{
	if (argv == NULL) {
		return;
	}

	bool console_requested = false;
	std::basic_string<T> full_cmdline;
	std::basic_string<T> user_dir;

	// The log doesn't show the path of the EXE file, since it can contain the name of the user.
	for (int index = 1; index < argc; index++) {
		T const * token = argv[index];

		if (token[0] == L'-' && (token[1] == L'X' || token[1] == L'x')) {
			for (T const * code = token + 2; *code != L'\0'; code++) {
				if (*code == L'C' || *code == L'c') {
					console_requested = true;
					break;
				}
			}
		}

		if constexpr (sizeof(T) == 1) {

			const char * prefix = "-USERDIR=";
			size_t prefix_len = strlen(prefix);
			size_t token_len = strlen(reinterpret_cast<const char *>(token));

			if (token_len >= prefix_len && strnicmp(reinterpret_cast<const char *>(token), prefix, prefix_len) == 0) {
				user_dir = std::basic_string<T>(&token[prefix_len], token_len - prefix_len);
			}
		} else {
			const wchar_t * prefix = L"-USERDIR=";
			size_t prefix_len = wcslen(prefix);
			size_t token_len = wcslen(token);

			if (token_len >= prefix_len && _wcsnicmp(token, prefix, prefix_len) == 0) {
				user_dir = std::basic_string<T>(&token[prefix_len], token_len - prefix_len);
			}
		}

		if (index > 1) {
			full_cmdline.push_back(L' ');
		}
		full_cmdline += token;
	}
	if (full_cmdline.empty()) {
		ArgsFullCommandLine = u8"(none)";
	} else {
		Assign_Arg_String(ArgsFullCommandLine, full_cmdline, u8"(unknown)");
	}
	if (!user_dir.empty()) {
		Assign_Arg_String(ArgsUserDirectory, user_dir, u8"");
	}
	if (console_requested) {
		ArgsConsoleRequested = true;
	}
}


#ifdef _WIN32
static std::filesystem::path Get_Executable_Directory(void)
{
	std::vector<wchar_t> path_buf;
	path_buf.resize(MAX_PATH);

	DWORD path_len = 0;
	bool path_truncated;
	do {
		path_len = GetModuleFileNameW(GetModuleHandle(NULL), path_buf.data(), path_buf.size());
		path_truncated = false;

		if (path_len == 0) {
			break;
		} else if (path_len == path_buf.size()) {
			path_buf.resize(path_buf.size() * 2);
			path_truncated = true;
		}
	} while (path_truncated);

	if (path_len == 0) {
		return std::filesystem::path();
	}
	return std::filesystem::path(std::wstring_view(path_buf.data(), path_len)).remove_filename();
}
#endif


std::filesystem::path DebugPrint::Get_Logging_Directory(void)
{
	std::u8string_view user_dir = ArgsUserDirectory;
	size_t const first = user_dir.find_first_not_of(u8" \t");
	if (first != std::u8string_view::npos) {
		user_dir = user_dir.substr(first, user_dir.find_last_not_of(u8" \t") - first + 1);
		std::filesystem::path user_path(user_dir);

#ifdef _WIN32
		// The current folder is only changed to the folder of the EXE file later.
		if (user_path.is_relative()) {
			std::filesystem::path const exe_dir = Get_Executable_Directory();
			if (!exe_dir.empty()) {
				user_path = exe_dir / user_path;
			}
		}
#endif
		return user_path / u8"Debug";
	}

#if defined(_WIN32)

	std::filesystem::path const exe_dir = Get_Executable_Directory();
	if (!exe_dir.empty()) {
		return exe_dir / u8"Debug";
	}

#elif defined(__APPLE__)

	const char * home_path = getenv("HOME");
	if (home_path != NULL && home_path[0] != '\0') {
		return std::filesystem::path(std::u8string_view((const char8_t *)home_path, strlen(home_path))) / u8"Library" / u8"Logs" / u8"OpenTS";
	}

#else
	const char * state_path = getenv("XDG_STATE_HOME");
	if (state_path != NULL && state_path[0] != '\0') {
		return std::filesystem::path(std::u8string_view((const char8_t *)state_path, strlen(state_path))) / u8"OpenTS";
	}

	const char * home_path = getenv("HOME");
	if (home_path != NULL && home_path[0] != '\0') {
		return std::filesystem::path(std::u8string_view((const char8_t *)home_path, strlen(home_path))) / u8".local" / u8"state" / u8"OpenTS";
	}
#endif

	return std::filesystem::path(".") / "OpenTS-Logs";
}

/// <summary>
/// Returns true if the folder contains anything, even if no file was deleted. Doesn't delete
/// folders.
/// </summary>
/// <param name="pattern">A regular expression for the entire file name.</param>
/// <param name="days">With more than 3650, nothing is deleted.</param>
bool Delete_Files_Older_Than(const std::filesystem::path & directory, const std::string_view & pattern, unsigned int days)
{
	if (directory.empty() || pattern.empty() || days > 3650) {
		return (false);
	}

	std::regex regex(pattern.cbegin(), pattern.cend(), std::regex::basic | std::regex::icase);

	std::chrono::time_point now = std::chrono::file_clock::now();
	std::chrono::time_point cutoff = now - std::chrono::days(days);
	std::vector<std::filesystem::path> to_remove;
	bool dir_searched = false;

	std::error_code ec;
	for (auto iter = std::filesystem::directory_iterator {directory, ec}; iter != end(iter); iter.increment(ec)) {
		if (ec) {
			break;
		}
		const std::filesystem::directory_entry & dir_entry = *iter;
		const std::u8string fname = dir_entry.path().filename().u8string();
		const std::string_view fname_cast((const char *)fname.data(), fname.size());

		if (std::regex_match(fname_cast.cbegin(), fname_cast.cend(), regex)) {
			std::error_code entry_ec;
			std::filesystem::file_time_type const written = dir_entry.last_write_time(entry_ec);
			if (!entry_ec && written < cutoff && !dir_entry.is_directory(entry_ec) && !entry_ec) {
				to_remove.push_back(dir_entry.path());
			}
		}
		dir_searched = true;
	}
	for (auto const & path : to_remove) {
		std::filesystem::remove(path, ec);
	}

	return dir_searched;
}

#ifdef _WIN32

bool DebugPrint::Enable_Console_Locked(void)
{
	if (ConsoleActive) {
		return true;
	}

	if (!Initialized || !AllocConsole()) {
		return false;
	}

	SetConsoleTitle(CONSOLE_WINDOW_NAME);

	SetConsoleOutputCP(CP_UTF8);
	SetConsoleCP(CP_UTF8);

	// This makes printf work.
	FILE * stream = NULL;
	freopen_s(&stream, "CONOUT$", "w", stdout);
	freopen_s(&stream, "CONOUT$", "w", stderr);
	freopen_s(&stream, "CONIN$", "r", stdin);

	HANDLE output = CreateFile("CONOUT$", GENERIC_READ | GENERIC_WRITE,
										FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING, 0, NULL);
	HANDLE input = CreateFile("CONIN$", GENERIC_READ | GENERIC_WRITE,
										FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING, 0, NULL);

	if (output != INVALID_HANDLE_VALUE) {
		SetStdHandle(STD_OUTPUT_HANDLE, output);
		SetStdHandle(STD_ERROR_HANDLE, output);
	}

	if (input != INVALID_HANDLE_VALUE) {
		SetStdHandle(STD_INPUT_HANDLE, input);
	}

	DebugConsole = GetStdHandle(STD_OUTPUT_HANDLE);
	if (DebugConsole == NULL) {
		DebugConsole = INVALID_HANDLE_VALUE;
	}

	if (DebugConsole != INVALID_HANDLE_VALUE) {
		CONSOLE_SCREEN_BUFFER_INFO info;
		if (GetConsoleScreenBufferInfo(DebugConsole, &info)) {
			COORD size;
			size.X = info.dwSize.X;
			size.Y = 4096;	// Lines.
			SetConsoleScreenBufferSize(DebugConsole, size);
		}
	}

	// Closing the console would end the game, so remove the close button.
	HWND console_window = GetConsoleWindow();
	if (console_window != NULL) {
		HMENU menu = GetSystemMenu(console_window, FALSE);
		if (menu != NULL) {
			DeleteMenu(menu, SC_CLOSE, MF_BYCOMMAND);
		}
	}

	ConsoleBufFill = 0;
	ConsoleActive = true;

	if (DebugConsole != INVALID_HANDLE_VALUE && ConsoleReplay.has_value() && !ConsoleReplay->empty()) {
		DWORD actual;
		WriteConsole(DebugConsole, ConsoleReplay->data(), (DWORD)ConsoleReplay->size(), &actual, NULL);
	}
	ConsoleReplay.reset();
	return true;
}


void DebugPrint::Flush_Console_Locked(void)
{
	if (ConsoleActive && ConsoleBufFill > 0) {
		DWORD actual;
		WriteConsole(DebugConsole, ConsoleBuf, (DWORD)ConsoleBufFill, &actual, NULL);
	}
	ConsoleBufFill = 0;
}

#else

bool DebugPrint::Enable_Console_Locked(void)
{
	if (ConsoleActive) {
		return true;
	}

	if (!Initialized) {
		return false;
	}

	ConsoleActive = true;

	if (ConsoleReplay.has_value() && !ConsoleReplay->empty()) {
		std::cout << *ConsoleReplay;
		std::cout.flush();
	}
	ConsoleReplay.reset();
	return true;
}
#endif


static std::chrono::seconds Get_UTC_Local_Offset(system_time_point reference_time)
{
	time_t utc_time = std::chrono::system_clock::to_time_t(reference_time);
	struct tm buf;

#ifdef _WIN32
	errno_t rc = localtime_s(&buf, &utc_time);
	if (rc != 0) {
		return std::chrono::seconds(0);
	}
#else
	struct tm * ret = localtime_r(&utc_time, &buf);
	if (ret == NULL) {
		return std::chrono::seconds(0);
	}
#endif
	const std::chrono::hh_mm_ss time_local {std::chrono::seconds((((buf.tm_hour * 60) + buf.tm_min) * 60) + buf.tm_sec)};
	const std::chrono::year_month_day date_local {std::chrono::year(buf.tm_year + 1900) / (buf.tm_mon + 1) / buf.tm_mday};

	const auto ref_time_utc_rounded = std::chrono::time_point_cast<std::chrono::seconds>(std::chrono::system_clock::from_time_t(utc_time));
	const auto ref_time_local = std::chrono::time_point_cast<std::chrono::seconds>(std::chrono::sys_days {date_local} + time_local.to_duration());

	return ref_time_local - ref_time_utc_rounded;
}


void DebugPrint::Init_Locked(void)
{
	if (Initialized) {
		return;
	}

	system_time_point now_utc;

	// The log starts with its first message.
	if (EarlyLogReplay.has_value() && !EarlyLogReplay->empty()) {
		now_utc = (*EarlyLogReplay)[0].timestamp_utc;
	} else {
		now_utc = std::chrono::system_clock::now();
	}

	UTCtoLocal = Get_UTC_Local_Offset(now_utc);

	const auto now_local_sec = std::chrono::time_point_cast<std::chrono::seconds>(now_utc + UTCtoLocal);
	Directory = Get_Logging_Directory();

	if (File != NULL) {
		fclose(File);
		File = NULL;
	}

	std::error_code ec;
	std::filesystem::create_directories(Directory, ec);
	if (ec) {
		Directory.clear();
	} else {
		Delete_Files_Older_Than(Directory, "DEBUG_.*\\.LOG", DEBUG_LOG_MAX_AGE_DAYS);
		FilePath = Directory / std::format("DEBUG_{:%d-%m-%Y_%H-%M-%S}.LOG", now_local_sec);

#ifdef _WIN32
		File = _wfopen(FilePath.c_str(), L"wxb");
#else
		File = fopen(FilePath.c_str(), "wxb");
#endif

		// Another game may have been started in the same second.
		if (File == NULL) {
#ifdef _WIN32
			DWORD process_id = GetCurrentProcessId();
#else
			pid_t process_id = getpid();
#endif
			FilePath = Directory / std::format("DEBUG_{:%d-%m-%Y_%H-%M-%S}_{}.LOG", now_local_sec, process_id);

#ifdef _WIN32
			File = _wfopen(FilePath.c_str(), L"wxb");
#else
			File = fopen(FilePath.c_str(), "wxb");
#endif
		}

		if (File == NULL) {
			FilePath.clear();
		}
	}
	Initialized = true;

	if (ArgsConsoleRequested) {
		Enable_Console_Locked();
	}

	Write_Banner_Locked(now_utc);

	if (EarlyLogReplay.has_value()) {
		for (const EarlyInitMessage & msg : *EarlyLogReplay) {
			Write_Message_Locked(msg.text.data(), msg.text.size(), msg.with_prefix, &msg.timestamp_utc);
		}
	}
	EarlyLogReplay.reset();
}


// The text needs a 0 at the end for OutputDebugString.
void DebugPrint::Write_Text_Locked(char const * text, size_t length)
{
	if (text == NULL || length == 0) {
		return;
	}

	bool should_flush = false;
	if (text[length - 1] == '\n') {
		should_flush = true;
	}

	if (File != NULL && !ferror(File)) {

		size_t file_bytes_total = std::min(FileBytesWritten + length, DEBUG_LOG_BUDGET);
		if (file_bytes_total > FileBytesWritten) {
			fwrite(text, 1, file_bytes_total - FileBytesWritten, File);
			FileBytesWritten = file_bytes_total;
		}

		if (file_bytes_total == DEBUG_LOG_BUDGET) {
			fwrite(DebugTruncationNotice, 1, DEBUG_LOG_NOTICE_RESERVE, File);
			fclose(File);
			File = NULL;
		} else if (should_flush) {
			fflush(File);
		}

	} else if (File != NULL) {
		fclose(File);
		File = NULL;
	}

#ifdef _WIN32
	// OutputDebugString is slow without a debugger.
	if (IsDebuggerPresent()) {
		OutputDebugString(text);
	}
#endif

	if (ConsoleActive) {
#ifdef _WIN32
		size_t to_write = length;
		size_t wrote_bytes = 0;

		while (to_write > 0) {
			size_t free_bytes = sizeof(ConsoleBuf) - ConsoleBufFill;
			size_t can_write = std::min(free_bytes, to_write);

			if (can_write == 0) {
				Flush_Console_Locked();
				free_bytes = sizeof(ConsoleBuf);
				can_write = std::min(free_bytes, to_write);
			}

			if (can_write > 0) {
				memcpy(&ConsoleBuf[ConsoleBufFill], &text[wrote_bytes], can_write);
				ConsoleBufFill += can_write;
				wrote_bytes += can_write;
				to_write -= can_write;
			}
		}

		if (should_flush || ConsoleBufFill == sizeof(ConsoleBuf)) {
			Flush_Console_Locked();
		}
#else
		std::cout.write(text, length);
		if (should_flush) {
			std::cout.flush();
		}
#endif
	} else {
		if (!ConsoleReplay.has_value()) {
			ConsoleReplay.emplace();
		}
		if (ConsoleReplay->size() + length <= DEBUG_CONSOLE_REPLAY_MAX) {
			ConsoleReplay->append(text, length);
		}
	}
}


// with_prefix adds the time at the start of a line.
void DebugPrint::Write_Message_Locked(char const * buffer, size_t length, bool with_prefix, const system_time_point * msg_ts)
{
	if (length == 0 || buffer == NULL) {
		return;
	}

	if (!Initialized) {
		if (!EarlyLogReplay.has_value()) {
			EarlyLogReplay.emplace();
		}
		EarlyLogReplay->emplace_back(std::chrono::system_clock::now(), std::string_view(buffer, length), with_prefix);
		return;
	}

	if (with_prefix && AtLineStart) {
		system_time_point now_utc;

		if (msg_ts != NULL) {
			now_utc = *msg_ts;
		} else {
			now_utc = std::chrono::system_clock::now();
		}

		// Debug builds are too slow with the time zone functions and std::format here.
		const auto now_utc_millis = std::chrono::time_point_cast<std::chrono::milliseconds>(now_utc + UTCtoLocal);

		auto millis = now_utc_millis.time_since_epoch().count();
		auto secs   = millis / 1000;
		auto mins   = secs / 60;
		auto hours  = mins / 60;

		unsigned int hours_field  = hours  % 24;
		unsigned int mins_field   = mins   % 60;
		unsigned int secs_field   = secs   % 60;
		unsigned int millis_field = millis % 1000;

		char timestamp_buf[16];
		timestamp_buf[0]  = '[';
		timestamp_buf[1]  = '0' + hours_field / 10;
		timestamp_buf[2]  = '0' + hours_field % 10;
		timestamp_buf[3]  = ':';
		timestamp_buf[4]  = '0' + mins_field / 10;
		timestamp_buf[5]  = '0' + mins_field % 10;
		timestamp_buf[6]  = ':';
		timestamp_buf[7]  = '0' + secs_field / 10;
		timestamp_buf[8]  = '0' + secs_field % 10;
		timestamp_buf[9]  = '.';
		timestamp_buf[10] = '0' + millis_field / 100;
		timestamp_buf[11] = '0' + (millis_field / 10) % 10;
		timestamp_buf[12] = '0' + millis_field % 10;
		timestamp_buf[13] = ']';
		timestamp_buf[14] = ' ';
		timestamp_buf[15] = '\0';

		Write_Text_Locked(timestamp_buf, 15);
	}

	Write_Text_Locked(buffer, length);
	AtLineStart = buffer[length - 1] == '\n';
}


#if defined(__APPLE__)
static std::string Get_PLIST_Version(const char * plist_path)
{
	std::error_code ec;
	bool file_exists = std::filesystem::exists(std::filesystem::path {(const char8_t *)plist_path}, ec);
	if (ec || !file_exists) {
		return std::string();
	}

	xmlDocPtr doc = xmlParseFile(plist_path);
	if (doc == NULL) {
		return std::string();
	}

	xmlNodePtr root = xmlDocGetRootElement(doc);
	if (root == NULL) {
		xmlFreeDoc(doc);
		return std::string();
	}

	if (xmlStrcmp(root->name, (const xmlChar *)"plist") != 0) {
		xmlFreeDoc(doc);
		return std::string();
	}
	xmlNodePtr dict = NULL;

	for (xmlNodePtr iter = root->xmlChildrenNode; iter != NULL; iter = iter->next) {
		if (xmlStrcmp(iter->name, (const xmlChar *)"dict") == 0) {
			dict = iter;
			break;
		}
	}
	if (dict == NULL) {
		xmlFreeDoc(doc);
		return std::string();
	}

	enum {
		OSX_PLIST_BUILD = 0,
		OSX_PLIST_COPYRIGHT = 1,
		OSX_PLIST_PRODUCT = 2,
		OSX_PLIST_VER = 3,
		OSX_PLIST_UNKNOWN = 4
	} next_plist_item;

	std::string build;
	std::string copyright;
	std::string product;
	std::string ver;

	next_plist_item = OSX_PLIST_UNKNOWN;
	bool have_data = false;
	for (xmlNodePtr iter = dict->xmlChildrenNode; iter != NULL; iter = iter->next) {
		if (xmlStrcmp(iter->name, (const xmlChar *)"key") == 0) {
			next_plist_item = OSX_PLIST_UNKNOWN;
			xmlChar * key = NULL;
			if (iter->xmlChildrenNode) {
				key = xmlNodeListGetString(doc, iter->xmlChildrenNode, 1);
			}
			if (key != NULL) {
				if (xmlStrcmp(key, (const xmlChar *)"ProductBuildVersion") == 0) {
					next_plist_item = OSX_PLIST_BUILD;
				} else if (xmlStrcmp(key, (const xmlChar *)"ProductCopyright") == 0) {
					next_plist_item = OSX_PLIST_COPYRIGHT;
				} else if (xmlStrcmp(key, (const xmlChar *)"ProductName") == 0) {
					next_plist_item = OSX_PLIST_PRODUCT;
				} else if (xmlStrcmp(key, (const xmlChar *)"ProductUserVisibleVersion") == 0) {
					next_plist_item = OSX_PLIST_VER;
				}
				xmlFree(key);
			}
		} else if (next_plist_item < OSX_PLIST_UNKNOWN && xmlStrcmp(iter->name, (const xmlChar *)"string") == 0) {
			xmlChar * val = NULL;
			if (iter->xmlChildrenNode) {
				val = xmlNodeListGetString(doc, iter->xmlChildrenNode, 1);
			}
			if (val != NULL) {
				switch (next_plist_item) {
				case OSX_PLIST_BUILD:
					build = (const char *)val;
					have_data = true;
					break;
				case OSX_PLIST_COPYRIGHT:
					copyright = (const char *)val;
					have_data = true;
					break;
				case OSX_PLIST_PRODUCT:
					product = (const char *)val;
					have_data = true;
					break;
				case OSX_PLIST_VER:
					ver = (const char *)val;
					have_data = true;
					break;
				default:
					break;
				}
				xmlFree(val);
			}
		}
	}

	xmlFreeDoc(doc);

	if (have_data) {
		return std::format("{} {} (build {}), Copyright {}", product, ver, build, copyright);
	} else {
		return std::string();
	}
}
#elif !defined(_WIN32)


static std::string Strip_Quotes(const std::string_view & input)
{
	std::string ret;
	bool escape = false;

	for (const char & c : input) {
		switch (c) {
		case '\\':
			if (!escape) {
				escape = true;
			} else {
				ret.push_back(c);
				escape = false;
			}
			break;
		case '"':
			if (escape) {
				ret.push_back(c);
				escape = false;
			}
			break;
		default:
			ret.push_back(c);
			escape = false;
		}
	}
	return ret;
}


static std::string Get_OS_Release_Version(const std::filesystem::path & path)
{
	std::ifstream file(path);

	if (!file.is_open() || !file) {
		return std::string();
	}

	std::string name;
	std::string version;
	std::string pretty_name;

	std::regex name_regex("NAME=\\(.*\\)", std::regex::basic);
	std::regex ver_regex("VERSION=\\(.*\\)", std::regex::basic);
	std::regex pretty_name_regex("PRETTY_NAME=\\(.*\\)", std::regex::basic);

	for (std::string line; std::getline(file, line);) {

		std::smatch results;
		if (name.empty() && std::regex_match(line, results, name_regex) && results.size() > 1) {
			name = results[1];
			if (name[0] == '"') {
				name = Strip_Quotes(name);
			}
			continue;
		}
		if (version.empty() && std::regex_match(line, results, ver_regex) && results.size() > 1) {
			version = results[1];
			if (version[0] == '"') {
				version = Strip_Quotes(version);
			}
			continue;
		}
		if (pretty_name.empty() && std::regex_match(line, results, pretty_name_regex) && results.size() > 1) {
			pretty_name = results[1];
			if (pretty_name[0] == '"') {
				pretty_name = Strip_Quotes(pretty_name);
			}
			continue;
		}
	}

	if (!pretty_name.empty()) {
		return pretty_name;

	} else if (!name.empty() && !version.empty()) {
		return std::format("{} {}", name, version);

	} else if (!version.empty()) {
		return std::format("{} {}", "Linux", version);

	} else {
		return name;
	}
}
#endif /* !defined(__WIN32) && !defined(__APPLE__) */


#ifndef _WIN32
static std::string Get_UNAME(void)
{
	std::string buffer;
	FILE * stream = popen("uname -a", "r");

	if (stream) {
		for (int c = getc(stream); c != EOF; c = getc(stream)) {
			buffer.push_back(c);
		}
		int status = pclose(stream);

		if (status == 0) {
			while (buffer.back() == '\n') {
				buffer.pop_back();
			}
		} else {
			buffer.clear();
		}
	}

	return buffer;
}
#endif


void DebugPrint::Write_Banner_Locked(const system_time_point & started_utc)
{
	static char const Wordmark[] =
R"ART(
  ___                  _____ ____
 / _ \ _ __   ___ _ __|_   _/ ___|
| | | | '_ \ / _ \ '_ \ | | \___ \
| |_| | |_) |  __/ | | || |  ___) |
 \___/| .__/ \___|_| |_||_| |____/
      |_|

)ART";

	Write_Message_Locked(&Wordmark[1], sizeof(Wordmark) - 2, false);

	std::string line;

	std::format_to(std::back_inserter(line), "Version  : OpenTS {} ({} {} build)\n", OPENTS_VERSION, OPENTS_ARCH, BuildType);
	Write_Message_Locked(line.data(), line.size(), false);
	line.clear();

	std::format_to(std::back_inserter(line), "Commit   : {} on {}{}\n", OPENTS_COMMIT, OPENTS_BRANCH, OPENTS_COMMIT_DIRTY ? " (modified)" : "");
	Write_Message_Locked(line.data(), line.size(), false);
	line.clear();

	std::format_to(std::back_inserter(line), "Committed: {}\n", OPENTS_COMMIT_DATE);
	Write_Message_Locked(line.data(), line.size(), false);
	line.clear();


	const auto started_utc_sec = std::chrono::time_point_cast<std::chrono::seconds>(started_utc);
	const auto started_local_sec = started_utc_sec + UTCtoLocal;

	std::format_to(std::back_inserter(line), "Started  : {}\n", started_local_sec);
	Write_Message_Locked(line.data(), line.size(), false);
	line.clear();

#ifdef _WIN32
	// GetVersionEx can return the number of an older Windows version.
	std::string system = "unknown";
	HMODULE ntdll = GetModuleHandle("ntdll.dll");
	if (ntdll != NULL) {
		typedef LONG(WINAPI * RtlGetVersionType)(PRTL_OSVERSIONINFOW);
		RtlGetVersionType const rtl_get_version = (RtlGetVersionType)GetProcAddress(ntdll, "RtlGetVersion");

		if (rtl_get_version != NULL) {
			RTL_OSVERSIONINFOW version = {0};
			version.dwOSVersionInfoSize = sizeof(version);
			if (rtl_get_version(&version) == 0) {
				system = std::format("Windows {}.{}.{}", version.dwMajorVersion, version.dwMinorVersion, version.dwBuildNumber);
			}
		}
	}
	std::format_to(std::back_inserter(line), "System   : {}\n", system);
	Write_Message_Locked(line.data(), line.size(), false);
	line.clear();

	// This should be 65001 (UTF-8). Before Windows 10 version 1903, it is the code page of the
	// system.
	std::format_to(std::back_inserter(line), "Codepage : ANSI {}, OEM {}\n", GetACP(), GetOEMCP());
	Write_Message_Locked(line.data(), line.size(), false);
	line.clear();

#else
	std::string system;
	std::string uname;

#if defined(__APPLE__)
	system = Get_PLIST_Version("/System/Library/CoreServices/.SystemVersionPlatform.plist");
	if (system.empty()) {
		system = Get_PLIST_Version("/System/Library/CoreServices/SystemVersion.plist");
	}
	if (system.empty()) {
		system = Get_PLIST_Version("/System/Library/CoreServices/ServerVersion.plist");
	}
#else
	system = Get_OS_Release_Version(u8"/etc/os-release");
	if (system.empty()) {
		system = Get_OS_Release_Version(u8"/usr/lib/os-release");
	}
#endif
	uname = Get_UNAME();

	if (system.empty() && !uname.empty()) {
		std::swap(system, uname);
	}
	if (system.empty()) {
		system = "unknown";
	}

	std::format_to(std::back_inserter(line), "System   : {}\n", system);
	Write_Message_Locked(line.data(), line.size(), false);
	line.clear();

	if (!uname.empty()) {
		std::format_to(std::back_inserter(line), "uname -a : {}\n", uname);
		Write_Message_Locked(line.data(), line.size(), false);
		line.clear();
	}
#endif

	std::format_to(std::back_inserter(line), "Options  : {}\n", std::string_view((const char *)ArgsFullCommandLine.data(), ArgsFullCommandLine.size()));
	Write_Message_Locked(line.data(), line.size(), false);
	line.clear();

	static char const Footer[] = "--------------------------------------------------------------------------------\n";
	Write_Message_Locked(Footer, sizeof(Footer) - 1, false);
}


void DebugPrint::Emit(char const * buffer, size_t length, bool with_prefix)
{
	std::lock_guard<std::recursive_mutex> lock(Lock);
	if (Destroyed) {
		return;
	}
	Write_Message_Locked(buffer, length, with_prefix);
}


/// <summary>
/// Call this as early as possible. Messages from before are written to the log now.
/// </summary>
void Debug_Init(int argc, char const * argv[])
{
	DebugPrint & dbg = DebugPrint::instance();
	if (dbg.Destroyed) {
		return;
	}
	std::lock_guard<std::recursive_mutex> lock(dbg.Lock);

	if (!dbg.Initialized) {
		dbg.Debug_Command_Line_Parse(argc, (const char8_t **)argv);
		dbg.Init_Locked();
	}
}


#ifdef _WIN32

void Debug_Init(int argc, wchar_t const * argv[])
{
	DebugPrint & dbg = DebugPrint::instance();
	if (dbg.Destroyed) {
		return;
	}
	std::lock_guard<std::recursive_mutex> lock(dbg.Lock);

	if (!dbg.Initialized) {
		dbg.Debug_Command_Line_Parse(argc, argv);
		dbg.Init_Locked();
	}
}

void Debug_Init(void)
{
	DebugPrint & dbg = DebugPrint::instance();
	if (dbg.Destroyed) {
		return;
	}
	std::lock_guard<std::recursive_mutex> lock(dbg.Lock);

	if (!dbg.Initialized) {
		int argc = 0;
		LPWSTR * argv = CommandLineToArgvW(GetCommandLineW(), &argc);

		dbg.Debug_Command_Line_Parse(argc, (const wchar_t **)argv);
		LocalFree(argv);

		dbg.Init_Locked();
	}
}

#endif


/// <summary>
/// Call Debug_Init first, otherwise this returns false. The console starts with the older messages.
/// </summary>
bool Debug_Enable_Console(void)
{
	DebugPrint & dbg = DebugPrint::instance();
	if (dbg.Destroyed) {
		return false;
	}
	std::lock_guard<std::recursive_mutex> lock(dbg.Lock);

	return dbg.Enable_Console_Locked();
}


/// <summary>
/// Call this at the end of the program, so that the console stays open until a key is pressed.
/// </summary>
void Debug_Console_Hold(void)
{
#ifdef _WIN32
	DebugPrint & dbg = DebugPrint::instance();
	if (dbg.Destroyed) {
		return;
	}
	{
		std::lock_guard<std::recursive_mutex> lock(dbg.Lock);

		if (!dbg.ConsoleActive) {
			return;
		}
		dbg.Flush_Console_Locked();
	}
	std::cout << "Press any key to close this window." << std::endl;
	_getch();
#endif
}


/// <summary>
/// Empty if there is no log file. Don't call this after a crash, because it could hang.
/// </summary>
std::filesystem::path Debug_Log_File_Path(void)
{
	DebugPrint & dbg = DebugPrint::instance();
	if (dbg.Destroyed) {
		return "";
	}
	std::lock_guard<std::recursive_mutex> lock(dbg.Lock);

	return (dbg.FilePath);
}


/// <summary>
/// Empty if the folder couldn't be created.
/// </summary>
std::filesystem::path Debug_Directory(void)
{
	DebugPrint & dbg = DebugPrint::instance();
	if (dbg.Destroyed) {
		return "";
	}
	std::lock_guard<std::recursive_mutex> lock(dbg.Lock);

	return (dbg.Directory);
}


class PrintfBuffer
{
	public:
		PrintfBuffer() : Destroyed(false) {}
		~PrintfBuffer() { Destroyed = true; }

		std::vector<char> Vec;
		bool Destroyed;
};

static void DebugString_Perform(bool with_prefix, char const * fmt, va_list va_in)
{
	DebugPrint & dbg = DebugPrint::instance();
	if (dbg.Destroyed) {
		return;
	}

	static thread_local PrintfBuffer t_PrintfBuf;
	int printf_bytes;

	if (t_PrintfBuf.Destroyed) {
		return;
	}

	if (t_PrintfBuf.Vec.size() < DEBUG_MESSAGE_MAX) {

		t_PrintfBuf.Vec.reserve(DEBUG_MESSAGE_MAX);
		t_PrintfBuf.Vec.resize(DEBUG_MESSAGE_MAX);
	}

	va_list va;
	va_copy(va, va_in);
	printf_bytes = vsnprintf((t_PrintfBuf.Vec.size() != 0) ? t_PrintfBuf.Vec.data() : NULL, t_PrintfBuf.Vec.size(), fmt, va);
	va_end(va);

	// Some versions of vsnprintf return -1 if the text doesn't fit.
	if (printf_bytes < 0 && t_PrintfBuf.Vec.size() > 0) {
		va_copy(va, va_in);
		printf_bytes = vsnprintf(NULL, 0, fmt, va);
		va_end(va);
	}

	if (printf_bytes > 0 && (size_t)(printf_bytes + 1) > t_PrintfBuf.Vec.size()) {
		t_PrintfBuf.Vec.resize(printf_bytes + 1);

		va_copy(va, va_in);
		printf_bytes = vsnprintf(t_PrintfBuf.Vec.data(), t_PrintfBuf.Vec.size(), fmt, va);
		va_end(va);
	}

	if (printf_bytes > 0 && t_PrintfBuf.Vec.size() > 0) {
		std::vector<char>::size_type printf_bytes_u = printf_bytes;
		std::vector<char>::size_type text_bytes = std::min(printf_bytes_u, t_PrintfBuf.Vec.size() - 1);
		t_PrintfBuf.Vec[text_bytes] = '\0';

		dbg.Emit(t_PrintfBuf.Vec.data(), text_bytes, with_prefix);
	}

	// Free the memory after a very long message.
	if (t_PrintfBuf.Vec.size() > DEBUG_MESSAGE_MAX * 2) {
		t_PrintfBuf.Vec.resize(DEBUG_MESSAGE_MAX);
		t_PrintfBuf.Vec.shrink_to_fit();
	}
}


void __cdecl DebugString(char const * fmt, ...)
{
#ifdef _WIN32
	// The caller may still need the error codes.
	DWORD const last_error = GetLastError();
#endif
	int const last_errno = errno;

	va_list va;
	va_start(va, fmt);
	DebugString_Perform(true, fmt, va);
	va_end(va);

	errno = last_errno;
#ifdef _WIN32
	SetLastError(last_error);
#endif
}


/// <summary>
/// Without the time at the start of the line.
/// </summary>
void __cdecl DebugStringNoPrefix(char const * fmt, ...)
{
#ifdef _WIN32
	DWORD const last_error = GetLastError();
#endif
	int const last_errno = errno;

	va_list va;
	va_start(va, fmt);
	DebugString_Perform(false, fmt, va);
	va_end(va);

	errno = last_errno;
#ifdef _WIN32
	SetLastError(last_error);
#endif
}


#ifdef _WIN32

/// <summary>
/// The text is valid until the thread calls this again. Empty if Windows has no text for the error.
/// </summary>
char const * Last_Error_Text(unsigned long error)
{
	static thread_local char message_buffer[256];

	if (FormatMessage(FORMAT_MESSAGE_FROM_SYSTEM, NULL, error, MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), message_buffer, sizeof(message_buffer), NULL) == 0) {
		message_buffer[0] = '\0';
	}

	return (message_buffer);
}

#endif
