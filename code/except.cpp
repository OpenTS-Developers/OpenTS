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

/***********************************************************************************************
 ***              C O N F I D E N T I A L  ---  W E S T W O O D  S T U D I O S               ***
 ***********************************************************************************************
 *                                                                                             *
 *                 Project Name : Command & Conquer                                            *
 *                                                                                             *
 *                     $Archive:: /Commando/Code/wwlib/Except.cpp                             $*
 *                                                                                             *
 *                      $Author:: Steve_t                                                     $*
 *                                                                                             *
 *                     $Modtime:: 2/07/02 12:28p                                              $*
 *                                                                                             *
 *                    $Revision:: 14                                                          $*
 *                                                                                             *
 *---------------------------------------------------------------------------------------------*
 *                                                                                             *
 *                                                                                             *
 *                                                                                             *
 *                                                                                             *
 *                                                                                             *
 *                                                                                             *
 *---------------------------------------------------------------------------------------------*
 * Functions:                                                                                  *
 *                                                                                             *
 * Exception_Proc -- Windows dialog callback for the exception dialog                          *
 * Exception_Dialog -- Brings up the exception options dialog.                                 *
 * Add_Txt -- Add the given text to the machine state dump buffer.                             *
 * Dump_Exception_Info -- Dump machine state information into a buffer                         *
 * Exception_Handler -- Exception handler filter function                                      *
 * - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - */

#include "always.h"

#include "except.h"

#if defined(_WIN32)

#include "misc.h"
#include "proto/wire.h"
#include "resource.h"
#include "version.h"
#include "win.h"

#include <commctrl.h>
#include <crtdbg.h>
#include <dbghelp.h>
#include <tlhelp32.h>

#include <atomic>
#include <chrono>
#include <cmath>
#include <csignal>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <eh.h>
#include <exception>
#include <thread>

#define MS_VC_THREAD_NAME_EXCEPTION			0x406D1388
#define MS_CPP_EXCEPTION					0xE06D7363

#define EXCEPTION_REPORT_SIZE				0x20000
#define EXCEPTION_SCRATCH_SIZE				2048	// The longest text of one Exception_Printf call.
#define NUM_CODE_BYTES 32
#define MAX_STACK_DUMP						512
#define MAX_FRAME_DEPTH						128
#define MAX_MODULE_COUNT					256
#define EXCEPTION_STACK_GUARANTEE			(64 * 1024)	// What is left for the handler after a stack overflow.
#define DUMPER_TIMEOUT_MS					60000
#define LOG_TAIL_BYTES						(256 * 1024)
#define EXCEPTION_FOLDER_DAYS				30
#define RESULT_PREFIX_SIZE					(64 * 1024)	// The largest result file.

#if defined(_M_X64)

#define MACHINE_TYPE						IMAGE_FILE_MACHINE_AMD64
#define ADDRESS_FORMAT						"%016IX"
#define ADDRESS_UNREADABLE					"????????????????"

static DWORD_PTR Instruction_Pointer(CONTEXT const * context)
{
	return((DWORD_PTR)context->Rip);
}

static DWORD_PTR Stack_Pointer(CONTEXT const * context)
{
	return((DWORD_PTR)context->Rsp);
}

static DWORD_PTR Frame_Pointer(CONTEXT const * context)
{
	return((DWORD_PTR)context->Rbp);
}

#elif defined(_M_IX86)

#define MACHINE_TYPE						IMAGE_FILE_MACHINE_I386
#define ADDRESS_FORMAT						"%08IX"
#define ADDRESS_UNREADABLE					"????????"

static DWORD_PTR Instruction_Pointer(CONTEXT const * context)
{
	return(context->Eip);
}

static DWORD_PTR Stack_Pointer(CONTEXT const * context)
{
	return(context->Esp);
}

static DWORD_PTR Frame_Pointer(CONTEXT const * context)
{
	return(context->Ebp);
}

#else
#error "The crash handler supports x86 and x64 only."
#endif

// DbgHelp can only be used by one thread at a time.
//
static CRITICAL_SECTION DbgHelpLock;
static bool DbgHelpLockReady = false;

enum class SymbolStateType
{
	Uninitialized,
	Initializing,
	Ready
};

static std::atomic<SymbolStateType> SymbolState { SymbolStateType::Uninitialized };
// True if the PDB file of the game was found.
static bool SymbolsVerified = false;

// Other threads that crash after this one don't get a report.
static std::atomic<DWORD> FirstCrashThreadId { 0 };
// Only set if the crashed thread writes the report itself.
static std::atomic<DWORD> DumpingThreadId { 0 };
static std::atomic<DWORD> DumperThreadId { 0 };
static std::atomic<int> RecursionCount { 0 };

static HANDLE DumperThread = NULL;
static HANDLE DumperWakeEvent = NULL;
static HANDLE ArtifactsWrittenEvent = NULL;

// Copies for the thread that writes the report.
static EXCEPTION_RECORD SavedRecord;
static CONTEXT SavedContext;
static EXCEPTION_POINTERS SavedPointers;
static DWORD CrashedThreadId = 0;
static SYSTEMTIME CrashTime;

static DWORD MainThreadId = 0;
static char ExecutableDirectory[MAX_PATH];
static char ExecutablePath[MAX_PATH];
static char ArtifactFolder[MAX_PATH];
static char RegisteredLogFile[MAX_PATH];
static char FullDumpPath[MAX_PATH];

// The heap can be damaged, so the report uses fixed buffers.
static char ExceptionReport[EXCEPTION_REPORT_SIZE];
static unsigned ExceptionReportLength = 0;
static bool ExceptionReportFinished = false;
static char PendingMessage[1024];

struct ModuleEntryType
{
	DWORD_PTR Base;
	DWORD_PTR End;
	char Name[64];
	char Path[MAX_PATH];
};

static ModuleEntryType ModuleTable[MAX_MODULE_COUNT];
static unsigned ModuleCount = 0;

struct ExceptionCodeType
{
	DWORD Code;
	char const * Name;
	char const * Description;
};

static ExceptionCodeType const ExceptionCodes[] = {
	{ EXCEPTION_ACCESS_VIOLATION, "EXCEPTION_ACCESS_VIOLATION",
		"The thread tried to read from or write to a virtual address it does not have access to." },
	{ EXCEPTION_DATATYPE_MISALIGNMENT, "EXCEPTION_DATATYPE_MISALIGNMENT",
		"The thread tried to read or write misaligned data on hardware that does not fix it up." },
	{ EXCEPTION_BREAKPOINT, "EXCEPTION_BREAKPOINT",
		"A breakpoint was encountered." },
	{ EXCEPTION_SINGLE_STEP, "EXCEPTION_SINGLE_STEP",
		"A trace trap signaled that one instruction has executed." },
	{ EXCEPTION_ARRAY_BOUNDS_EXCEEDED, "EXCEPTION_ARRAY_BOUNDS_EXCEEDED",
		"The thread tried to access an array element that is out of bounds." },
	{ EXCEPTION_FLT_DENORMAL_OPERAND, "EXCEPTION_FLT_DENORMAL_OPERAND",
		"An operand in a floating point operation is denormal." },
	{ EXCEPTION_FLT_DIVIDE_BY_ZERO, "EXCEPTION_FLT_DIVIDE_BY_ZERO",
		"The thread tried to divide a floating point value by a floating point zero." },
	{ EXCEPTION_FLT_INEXACT_RESULT, "EXCEPTION_FLT_INEXACT_RESULT",
		"The result of a floating point operation cannot be represented exactly." },
	{ EXCEPTION_FLT_INVALID_OPERATION, "EXCEPTION_FLT_INVALID_OPERATION",
		"A floating point exception that is not otherwise represented." },
	{ EXCEPTION_FLT_OVERFLOW, "EXCEPTION_FLT_OVERFLOW",
		"The exponent of a floating point operation is greater than its type allows." },
	{ EXCEPTION_FLT_STACK_CHECK, "EXCEPTION_FLT_STACK_CHECK",
		"The floating point stack overflowed or underflowed." },
	{ EXCEPTION_FLT_UNDERFLOW, "EXCEPTION_FLT_UNDERFLOW",
		"The exponent of a floating point operation is less than its type allows." },
	{ EXCEPTION_INT_DIVIDE_BY_ZERO, "EXCEPTION_INT_DIVIDE_BY_ZERO",
		"The thread tried to divide an integer by zero." },
	{ EXCEPTION_INT_OVERFLOW, "EXCEPTION_INT_OVERFLOW",
		"An integer operation carried out of the most significant bit." },
	{ EXCEPTION_PRIV_INSTRUCTION, "EXCEPTION_PRIV_INSTRUCTION",
		"The thread tried to execute an instruction not allowed in the current machine mode." },
	{ EXCEPTION_IN_PAGE_ERROR, "EXCEPTION_IN_PAGE_ERROR",
		"A page that was not present could not be loaded, so the access failed." },
	{ EXCEPTION_ILLEGAL_INSTRUCTION, "EXCEPTION_ILLEGAL_INSTRUCTION",
		"The thread tried to execute an invalid instruction." },
	{ EXCEPTION_NONCONTINUABLE_EXCEPTION, "EXCEPTION_NONCONTINUABLE_EXCEPTION",
		"The thread tried to continue after an exception that cannot be continued from." },
	{ EXCEPTION_STACK_OVERFLOW, "EXCEPTION_STACK_OVERFLOW",
		"The thread used up its stack." },
	{ EXCEPTION_INVALID_DISPOSITION, "EXCEPTION_INVALID_DISPOSITION",
		"An exception handler returned an invalid disposition to the dispatcher." },
	{ EXCEPTION_GUARD_PAGE, "EXCEPTION_GUARD_PAGE",
		"The thread accessed memory allocated with the guard page modifier." },
	{ EXCEPTION_INVALID_HANDLE, "EXCEPTION_INVALID_HANDLE",
		"The thread used a handle that was invalid or of the wrong type." },
	{ CONTROL_C_EXIT, "CONTROL_C_EXIT",
		"The application was ended by a console control break." },
	{ MS_CPP_EXCEPTION, "EXCEPTION_CPP_UNHANDLED",
		"A C++ exception was thrown and nothing caught it." },
	{ 0xC0000409, "STATUS_STACK_BUFFER_OVERRUN",
		"A security check detected a buffer overrun or a comparable fatal condition." },
	{ 0xC0000374, "STATUS_HEAP_CORRUPTION",
		"The heap was found corrupt. The damage was usually done well before this point." },
	{ EXCEPTION_OPENTS_FATAL, "OPENTS_FATAL_ERROR",
		"The engine reported an unrecoverable error and ended the process itself." },
	{ EXCEPTION_OPENTS_TERMINATE, "OPENTS_TERMINATE",
		"The C++ runtime called terminate, usually for an uncaught exception or a failed allocation." },
	{ EXCEPTION_OPENTS_PURECALL, "OPENTS_PURE_VIRTUAL_CALL",
		"A pure virtual function was called, usually on a partly built or already destroyed object." },
	{ EXCEPTION_OPENTS_INVALID_PARAMETER, "OPENTS_INVALID_PARAMETER",
		"A C runtime function was called with an argument it rejects." }
};

static char TestMode[32];
static bool TestSectionFault = false;
static bool TestDumperFault = false;

static bool Unattended = false;

static std::atomic<bool> ResultRegistered { false };
static char ResultPath[MAX_PATH];
static char ResultTemporaryPath[MAX_PATH];
// The start of ResultBuffer, prepared before the crash. Only the path of the report folder is
// added.
static unsigned ResultPrefixLength = 0;
static unsigned ResultFolderField = 0;
static std::uint8_t ResultBuffer[RESULT_PREFIX_SIZE + 3 * MAX_PATH + 16];
static wchar_t ResultWideFolder[MAX_PATH];
static char ResultFolderText[3 * MAX_PATH];

static bool Resolve_Symbol(DWORD_PTR address, char * name, unsigned name_size, DWORD_PTR * displacement);
static bool Resolve_Line(DWORD_PTR address, char * file, unsigned file_size, unsigned * line);
static void Write_Crash_Artifacts(EXCEPTION_POINTERS * e_info, DWORD crashed_thread);
static void Show_Recursion_Notice(void);
[[noreturn]] static void Show_Exception_Dialog(void);


// Doesn't run any destructors or exit handlers.
[[noreturn]] static void Terminate_Now(void)
{
	TerminateProcess(GetCurrentProcess(), EXIT_FAILURE);
	__assume(0);
}


// Text that doesn't fit into the report is cut off.
static void Exception_Printf(_Printf_format_string_ char const * format, ...)
{
	char scratch[EXCEPTION_SCRATCH_SIZE];
	va_list args;

	va_start(args, format);
	int const written = vsnprintf(scratch, sizeof(scratch), format, args);
	va_end(args);

	if (written <= 0) {
		return;
	}

	unsigned length = (unsigned)written;
	if (length > sizeof(scratch) - 1) {
		length = sizeof(scratch) - 1;
	}
	if (ExceptionReportLength + length > sizeof(ExceptionReport) - 1) {
		length = (unsigned)(sizeof(ExceptionReport) - 1 - ExceptionReportLength);
	}
	if (length == 0) {
		return;
	}

	memcpy(ExceptionReport + ExceptionReportLength, scratch, length);
	ExceptionReportLength += length;
	ExceptionReport[ExceptionReportLength] = '\0';
}


// After a crash in Initialize_Symbols, DbgHelp can't be used.
static bool Symbols_Usable(void)
{
	return(SymbolState.load() == SymbolStateType::Ready && DbgHelpLockReady);
}


static bool Dump_Allowed(void)
{
	return(DbgHelpLockReady && SymbolState.load() != SymbolStateType::Initializing);
}


static void Capture_Module_Table(void)
{
	ModuleCount = 0;

	HANDLE const snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE, GetCurrentProcessId());
	if (snapshot == INVALID_HANDLE_VALUE) {
		return;
	}

	MODULEENTRY32 entry;
	memset(&entry, 0, sizeof(entry));
	entry.dwSize = sizeof(entry);

	if (Module32First(snapshot, &entry)) {
		do {
			ModuleEntryType & slot = ModuleTable[ModuleCount];
			slot.Base = (DWORD_PTR)entry.modBaseAddr;
			slot.End = slot.Base + entry.modBaseSize;

			strncpy(slot.Name, entry.szModule, sizeof(slot.Name) - 1);
			slot.Name[sizeof(slot.Name) - 1] = '\0';
			strncpy(slot.Path, entry.szExePath, sizeof(slot.Path) - 1);
			slot.Path[sizeof(slot.Path) - 1] = '\0';

			ModuleCount++;
		} while (ModuleCount < MAX_MODULE_COUNT && Module32Next(snapshot, &entry));
	}

	CloseHandle(snapshot);
}


static ModuleEntryType const * Module_For_Address(DWORD_PTR address)
{
	for (unsigned index = 0; index < ModuleCount; index++) {
		if (address >= ModuleTable[index].Base && address < ModuleTable[index].End) {
			return(&ModuleTable[index]);
		}
	}

	return(NULL);
}


static void Append_Address_Details(DWORD_PTR address)
{
	char symbol[256];
	char file[MAX_PATH];
	DWORD_PTR displacement = 0;
	unsigned line = 0;

	ModuleEntryType const * const module = Module_For_Address(address);
	if (module != NULL) {
		Exception_Printf("  %s+0x%IX", module->Name, address - module->Base);
	}

	if (Resolve_Symbol(address, symbol, sizeof(symbol), &displacement)) {
		Exception_Printf("  %s()+0x%IX", symbol, displacement);
	}

	if (Resolve_Line(address, file, sizeof(file), &line)) {
		Exception_Printf("  [%s:%u]", file, line);
	}
}


static void Append_Address(DWORD_PTR address, char const * prefix)
{
	Exception_Printf("%s0x" ADDRESS_FORMAT, prefix, address);
	Append_Address_Details(address);
	Exception_Printf("\r\n");
}


// DbgHelp can crash if the process is damaged. These functions then fail instead.
static BOOL Guarded_Sym_From_Addr(DWORD_PTR address, DWORD64 * displacement, SYMBOL_INFO * symbol)
{
	__try {
		return(SymFromAddr(GetCurrentProcess(), (DWORD64)address, displacement, symbol));
	} __except (EXCEPTION_EXECUTE_HANDLER) {
		return(FALSE);
	}
}


static BOOL Guarded_Sym_Get_Line(DWORD_PTR address, DWORD * displacement, IMAGEHLP_LINE64 * line)
{
	__try {
		return(SymGetLineFromAddr64(GetCurrentProcess(), (DWORD64)address, displacement, line));
	} __except (EXCEPTION_EXECUTE_HANDLER) {
		return(FALSE);
	}
}


static BOOL Guarded_Stack_Walk(STACKFRAME64 * frame, CONTEXT * context)
{
	__try {
		return(StackWalk64(MACHINE_TYPE, GetCurrentProcess(), GetCurrentThread(),
					frame, context, NULL, SymFunctionTableAccess64, SymGetModuleBase64, NULL));
	} __except (EXCEPTION_EXECUTE_HANDLER) {
		return(FALSE);
	}
}


static BOOL Guarded_Mini_Dump_Write(HANDLE file, MINIDUMP_TYPE flags, MINIDUMP_EXCEPTION_INFORMATION * info)
{
	__try {
		return(MiniDumpWriteDump(GetCurrentProcess(), GetCurrentProcessId(), file, flags, info, NULL, NULL));
	} __except (EXCEPTION_EXECUTE_HANDLER) {
		return(FALSE);
	}
}


static bool Resolve_Symbol(DWORD_PTR address, char * name, unsigned name_size, DWORD_PTR * displacement)
{
	if (!Symbols_Usable()) {
		return(false);
	}

	char storage[sizeof(SYMBOL_INFO) + 256];
	memset(storage, 0, sizeof(storage));

	SYMBOL_INFO * const symbol = (SYMBOL_INFO *)storage;
	symbol->SizeOfStruct = sizeof(SYMBOL_INFO);
	symbol->MaxNameLen = 255;

	DWORD64 offset = 0;

	EnterCriticalSection(&DbgHelpLock);
	BOOL const found = Guarded_Sym_From_Addr(address, &offset, symbol);
	LeaveCriticalSection(&DbgHelpLock);

	if (!found) {
		return(false);
	}

	strncpy(name, symbol->Name, name_size - 1);
	name[name_size - 1] = '\0';
	*displacement = (DWORD_PTR)offset;

	return(true);
}


static bool Resolve_Line(DWORD_PTR address, char * file, unsigned file_size, unsigned * line)
{
	if (!Symbols_Usable()) {
		return(false);
	}

	IMAGEHLP_LINE64 info;
	memset(&info, 0, sizeof(info));
	info.SizeOfStruct = sizeof(info);

	DWORD offset = 0;

	EnterCriticalSection(&DbgHelpLock);
	BOOL const found = Guarded_Sym_Get_Line(address, &offset, &info);
	LeaveCriticalSection(&DbgHelpLock);

	if (!found || info.FileName == NULL) {
		return(false);
	}

	strncpy(file, info.FileName, file_size - 1);
	file[file_size - 1] = '\0';
	*line = info.LineNumber;

	return(true);
}


/// <summary>
/// Returns false if there are no symbols. The buffer is then empty.
/// </summary>
/// <param name="address">For a return address, pass the address minus 1. Otherwise, you may get the
/// line after the call.</param>
bool Describe_Code_Address(void const * address, char * buffer, unsigned size)
{
	if (buffer == NULL || size == 0) {
		return(false);
	}

	buffer[0] = '\0';

	char symbol[256];
	DWORD_PTR displacement = 0;

	if (!Resolve_Symbol((DWORD_PTR)address, symbol, sizeof(symbol), &displacement)) {
		return(false);
	}

	char file[MAX_PATH];
	unsigned line = 0;

	if (Resolve_Line((DWORD_PTR)address, file, sizeof(file), &line)) {
		char const * name = file;
		for (char const * scan = file; *scan != '\0'; scan++) {
			if (*scan == '\\' || *scan == '/') {
				name = scan + 1;
			}
		}
		snprintf(buffer, size, "%s()+0x%IX [%s:%u]", symbol, displacement, name, line);
	} else {
		snprintf(buffer, size, "%s()+0x%IX", symbol, displacement);
	}

	buffer[size - 1] = '\0';

	return(true);
}


// Converts an 80-bit value.
static double Read_X87_Register(BYTE const * bytes)
{
	unsigned __int64 mantissa = 0;
	unsigned short sign_exponent = 0;

	memcpy(&mantissa, bytes, sizeof(mantissa));
	memcpy(&sign_exponent, bytes + 8, sizeof(sign_exponent));

	int const exponent = (int)(sign_exponent & 0x7FFF);
	double const sign = ((sign_exponent & 0x8000) != 0) ? -1.0 : 1.0;

	return(sign * ldexp((double)mantissa, exponent - 16383 - 63));
}


// These functions add one section to the report each. Call them through their Guarded_ version.
static void Append_Exception_Description(EXCEPTION_RECORD const * record)
{
	char const * name = "UNKNOWN_EXCEPTION";
	char const * description = "The exception code is not one this handler recognizes.";

	for (unsigned index = 0; index < sizeof(ExceptionCodes) / sizeof(ExceptionCodes[0]); index++) {
		if (ExceptionCodes[index].Code == record->ExceptionCode) {
			name = ExceptionCodes[index].Name;
			description = ExceptionCodes[index].Description;
			break;
		}
	}

	Exception_Printf("Code        : 0x%08X %s\r\n", record->ExceptionCode, name);
	Exception_Printf("Description : %s\r\n", description);

	if ((record->ExceptionCode == EXCEPTION_ACCESS_VIOLATION || record->ExceptionCode == EXCEPTION_IN_PAGE_ERROR)
				&& record->NumberParameters >= 2) {

		char const * operation = "accessed";
		switch (record->ExceptionInformation[0]) {
			case 0:
				operation = "read from";
				break;

			case 1:
				operation = "written to";
				break;

			case 8:
				operation = "executed, which data execution prevention forbids";
				break;

			default:
				break;
		}

		Exception_Printf("Access      : 0x" ADDRESS_FORMAT " was %s.\r\n", (DWORD_PTR)record->ExceptionInformation[1], operation);
	}

	if (record->NumberParameters >= 1
				&& (record->ExceptionCode == EXCEPTION_OPENTS_FATAL
					|| record->ExceptionCode == EXCEPTION_OPENTS_PURECALL
					|| record->ExceptionCode == EXCEPTION_OPENTS_INVALID_PARAMETER
					|| record->ExceptionCode == EXCEPTION_OPENTS_TERMINATE)) {

		char const * const message = (char const *)record->ExceptionInformation[0];
		if (message != NULL && !IsBadStringPtrA(message, 1024)) {
			Exception_Printf("Message     : %s\r\n", message);
		}
	}

	EXCEPTION_RECORD const * nested = record->ExceptionRecord;
	// Stop at some point, because the list can be damaged.
	for (unsigned depth = 0; depth < 4 && nested != NULL; depth++) {
		if (IsBadReadPtr(nested, sizeof(EXCEPTION_RECORD))) {
			break;
		}

		Exception_Printf("Nested      : 0x%08X at 0x" ADDRESS_FORMAT "\r\n", nested->ExceptionCode, (DWORD_PTR)nested->ExceptionAddress);
		nested = nested->ExceptionRecord;
	}
}


#if defined(_M_X64)

static void Append_Registers(CONTEXT const * context)
{
	Exception_Printf("\r\nRegisters\r\n---------\r\n");
	Exception_Printf("Rip:%016I64X  Rsp:%016I64X  Rbp:%016I64X\r\n", context->Rip, context->Rsp, context->Rbp);
	Exception_Printf("Rax:%016I64X  Rbx:%016I64X  Rcx:%016I64X\r\n", context->Rax, context->Rbx, context->Rcx);
	Exception_Printf("Rdx:%016I64X  Rsi:%016I64X  Rdi:%016I64X\r\n", context->Rdx, context->Rsi, context->Rdi);
	Exception_Printf("R8 :%016I64X  R9 :%016I64X  R10:%016I64X\r\n", context->R8, context->R9, context->R10);
	Exception_Printf("R11:%016I64X  R12:%016I64X  R13:%016I64X\r\n", context->R11, context->R12, context->R13);
	Exception_Printf("R14:%016I64X  R15:%016I64X\r\n", context->R14, context->R15);
	Exception_Printf("EFlags:%08X\r\n", context->EFlags);
	Exception_Printf("CS:%04X  SS:%04X  DS:%04X  ES:%04X  FS:%04X  GS:%04X\r\n",
				context->SegCs, context->SegSs, context->SegDs, context->SegEs, context->SegFs, context->SegGs);

	if ((context->ContextFlags & CONTEXT_DEBUG_REGISTERS) == CONTEXT_DEBUG_REGISTERS) {
		Exception_Printf("Dr0:%016I64X  Dr1:%016I64X  Dr2:%016I64X  Dr3:%016I64X\r\n",
					context->Dr0, context->Dr1, context->Dr2, context->Dr3);
		Exception_Printf("Dr6:%016I64X  Dr7:%016I64X\r\n", context->Dr6, context->Dr7);
	}
}

#elif defined(_M_IX86)

static void Append_Registers(CONTEXT const * context)
{
	Exception_Printf("\r\nRegisters\r\n---------\r\n");
	Exception_Printf("Eip:%08X  Esp:%08X  Ebp:%08X\r\n", context->Eip, context->Esp, context->Ebp);
	Exception_Printf("Eax:%08X  Ebx:%08X  Ecx:%08X\r\n", context->Eax, context->Ebx, context->Ecx);
	Exception_Printf("Edx:%08X  Esi:%08X  Edi:%08X\r\n", context->Edx, context->Esi, context->Edi);
	Exception_Printf("EFlags:%08X\r\n", context->EFlags);
	Exception_Printf("CS:%04X  SS:%04X  DS:%04X  ES:%04X  FS:%04X  GS:%04X\r\n",
				context->SegCs, context->SegSs, context->SegDs, context->SegEs, context->SegFs, context->SegGs);

	if ((context->ContextFlags & CONTEXT_DEBUG_REGISTERS) == CONTEXT_DEBUG_REGISTERS) {
		Exception_Printf("Dr0:%08X  Dr1:%08X  Dr2:%08X  Dr3:%08X\r\n",
					context->Dr0, context->Dr1, context->Dr2, context->Dr3);
		Exception_Printf("Dr6:%08X  Dr7:%08X\r\n", context->Dr6, context->Dr7);
	}
}

#endif


static void Append_X87_Register(unsigned index, BYTE const * bytes)
{
	Exception_Printf("ST%u : ", index);
	for (int position = 9; position >= 0; position--) {
		Exception_Printf("%02X", bytes[position]);
	}
	Exception_Printf("   %+.17e\r\n", Read_X87_Register(bytes));
}


static void Append_Xmm_Register(unsigned index, BYTE const * bytes)
{
	unsigned word[4];
	memcpy(word, bytes, sizeof(word));
	Exception_Printf("XMM%u: %08X %08X %08X %08X\r\n", index, word[3], word[2], word[1], word[0]);
}


#if defined(_M_X64)

static void Append_Floating_Point(CONTEXT const * context)
{
	if ((context->ContextFlags & CONTEXT_FLOATING_POINT) != CONTEXT_FLOATING_POINT) {
		return;
	}

	XMM_SAVE_AREA32 const & save = context->FltSave;

	Exception_Printf("\r\nFloating point\r\n--------------\r\n");
	Exception_Printf("Control:%04X  Status:%04X  Tag:%02X\r\n", save.ControlWord, save.StatusWord, save.TagWord);
	Exception_Printf("ErrorOffset:%08X  ErrorSelector:%04X\r\n", save.ErrorOffset, save.ErrorSelector);
	Exception_Printf("DataOffset:%08X  DataSelector:%04X\r\n", save.DataOffset, save.DataSelector);

	for (unsigned index = 0; index < 8; index++) {
		Append_X87_Register(index, (BYTE const *)&save.FloatRegisters[index]);
	}

	Exception_Printf("MXCSR:%08X\r\n", context->MxCsr);

	for (unsigned index = 0; index < 16; index++) {
		Append_Xmm_Register(index, (BYTE const *)&save.XmmRegisters[index]);
	}
}

#elif defined(_M_IX86)

static void Append_Floating_Point(CONTEXT const * context)
{
	if ((context->ContextFlags & CONTEXT_FLOATING_POINT) != CONTEXT_FLOATING_POINT) {
		return;
	}

	FLOATING_SAVE_AREA const & save = context->FloatSave;

	Exception_Printf("\r\nFloating point\r\n--------------\r\n");
	Exception_Printf("Control:%08X  Status:%08X  Tag:%08X\r\n", save.ControlWord, save.StatusWord, save.TagWord);
	Exception_Printf("ErrorOffset:%08X  ErrorSelector:%08X\r\n", save.ErrorOffset, save.ErrorSelector);
	Exception_Printf("DataOffset:%08X  DataSelector:%08X\r\n", save.DataOffset, save.DataSelector);

	for (unsigned index = 0; index < 8; index++) {
		Append_X87_Register(index, &save.RegisterArea[index * 10]);
	}

	if ((context->ContextFlags & CONTEXT_EXTENDED_REGISTERS) == CONTEXT_EXTENDED_REGISTERS) {
		// The layout of the FXSAVE instruction: MXCSR at 24, the XMM registers from 160.
		BYTE const * const fxsave = context->ExtendedRegisters;
		unsigned mxcsr = 0;
		memcpy(&mxcsr, fxsave + 24, sizeof(mxcsr));

		Exception_Printf("MXCSR:%08X\r\n", mxcsr);

		for (unsigned index = 0; index < 8; index++) {
			Append_Xmm_Register(index, fxsave + 160 + (index * 16));
		}
	}
}

#endif


static void Append_Code_Bytes(CONTEXT const * context)
{
	BYTE const * const code = (BYTE const *)Instruction_Pointer(context);

	Exception_Printf("Bytes       : ");
	for (unsigned index = 0; index < NUM_CODE_BYTES; index++) {
		if (IsBadReadPtr(code + index, 1)) {
			Exception_Printf("?? ");
		} else {
			Exception_Printf("%02X ", code[index]);
		}
	}
	Exception_Printf("\r\n");
}


#if defined(_M_X64)

static void Append_Frame_Chain(CONTEXT const * context)
{
	Exception_Printf("\r\nCall stack (unwind tables)\r\n--------------------------\r\n");

	Append_Address(Instruction_Pointer(context), "  ");

	CONTEXT working = *context;
	DWORD64 previous = 0;

	for (unsigned depth = 0; depth < MAX_FRAME_DEPTH; depth++) {
		DWORD64 image_base = 0;
		RUNTIME_FUNCTION * const entry = RtlLookupFunctionEntry(working.Rip, &image_base, NULL);

		// A function without unwind data calls no others, so the return address is on top of the
		// stack.
		if (entry == NULL) {
			if (depth != 0 || IsBadReadPtr((void const *)working.Rsp, sizeof(DWORD64))) {
				break;
			}
			working.Rip = *(DWORD64 const *)working.Rsp;
			working.Rsp += sizeof(DWORD64);
		} else {
			PVOID handler_data = NULL;
			DWORD64 establisher = 0;
			RtlVirtualUnwind(UNW_FLAG_NHANDLER, image_base, working.Rip, entry, &working,
						&handler_data, &establisher, NULL);
		}

		if (working.Rip == 0 || working.Rsp <= previous) {
			break;
		}

		Append_Address((DWORD_PTR)working.Rip, "  ");
		previous = working.Rsp;
	}
}

#elif defined(_M_IX86)

static void Append_Frame_Chain(CONTEXT const * context)
{
	Exception_Printf("\r\nCall stack (frame chain)\r\n------------------------\r\n");

	Append_Address((DWORD_PTR)context->Eip, "  ");

	DWORD_PTR const * frame = (DWORD_PTR const *)context->Ebp;
	DWORD_PTR previous = 0;

	for (unsigned depth = 0; depth < MAX_FRAME_DEPTH; depth++) {
		if (frame == NULL || (DWORD_PTR)frame <= previous || IsBadReadPtr(frame, 2 * sizeof(DWORD_PTR))) {
			break;
		}

		if (frame[1] == 0) {
			break;
		}

		Append_Address(frame[1], "  ");

		previous = (DWORD_PTR)frame;
		frame = (DWORD_PTR const *)frame[0];
	}
}

#endif


static void Append_Call_Stack(CONTEXT const * context)
{
	Exception_Printf("\r\nCall stack (symbol handler)\r\n---------------------------\r\n");

	if (!Symbols_Usable()) {
		Exception_Printf("  <no symbol handler; skipped>\r\n");
		return;
	}

	// StackWalk64 changes the context.
	CONTEXT working = *context;

	STACKFRAME64 frame;
	memset(&frame, 0, sizeof(frame));
	frame.AddrPC.Offset = Instruction_Pointer(&working);
	frame.AddrPC.Mode = AddrModeFlat;
	frame.AddrFrame.Offset = Frame_Pointer(&working);
	frame.AddrFrame.Mode = AddrModeFlat;
	frame.AddrStack.Offset = Stack_Pointer(&working);
	frame.AddrStack.Mode = AddrModeFlat;

	for (unsigned depth = 0; depth < MAX_FRAME_DEPTH; depth++) {
		EnterCriticalSection(&DbgHelpLock);
		BOOL const walked = Guarded_Stack_Walk(&frame, &working);
		LeaveCriticalSection(&DbgHelpLock);

		if (!walked || frame.AddrPC.Offset == 0) {
			break;
		}

		Append_Address((DWORD_PTR)frame.AddrPC.Offset, "  ");
	}
}


static void Append_Module_List(void)
{
	Exception_Printf("\r\nLoaded modules\r\n--------------\r\n");

	for (unsigned index = 0; index < ModuleCount; index++) {
		ModuleEntryType const & module = ModuleTable[index];
		Exception_Printf("0x" ADDRESS_FORMAT " - 0x" ADDRESS_FORMAT "  %s\r\n", module.Base, module.End, module.Path);
	}
}


static void Append_Memory_Status(void)
{
	MEMORYSTATUSEX status;
	memset(&status, 0, sizeof(status));
	status.dwLength = sizeof(status);

	if (!GlobalMemoryStatusEx(&status)) {
		return;
	}

	Exception_Printf("\r\nMemory\r\n------\r\n");
	Exception_Printf("Load          : %u%%\r\n", status.dwMemoryLoad);
	Exception_Printf("Physical      : %I64u MB free of %I64u MB\r\n",
				status.ullAvailPhys / (1024 * 1024), status.ullTotalPhys / (1024 * 1024));
	Exception_Printf("Page file     : %I64u MB free of %I64u MB\r\n",
				status.ullAvailPageFile / (1024 * 1024), status.ullTotalPageFile / (1024 * 1024));
	Exception_Printf("Address space : %I64u MB free of %I64u MB\r\n",
				status.ullAvailVirtual / (1024 * 1024), status.ullTotalVirtual / (1024 * 1024));
}


static void Append_Stack_Dump(CONTEXT const * context)
{
	Exception_Printf("\r\nStack dump (* marks a possible code address)\r\n");
	Exception_Printf("-------------------------------------------\r\n");

	DWORD_PTR const * const stack = (DWORD_PTR const *)Stack_Pointer(context);

	for (unsigned index = 0; index < MAX_STACK_DUMP; index++) {
		DWORD_PTR const * const slot = stack + index;

		if (IsBadReadPtr(slot, sizeof(DWORD_PTR))) {
			Exception_Printf("0x" ADDRESS_FORMAT ": " ADDRESS_UNREADABLE "\r\n", (DWORD_PTR)slot);
			continue;
		}

		DWORD_PTR const value = *slot;
		Exception_Printf("0x" ADDRESS_FORMAT ": 0x" ADDRESS_FORMAT, (DWORD_PTR)slot, value);

		if (Module_For_Address(value) != NULL) {
			Exception_Printf(" *");
			Append_Address_Details(value);
		}

		Exception_Printf("\r\n");
	}
}


static void Guarded_Exception_Description(EXCEPTION_RECORD const * record)
{
	__try {
		Append_Exception_Description(record);
	} __except (EXCEPTION_EXECUTE_HANDLER) {
		Exception_Printf("  <exception description faulted>\r\n");
	}
}


static void Guarded_Crash_Site(CONTEXT const * context)
{
	__try {
		Exception_Printf("\r\nCrash site\r\n----------\r\n");
		Append_Address(Instruction_Pointer(context), "Address     : ");
		Append_Code_Bytes(context);
	} __except (EXCEPTION_EXECUTE_HANDLER) {
		Exception_Printf("  <crash site faulted>\r\n");
	}
}


static void Guarded_Registers(CONTEXT const * context)
{
	__try {
		Append_Registers(context);
		Append_Floating_Point(context);
	} __except (EXCEPTION_EXECUTE_HANDLER) {
		Exception_Printf("  <register dump faulted>\r\n");
	}
}


static void Guarded_Frame_Chain(CONTEXT const * context)
{
	__try {
		if (TestSectionFault) {
			*(volatile int *)16 = 1;
		}
		Append_Frame_Chain(context);
	} __except (EXCEPTION_EXECUTE_HANDLER) {
		Exception_Printf("  <frame chain walk faulted>\r\n");
	}
}


static void Guarded_Call_Stack(CONTEXT const * context)
{
	__try {
		Append_Call_Stack(context);
	} __except (EXCEPTION_EXECUTE_HANDLER) {
		Exception_Printf("  <call stack walk faulted (corrupt stack or symbols); skipped>\r\n");
	}
}


static void Guarded_Module_List(void)
{
	__try {
		Append_Module_List();
	} __except (EXCEPTION_EXECUTE_HANDLER) {
		Exception_Printf("  <module list faulted>\r\n");
	}
}


static void Guarded_Memory_Status(void)
{
	__try {
		Append_Memory_Status();
	} __except (EXCEPTION_EXECUTE_HANDLER) {
		Exception_Printf("  <memory status faulted>\r\n");
	}
}


static void Guarded_Stack_Dump(CONTEXT const * context)
{
	__try {
		Append_Stack_Dump(context);
	} __except (EXCEPTION_EXECUTE_HANDLER) {
		Exception_Printf("  <stack dump faulted; truncated>\r\n");
	}
}


static void Guarded_Capture_Module_Table(void)
{
	__try {
		Capture_Module_Table();
	} __except (EXCEPTION_EXECUTE_HANDLER) {
		ModuleCount = 0;
	}
}


// Reads the time from the header of the EXE file.
static bool Get_Link_Time(SYSTEMTIME * when)
{
	BYTE const * const base = (BYTE const *)GetModuleHandle(NULL);
	if (base == NULL || IsBadReadPtr(base, sizeof(IMAGE_DOS_HEADER))) {
		return(false);
	}

	IMAGE_DOS_HEADER const * const dos = (IMAGE_DOS_HEADER const *)base;
	if (dos->e_magic != IMAGE_DOS_SIGNATURE) {
		return(false);
	}

	IMAGE_NT_HEADERS const * const headers = (IMAGE_NT_HEADERS const *)(base + dos->e_lfanew);
	if (IsBadReadPtr(headers, sizeof(IMAGE_NT_HEADERS)) || headers->Signature != IMAGE_NT_SIGNATURE) {
		return(false);
	}

	// Convert seconds since 1970 to units of 100 nanoseconds since 1601.
	unsigned __int64 const stamp = (11644473600ULL + headers->FileHeader.TimeDateStamp) * 10000000ULL;

	FILETIME file_time;
	file_time.dwLowDateTime = (DWORD)(stamp & 0xFFFFFFFF);
	file_time.dwHighDateTime = (DWORD)(stamp >> 32);

	return(FileTimeToSystemTime(&file_time, when) != FALSE);
}


static void Build_Exception_Report(EXCEPTION_POINTERS * e_info, DWORD crashed_thread)
{
	ExceptionReportLength = 0;
	ExceptionReport[0] = '\0';

	Exception_Printf("OpenTS exception report\r\n");
	Exception_Printf("=======================\r\n\r\n");

	Exception_Printf("Time        : %04u-%02u-%02u %02u:%02u:%02u\r\n",
				CrashTime.wYear, CrashTime.wMonth, CrashTime.wDay,
				CrashTime.wHour, CrashTime.wMinute, CrashTime.wSecond);
	Exception_Printf("Version     : %s\r\n", Version_Name());

	SYSTEMTIME link_time;
	if (Get_Link_Time(&link_time)) {
		Exception_Printf("Linked      : %04u-%02u-%02u %02u:%02u:%02u UTC\r\n",
					link_time.wYear, link_time.wMonth, link_time.wDay,
					link_time.wHour, link_time.wMinute, link_time.wSecond);
	}

#ifdef _DEBUG
	Exception_Printf("Build       : Debug\r\n");
#else
	Exception_Printf("Build       : Release\r\n");
#endif

	Exception_Printf("Executable  : %s\r\n", ExecutablePath);
	Exception_Printf("Command line: %s\r\n", GetCommandLineA());
	Exception_Printf("Thread      : 0x%04X%s\r\n", crashed_thread,
				(crashed_thread == MainThreadId) ? " (main thread)" : "");

	if (!Symbols_Usable()) {
		Exception_Printf("Symbols     : unavailable, so addresses are reported without names\r\n");
	} else if (!SymbolsVerified) {
		Exception_Printf("Symbols     : no matching symbol file was found for the executable\r\n");
	}

	Exception_Printf("\r\nException\r\n---------\r\n");

	if (e_info == NULL || e_info->ExceptionRecord == NULL || e_info->ContextRecord == NULL) {
		Exception_Printf("No machine context was available, so the report ends here.\r\n");
		ExceptionReportFinished = true;
		return;
	}

	Guarded_Exception_Description(e_info->ExceptionRecord);
	Guarded_Crash_Site(e_info->ContextRecord);
	Guarded_Registers(e_info->ContextRecord);
	Guarded_Frame_Chain(e_info->ContextRecord);
	Guarded_Call_Stack(e_info->ContextRecord);
	Guarded_Module_List();
	Guarded_Memory_Status();
	Guarded_Stack_Dump(e_info->ContextRecord);

	ExceptionReportFinished = true;
}


static bool Write_Whole_File(char const * path, void const * data, DWORD length, DWORD flags)
{
	HANDLE const file = CreateFileA(path, GENERIC_WRITE, FILE_SHARE_READ, NULL, CREATE_ALWAYS, flags, NULL);
	if (file == INVALID_HANDLE_VALUE) {
		return(false);
	}

	DWORD written = 0;
	BOOL const ok = WriteFile(file, data, length, &written, NULL);
	CloseHandle(file);

	return(ok != FALSE && written == length);
}


/// <summary>
/// Writes the temporary file first and then renames it. If this fails, the old file doesn't change.
/// </summary>
bool Replace_File(char const * path, char const * temporary, void const * data, unsigned length)
{
	if (Write_Whole_File(temporary, data, DWORD(length), FILE_ATTRIBUTE_NORMAL | FILE_FLAG_WRITE_THROUGH)
				&& MoveFileExA(temporary, path, MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) {
		return(true);
	}

	DeleteFileA(temporary);
	return(false);
}


static bool Write_Mini_Dump(char const * path, bool full_memory)
{
	if (!Dump_Allowed()) {
		return(false);
	}

	// Don't use FILE_FLAG_WRITE_THROUGH here. A full dump would then take minutes.
	HANDLE const file = CreateFileA(path, GENERIC_WRITE, FILE_SHARE_READ, NULL, CREATE_ALWAYS,
				FILE_ATTRIBUTE_NORMAL | FILE_FLAG_RANDOM_ACCESS, NULL);
	if (file == INVALID_HANDLE_VALUE) {
		return(false);
	}

	MINIDUMP_EXCEPTION_INFORMATION info;
	memset(&info, 0, sizeof(info));

	// Without this, the dump would show the thread that writes it.
	info.ThreadId = CrashedThreadId;
	info.ExceptionPointers = &SavedPointers;
	info.ClientPointers = FALSE;

	MINIDUMP_TYPE flags = (MINIDUMP_TYPE)(MiniDumpNormal | MiniDumpWithDataSegs
				| MiniDumpWithIndirectlyReferencedMemory);
	if (full_memory) {
		flags = (MINIDUMP_TYPE)(MiniDumpNormal | MiniDumpWithDataSegs | MiniDumpWithFullMemory);
	}

	EnterCriticalSection(&DbgHelpLock);
	BOOL const written = Guarded_Mini_Dump_Write(file, flags, &info);
	LeaveCriticalSection(&DbgHelpLock);

	CloseHandle(file);

	return(written != FALSE);
}


// Copies the end of the debug log.
static bool Copy_Log_Tail(void)
{
	if (RegisteredLogFile[0] == '\0') {
		return(false);
	}

	HANDLE const source = CreateFileA(RegisteredLogFile, GENERIC_READ,
				FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, NULL, OPEN_EXISTING, 0, NULL);
	if (source == INVALID_HANDLE_VALUE) {
		return(false);
	}

	LARGE_INTEGER size;
	if (!GetFileSizeEx(source, &size)) {
		CloseHandle(source);
		return(false);
	}

	LARGE_INTEGER position;
	position.QuadPart = (size.QuadPart > LOG_TAIL_BYTES) ? (size.QuadPart - LOG_TAIL_BYTES) : 0;

	if (!SetFilePointerEx(source, position, NULL, FILE_BEGIN)) {
		CloseHandle(source);
		return(false);
	}

	char path[MAX_PATH];
	snprintf(path, sizeof(path), "%s\\debug-tail.log", ArtifactFolder);

	HANDLE const target = CreateFileA(path, GENERIC_WRITE, FILE_SHARE_READ, NULL, CREATE_ALWAYS,
				FILE_ATTRIBUTE_NORMAL, NULL);
	if (target == INVALID_HANDLE_VALUE) {
		CloseHandle(source);
		return(false);
	}

	static char transfer[32768];
	bool ok = true;

	for (;;) {
		DWORD read = 0;
		if (!ReadFile(source, transfer, sizeof(transfer), &read, NULL)) {
			ok = false;
			break;
		}
		if (read == 0) {
			break;
		}

		DWORD written = 0;
		if (!WriteFile(target, transfer, read, &written, NULL) || written != read) {
			ok = false;
			break;
		}
	}

	CloseHandle(target);
	CloseHandle(source);

	return(ok);
}


static bool Create_Artifact_Folder(void)
{
	char root[MAX_PATH];
	snprintf(root, sizeof(root), "%s\\Exceptions", ExecutableDirectory);
	CreateDirectoryA(root, NULL);

	snprintf(ArtifactFolder, sizeof(ArtifactFolder), "%s\\exception-%04u%02u%02u-%02u%02u%02u-%u",
				root, CrashTime.wYear, CrashTime.wMonth, CrashTime.wDay,
				CrashTime.wHour, CrashTime.wMinute, CrashTime.wSecond, GetCurrentProcessId());

	if (!CreateDirectoryA(ArtifactFolder, NULL) && GetLastError() != ERROR_ALREADY_EXISTS) {
		// Write the files next to the EXE instead.
		strncpy(ArtifactFolder, ExecutableDirectory, sizeof(ArtifactFolder) - 1);
		ArtifactFolder[sizeof(ArtifactFolder) - 1] = '\0';
		return(false);
	}

	return(true);
}


static void Write_Launch_Result(void)
{
	if (!ResultRegistered.load()) {
		return;
	}

	ResultFolderText[0] = '\0';
	// The result file uses UTF-8.
	if (MultiByteToWideChar(CP_ACP, 0, ArtifactFolder, -1, ResultWideFolder, MAX_PATH) == 0
				|| WideCharToMultiByte(CP_UTF8, 0, ResultWideFolder, -1, ResultFolderText, sizeof(ResultFolderText), NULL, NULL) == 0) {
		ResultFolderText[0] = '\0';
	}

	std::size_t length = ResultPrefixLength;
	if (ResultFolderText[0] != '\0') {
		ProtoWire::Put_Text_Field(ResultBuffer, length, ResultFolderField, ResultFolderText);
	}

	Replace_File(ResultPath, ResultTemporaryPath, ResultBuffer, unsigned(length));
}


static void Write_Crash_Artifacts(EXCEPTION_POINTERS * e_info, DWORD crashed_thread)
{
	Create_Artifact_Folder();
	// The report needs this table for all addresses.
	Guarded_Capture_Module_Table();

	char dump_path[MAX_PATH];
	snprintf(dump_path, sizeof(dump_path), "%s\\minidump.dmp", ArtifactFolder);
	// The most useful file first, in case something else fails.
	bool const dumped = Write_Mini_Dump(dump_path, false);

	Build_Exception_Report(e_info, crashed_thread);

	bool const copied = Copy_Log_Tail();

	Exception_Printf("\r\nArtifacts\r\n---------\r\n");
	Exception_Printf("Folder        : %s\r\n", ArtifactFolder);
	Exception_Printf("minidump.dmp  : %s\r\n", dumped ? "written" : "not written");
	Exception_Printf("debug-tail.log: %s\r\n", copied ? "written" : "not written, no debug log was available");
	Exception_Printf("\r\nPlease include this whole folder when reporting the crash.\r\n");

	char report_path[MAX_PATH];
	snprintf(report_path, sizeof(report_path), "%s\\except.txt", ArtifactFolder);

	Write_Whole_File(report_path, ExceptionReport, ExceptionReportLength,
				FILE_ATTRIBUTE_NORMAL | FILE_FLAG_WRITE_THROUGH);

	Write_Launch_Result();
}


static INT_PTR CALLBACK Exception_Dialog_Proc(HWND window, UINT message, WPARAM wparam, LPARAM)
{
	switch (message) {
		case WM_INITDIALOG:
		{
			HDC const dc = GetDC(window);
			// 9 points. Use a fixed-width font, so that the columns of the report line up.
			int const height = -MulDiv(9, GetDeviceCaps(dc, LOGPIXELSY), 72);
			ReleaseDC(window, dc);

			HFONT const font = CreateFont(height, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
						DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
						FIXED_PITCH | FF_MODERN, "Consolas");
			if (font != NULL) {
				SendDlgItemMessage(window, IDC_EXCEPTION_DETAILS, WM_SETFONT, (WPARAM)font, TRUE);
			}

			SetDlgItemText(window, IDC_EXCEPTION_FOLDER, ArtifactFolder);
			SetDlgItemText(window, IDC_EXCEPTION_DETAILS,
						ExceptionReportFinished ? ExceptionReport : "The report could not be generated.");

			RECT work;
			RECT self;
			if (SystemParametersInfo(SPI_GETWORKAREA, 0, &work, 0) && GetWindowRect(window, &self)) {
				SetWindowPos(window, HWND_TOP,
							work.left + ((work.right - work.left) - (self.right - self.left)) / 2,
							work.top + ((work.bottom - work.top) - (self.bottom - self.top)) / 2,
							0, 0, SWP_NOSIZE | SWP_NOZORDER);
			}

			SetForegroundWindow(window);
			SetFocus(GetDlgItem(window, IDC_EXCEPTION_QUIT));

			// We have set the focus already.
			return(FALSE);
		}

		case WM_COMMAND:
			switch (LOWORD(wparam)) {
				case IDC_EXCEPTION_FULLDUMP:
				{
					EnableWindow(GetDlgItem(window, IDC_EXCEPTION_FULLDUMP), FALSE);
					HCURSOR const previous = SetCursor(LoadCursor(NULL, IDC_WAIT));

					snprintf(FullDumpPath, sizeof(FullDumpPath), "%s\\fulldump.dmp", ArtifactFolder);
					bool const written = Write_Mini_Dump(FullDumpPath, true);

					SetCursor(previous);
					SetDlgItemText(window, IDC_EXCEPTION_FULLDUMP, written ? "Dump saved" : "Dump failed");
					return(TRUE);
				}

				case IDC_EXCEPTION_DEBUG:
					EndDialog(window, IDC_EXCEPTION_DEBUG);
					return(TRUE);

				case IDC_EXCEPTION_QUIT:
				case IDOK:
				case IDCANCEL:
					EndDialog(window, IDC_EXCEPTION_QUIT);
					return(TRUE);

				default:
					break;
			}
			break;

		default:
			break;
	}

	return(FALSE);
}


static void Guarded_Debug_Break(void)
{
	__try {
		__debugbreak();
	} __except (EXCEPTION_EXECUTE_HANDLER) {
	}
}


// Otherwise, the fullscreen window could be in front of the message.
static void Release_Display(void)
{
	ClipCursor(NULL);

	if (!WindowedMode && MainWindow != NULL) {
		ShowWindowAsync(MainWindow, SW_MINIMIZE);
	}
}


static void Show_Recursion_Notice(void)
{
	if (Unattended) {
		return;
	}

	char message[MAX_PATH + 256];

	if (ArtifactFolder[0] != '\0') {
		snprintf(message, sizeof(message),
					"The game crashed again while reporting a crash.\n\nWhatever was saved is in:\n%s",
					ArtifactFolder);
	} else {
		snprintf(message, sizeof(message),
					"The game crashed again while reporting a crash, before anything could be saved.");
	}

	MessageBoxA(NULL, message, "OpenTS", MB_OK | MB_ICONSTOP | MB_SYSTEMMODAL | MB_SETFOREGROUND);
}


[[noreturn]] static void Show_Exception_Dialog(void)
{
	if (Unattended) {
		char message[MAX_PATH + 64];
		snprintf(message, sizeof(message), "The game crashed. A report was saved to %s\r\n", ArtifactFolder);

		DWORD written = 0;
		HANDLE const error = GetStdHandle(STD_ERROR_HANDLE);
		if (error != NULL && error != INVALID_HANDLE_VALUE) {
			WriteFile(error, message, (DWORD)strlen(message), &written, NULL);
		}

		Terminate_Now();
	}

	Release_Display();

	INT_PTR const result = DialogBoxParam(ProgramInstance, MAKEINTRESOURCE(IDD_EXCEPTION), NULL,
				Exception_Dialog_Proc, 0);

	if (result == -1) {
		char message[MAX_PATH + 256];
		snprintf(message, sizeof(message),
					"The game has crashed.\n\nA report was saved to:\n%s\n\n"
					"Please include that whole folder when reporting the crash.", ArtifactFolder);
		MessageBoxA(NULL, message, "OpenTS", MB_OK | MB_ICONSTOP | MB_SYSTEMMODAL | MB_SETFOREGROUND);
	} else if (result == IDC_EXCEPTION_DEBUG) {
		Guarded_Debug_Break();
	}

	Terminate_Now();
}


static void Save_Machine_State(EXCEPTION_POINTERS * e_info, DWORD self)
{
	CrashedThreadId = self;

	SavedRecord = *e_info->ExceptionRecord;
	SavedContext = *e_info->ContextRecord;
	SavedPointers.ExceptionRecord = &SavedRecord;
	SavedPointers.ContextRecord = &SavedContext;
}


// For a crash of the dumper thread itself, or if it doesn't exist.
[[noreturn]] static void Handle_Crash_Inline(EXCEPTION_POINTERS * e_info, DWORD self)
{
	DumpingThreadId.store(self);
	Save_Machine_State(e_info, self);

	Write_Crash_Artifacts(&SavedPointers, self);

	DumpingThreadId.store(0);

	Show_Exception_Dialog();
}


// The dumper thread writes the report and closes the game.
[[noreturn]] static void Handle_Crash_Handoff(EXCEPTION_POINTERS * e_info, DWORD self)
{
	Save_Machine_State(e_info, self);

	SetEvent(DumperWakeEvent);

	// Close the game if the report hangs.
	if (WaitForSingleObject(ArtifactsWrittenEvent, DUMPER_TIMEOUT_MS) != WAIT_OBJECT_0) {
		Terminate_Now();
	}

	// The dumper thread now shows the message.
	for (;;) {
		SuspendThread(GetCurrentThread());
		std::this_thread::sleep_for(std::chrono::milliseconds(1000));
	}
}


static LONG CALLBACK Exception_Filter(EXCEPTION_POINTERS * e_info)
{
	DWORD const code = e_info->ExceptionRecord->ExceptionCode;
	DWORD const self = GetCurrentThreadId();

	// These are for debuggers.
	if (code == EXCEPTION_BREAKPOINT || code == EXCEPTION_SINGLE_STEP || code == MS_VC_THREAD_NAME_EXCEPTION) {
		return(EXCEPTION_CONTINUE_SEARCH);
	}

	// The report itself has crashed.
	if (DumpingThreadId.load() == self) {
		Terminate_Now();
	}

	DWORD expected = 0;
	if (FirstCrashThreadId.compare_exchange_strong(expected, self)) {
		GetLocalTime(&CrashTime);

		if (self == DumperThreadId.load() || DumperThread == NULL
					|| WaitForSingleObject(DumperThread, 0) == WAIT_OBJECT_0) {
			Handle_Crash_Inline(e_info, self);
		}

		Handle_Crash_Handoff(e_info, self);
	}

	// compare_exchange_strong has set expected to the thread that crashed first.
	if (expected == self || self == DumperThreadId.load()) {
		if (RecursionCount.fetch_add(1) == 0) {
			Show_Recursion_Notice();
		}
		Terminate_Now();
	}

	// Another thread has crashed first. Wait until the game closes.
	SuspendThread(GetCurrentThread());
	ExitProcess(EXIT_FAILURE);

	return(EXCEPTION_CONTINUE_SEARCH);
}


// Leads to Exception_Filter like any other crash. The message has to be in memory that stays valid.
[[noreturn]] static void Raise_Engine_Exception(DWORD code, char const * message)
{
	if (message != NULL) {
		strncpy(PendingMessage, message, sizeof(PendingMessage) - 1);
		PendingMessage[sizeof(PendingMessage) - 1] = '\0';
	} else {
		PendingMessage[0] = '\0';
	}

	ULONG_PTR const argument = (ULONG_PTR)PendingMessage;
	RaiseException(code, EXCEPTION_NONCONTINUABLE, 1, &argument);

	Terminate_Now();
}


static void __cdecl Purecall_Handler(void)
{
	Raise_Engine_Exception(EXCEPTION_OPENTS_PURECALL, "A pure virtual function was called.");
}


static void Terminate_Handler(void)
{
	Raise_Engine_Exception(EXCEPTION_OPENTS_TERMINATE, "The C++ runtime called terminate.");
}


static void __cdecl Abort_Handler(int)
{
	Raise_Engine_Exception(EXCEPTION_OPENTS_TERMINATE, "The C runtime aborted the process.");
}


static void __cdecl Invalid_Parameter_Handler(wchar_t const * expression, wchar_t const * function,
			wchar_t const * file, unsigned int line, uintptr_t)
{
	char message[512];

	snprintf(message, sizeof(message), "Invalid argument to %ls at %ls:%u (%ls)",
				(function != NULL) ? function : L"a C runtime function",
				(file != NULL) ? file : L"unknown",
				line,
				(expression != NULL) ? expression : L"no expression");

	Raise_Engine_Exception(EXCEPTION_OPENTS_INVALID_PARAMETER, message);
}


// depth is the maximum number of nested folders.
static void Remove_Directory_Tree(char const * path, unsigned depth)
{
	if (depth == 0) {
		return;
	}

	char pattern[MAX_PATH];
	snprintf(pattern, sizeof(pattern), "%s\\*", path);

	WIN32_FIND_DATAA found;
	HANDLE const search = FindFirstFileA(pattern, &found);

	if (search != INVALID_HANDLE_VALUE) {
		do {
			if (strcmp(found.cFileName, ".") == 0 || strcmp(found.cFileName, "..") == 0) {
				continue;
			}

			char child[MAX_PATH];
			snprintf(child, sizeof(child), "%s\\%s", path, found.cFileName);

			if ((found.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0) {
				Remove_Directory_Tree(child, depth - 1);
			} else {
				SetFileAttributesA(child, FILE_ATTRIBUTE_NORMAL);
				DeleteFileA(child);
			}
		} while (FindNextFileA(search, &found));

		FindClose(search);
	}

	RemoveDirectoryA(path);
}


static void Prune_Old_Artifact_Folders(void)
{
	SYSTEMTIME now;
	FILETIME now_stamp;

	GetSystemTime(&now);
	if (!SystemTimeToFileTime(&now, &now_stamp)) {
		return;
	}

	// In units of 100 nanoseconds.
	unsigned __int64 const stamp = ((unsigned __int64)now_stamp.dwHighDateTime << 32) | now_stamp.dwLowDateTime;
	unsigned __int64 const span = 10000000ULL * 60 * 60 * 24 * EXCEPTION_FOLDER_DAYS;
	if (stamp <= span) {
		return;
	}

	unsigned __int64 const cutoff = stamp - span;

	char root[MAX_PATH];
	snprintf(root, sizeof(root), "%s\\Exceptions", ExecutableDirectory);

	char pattern[MAX_PATH];
	snprintf(pattern, sizeof(pattern), "%s\\exception-*", root);

	WIN32_FIND_DATAA found;
	HANDLE const search = FindFirstFileA(pattern, &found);
	if (search == INVALID_HANDLE_VALUE) {
		return;
	}

	do {
		if ((found.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) == 0) {
			continue;
		}
		if (strcmp(found.cFileName, ".") == 0 || strcmp(found.cFileName, "..") == 0) {
			continue;
		}

		unsigned __int64 const written = ((unsigned __int64)found.ftLastWriteTime.dwHighDateTime << 32)
					| found.ftLastWriteTime.dwLowDateTime;
		if (written >= cutoff) {
			continue;
		}

		char folder[MAX_PATH];
		snprintf(folder, sizeof(folder), "%s\\%s", root, found.cFileName);
		Remove_Directory_Tree(folder, 8);
	} while (FindNextFileA(search, &found));

	FindClose(search);
}


static DWORD WINAPI Dumper_Thread_Proc(LPVOID)
{
	DumperThreadId.store(GetCurrentThreadId());

	ULONG guarantee = EXCEPTION_STACK_GUARANTEE;
	SetThreadStackGuarantee(&guarantee);

	if (TestDumperFault) {
		*(volatile int *)16 = 1;
	}

	Prune_Old_Artifact_Folders();

	for (;;) {
		if (WaitForSingleObject(DumperWakeEvent, INFINITE) != WAIT_OBJECT_0) {
			continue;
		}

		// Show the message even if the report couldn't be written.
		__try {
			Write_Crash_Artifacts(&SavedPointers, CrashedThreadId);
		} __except (EXCEPTION_EXECUTE_HANDLER) {
		}

		SetEvent(ArtifactsWrittenEvent);
		Show_Exception_Dialog();
	}
}


// Loading the symbols during a crash could hang, so do it at the start.
static void Initialize_Symbols(void)
{
	SymbolState.store(SymbolStateType::Initializing);

	SymSetOptions(SYMOPT_DEFERRED_LOADS | SYMOPT_LOAD_LINES | SYMOPT_UNDNAME
				| SYMOPT_OMAP_FIND_NEAREST | SYMOPT_FAIL_CRITICAL_ERRORS | SYMOPT_NO_PROMPTS);

	if (!SymInitialize(GetCurrentProcess(), ExecutableDirectory, TRUE)) {
		SymbolState.store(SymbolStateType::Uninitialized);
		return;
	}

	// Check if the symbols of the game can be loaded. Any address in the game will do.
	DWORD_PTR const probe = (DWORD_PTR)&Initialize_Symbols;

	char storage[sizeof(SYMBOL_INFO) + 256];
	memset(storage, 0, sizeof(storage));

	SYMBOL_INFO * const symbol = (SYMBOL_INFO *)storage;
	symbol->SizeOfStruct = sizeof(SYMBOL_INFO);
	symbol->MaxNameLen = 255;

	DWORD64 offset = 0;
	SymFromAddr(GetCurrentProcess(), (DWORD64)probe, &offset, symbol);

	IMAGEHLP_MODULE64 module;
	memset(&module, 0, sizeof(module));
	module.SizeOfStruct = sizeof(module);

	if (SymGetModuleInfo64(GetCurrentProcess(), (DWORD64)probe, &module)) {
		SymbolsVerified = (module.SymType == SymPdb);
	}

	SymbolState.store(SymbolStateType::Ready);
}


static void Cache_Executable_Paths(void)
{
	if (GetModuleFileNameA(NULL, ExecutablePath, sizeof(ExecutablePath)) == 0) {
		ExecutablePath[0] = '\0';
	}

	strncpy(ExecutableDirectory, ExecutablePath, sizeof(ExecutableDirectory) - 1);
	ExecutableDirectory[sizeof(ExecutableDirectory) - 1] = '\0';

	char * const separator = strrchr(ExecutableDirectory, '\\');
	if (separator != NULL) {
		*separator = '\0';
	} else {
		strcpy(ExecutableDirectory, ".");
	}
}


/// <summary>
/// Call this first at the start of the game.
/// </summary>
void Install_Exception_Handler(void)
{
	SetUnhandledExceptionFilter(Exception_Filter);
	_set_purecall_handler(Purecall_Handler);
	_set_invalid_parameter_handler(Invalid_Parameter_Handler);
	std::set_terminate(Terminate_Handler);

	_set_abort_behavior(0, _WRITE_ABORT_MSG | _CALL_REPORTFAULT);
	signal(SIGABRT, Abort_Handler);

	MainThreadId = GetCurrentThreadId();

	InitializeCriticalSection(&DbgHelpLock);
	DbgHelpLockReady = true;

	Cache_Executable_Paths();

	// This is only for the main thread. A stack overflow in another thread may not get a full
	// report.
	ULONG guarantee = EXCEPTION_STACK_GUARANTEE;
	SetThreadStackGuarantee(&guarantee);

	// For crashes that happen before the command line is read.
	char test[32];
	if (GetEnvironmentVariableA("OPENTS_EXCEPTION_TEST", test, sizeof(test)) != 0) {
		TestDumperFault = (strcmp(test, "dumperinit") == 0);

		if (strcmp(test, "syminit") == 0) {
			SymbolState.store(SymbolStateType::Initializing);
			*(volatile int *)16 = 1;
		}
	}

	Initialize_Symbols();

	Version_Name();

	DumperWakeEvent = CreateEvent(NULL, FALSE, FALSE, NULL);
	ArtifactsWrittenEvent = CreateEvent(NULL, TRUE, FALSE, NULL);

	if (DumperWakeEvent != NULL && ArtifactsWrittenEvent != NULL) {
		DumperThread = CreateThread(NULL, 256 * 1024, Dumper_Thread_Proc, NULL, 0, NULL);
	}
}


/// <summary>
/// The end of this file is added to the report after a crash.
/// </summary>
void Exception_Register_Log_File(char const * path)
{
	if (path == NULL) {
		RegisteredLogFile[0] = '\0';
		return;
	}

	strncpy(RegisteredLogFile, path, sizeof(RegisteredLogFile) - 1);
	RegisteredLogFile[sizeof(RegisteredLogFile) - 1] = '\0';
}


/// <summary>
/// Sets the launch result that is written after a crash. Pass NULL as the path if there is none.
/// Returns false if it is too large.
/// </summary>
/// <param name="prefix">The complete result except for the path of the report folder. It is
/// copied.</param>
/// <param name="folder_field">The protobuf field number of that path.</param>
bool Exception_Register_Result(char const * path, void const * prefix, unsigned length, unsigned folder_field)
{
	ResultRegistered.store(false);

	if (path == NULL) {
		return(true);
	}
	if (length > RESULT_PREFIX_SIZE || strlen(path) + sizeof(".tmp") > MAX_PATH) {
		return(false);
	}

	snprintf(ResultPath, sizeof(ResultPath), "%s", path);
	snprintf(ResultTemporaryPath, sizeof(ResultTemporaryPath), "%s.tmp", path);
	if (length != 0) {
		memcpy(ResultBuffer, prefix, length);
	}
	ResultPrefixLength = length;
	ResultFolderField = folder_field;

	ResultRegistered.store(true);
	return(true);
}


/// <summary>
/// With true, a crash writes its message to stderr instead of showing it.
/// </summary>
void Exception_Set_Unattended(bool unattended)
{
	Unattended = unattended;

	if (unattended) {
		_set_error_mode(_OUT_TO_STDERR);
		_CrtSetReportMode(_CRT_ASSERT, _CRTDBG_MODE_FILE | _CRTDBG_MODE_DEBUG);
		_CrtSetReportFile(_CRT_ASSERT, _CRTDBG_FILE_STDERR);
		_CrtSetReportMode(_CRT_ERROR, _CRTDBG_MODE_FILE | _CRTDBG_MODE_DEBUG);
		_CrtSetReportFile(_CRT_ERROR, _CRTDBG_FILE_STDERR);
	}
}


/// <summary>
/// Selects a crash for testing. The two functions below cause it.
/// </summary>
void Exception_Set_Test_Mode(char const * mode)
{
	if (mode == NULL) {
		TestMode[0] = '\0';
		return;
	}

	strncpy(TestMode, mode, sizeof(TestMode) - 1);
	TestMode[sizeof(TestMode) - 1] = '\0';
}


static DWORD WINAPI Test_Worker_Thread(LPVOID)
{
	// Writing to this address always crashes.
	*(volatile int *)16 = 1;
	return(0);
}


static void CALLBACK Test_Timer_Callback(UINT, UINT, DWORD_PTR, DWORD_PTR, DWORD_PTR)
{
	*(volatile int *)16 = 1;
}


#pragma warning(push)
#pragma warning(disable : 4717)
static unsigned Test_Recurse(unsigned depth)
{
	volatile char block[4096];
	block[0] = (char)depth;

	return(Test_Recurse(depth + 1) + block[0]);
}
#pragma warning(pop)


class TestPureBaseClass
{
	public:
		TestPureBaseClass(void);
		virtual ~TestPureBaseClass(void) {}
		virtual void Call_It(void) = 0;
};


// Calling this from the constructor hides the pure virtual call from the compiler.
static __declspec(noinline) void Invoke_Pure_Call(TestPureBaseClass * object)
{
	object->Call_It();
}


TestPureBaseClass::TestPureBaseClass(void)
{
	Invoke_Pure_Call(this);
}


class TestPureDerivedClass : public TestPureBaseClass
{
	public:
		virtual void Call_It(void) override {}
};


void Exception_Run_Immediate_Test(void)
{
	if (TestMode[0] == '\0') {
		return;
		}

	if (stricmp(TestMode, "av-read") == 0) {
		volatile int const value = *(volatile int *)16;
		(void)value;

	} else if (stricmp(TestMode, "av-write") == 0) {
		*(volatile int *)16 = 1;

	} else if (stricmp(TestMode, "stack") == 0) {
		Test_Recurse(0);

	} else if (stricmp(TestMode, "purecall") == 0) {
		TestPureDerivedClass instance;

	} else if (stricmp(TestMode, "terminate") == 0) {
		std::terminate();

	} else if (stricmp(TestMode, "invalidparam") == 0) {
		char target[4];
		strcpy_s(target, 0, "longer than the buffer");

	} else if (stricmp(TestMode, "fatal") == 0) {
		Fatal("Requested test failure %d.", 1);

	} else if (stricmp(TestMode, "worker") == 0) {
		HANDLE const thread = CreateThread(NULL, 0, Test_Worker_Thread, NULL, 0, NULL);
		if (thread != NULL) {
			WaitForSingleObject(thread, INFINITE);
	}

	} else if (stricmp(TestMode, "sectionfault") == 0) {
		TestSectionFault = true;
		*(volatile int *)16 = 1;
	}
}


static LRESULT CALLBACK Test_Window_Procedure(HWND window, UINT message, WPARAM wparam, LPARAM lparam, UINT_PTR, DWORD_PTR)
{
	if (message == WM_EXCEPTION_TEST) {
		Exception_Wndproc_Test_Fault();
		return(0);
	}
	return(DefSubclassProc(window, message, wparam, lparam));
}


void Exception_Run_Post_Window_Test(void)
{
	if (stricmp(TestMode, "wndproc") == 0) {
		SetWindowSubclass(MainWindow, Test_Window_Procedure, 1, 0);
		PostMessage(MainWindow, WM_EXCEPTION_TEST, 0, 0);

	} else if (stricmp(TestMode, "timer") == 0) {
		timeSetEvent(200, 10, Test_Timer_Callback, 0, TIME_ONESHOT);
	}
}


void Exception_Wndproc_Test_Fault(void)
{
	*(volatile int *)16 = 1;
}

#else

void Install_Exception_Handler(void)
{
}


void Exception_Register_Log_File(char const *)
{
}


bool Describe_Code_Address(void const *, char * buffer, unsigned size)
{
	if (buffer != NULL && size != 0) {
		buffer[0] = '\0';
	}

	return(false);
}


bool Exception_Register_Result(char const *, void const *, unsigned, unsigned)
{
	return(true);
}


bool Replace_File(char const *, char const *, void const *, unsigned)
{
	return(false);
}


void Exception_Set_Unattended(bool)
{
}


void Exception_Set_Test_Mode(char const *)
{
}


void Exception_Run_Immediate_Test(void)
{
}


void Exception_Run_Post_Window_Test(void)
{
}


void Exception_Wndproc_Test_Fault(void)
{
}

#endif
