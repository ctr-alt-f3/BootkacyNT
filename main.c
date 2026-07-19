#define wcslen m_wcslen
#define PHNT_MODE PHNT_MODE_USER 
#include <phnt_windows.h>
#include <phnt.h>
#include <ntddkbd.h>
#include <stddef.h>
#include <ntrtl.h>
#pragma comment(lib, "ntdll.lib")

//AKT 1
size_t m_wcslen(const wchar_t* s) {
	const wchar_t* p = s;
	while (*p) p++;
	return p - s;
}

void StrDisplay(PCWSTR sourceString, UCHAR displayTime, void** mem) {
	PUNICODE_STRING msg1 = *mem;
	RtlInitUnicodeString(msg1, sourceString);
	NtDisplayString(msg1);
	LARGE_INTEGER delay;
	delay.QuadPart = -(displayTime * 1000000);
	NtDelayExecution(FALSE, &delay);
	return;
}



void StrBootDraw(PCWSTR sourceString, UCHAR displayTime, void** mem) {
	PUNICODE_STRING msg1 = *mem;
	RtlInitUnicodeString(msg1, sourceString);
	NtDrawText(msg1);
	LARGE_INTEGER delay;
	delay.QuadPart = -(displayTime * 1000000);
	NtDelayExecution(FALSE, &delay);
	return;
}

void ShowError() {
	SIZE_T size = 1;
	PVOID mem = NULL;

	NtAllocateVirtualMemory(NtCurrentProcess(), &mem, 0, &size, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
	StrBootDraw(L"Error encoured...\n", 20, mem);
	StrDisplay(L"Error encoured...\n", 20, mem);
	NtTerminateProcess(NtCurrentProcess(), 0x69);


}
// AKT 2
NTSTATUS NTAPI NtProcessStartup(PPEB PEB) {
	HANDLE file;
	OBJECT_ATTRIBUTES attrs;
	UNICODE_STRING msg;
	RtlInitUnicodeString(&msg, L"\\??\\C:\\Users\\ghasdhc\\Desktop\\szewcy.txt");
	InitializeObjectAttributes(&attrs, &msg, OBJ_CASE_INSENSITIVE, NULL, NULL);
	IO_STATUS_BLOCK skip;
	NTSTATUS stat = NtCreateFile(&file, FILE_GENERIC_READ, &attrs, &skip, NULL, FILE_ATTRIBUTE_NORMAL, FILE_SHARE_READ | FILE_SHARE_WRITE, FILE_OPEN, FILE_SYNCHRONOUS_IO_NONALERT, NULL, 0);
	if (!(NT_SUCCESS(stat))) {
		ShowError();
	}
	HANDLE hProc = NtCurrentProcess();
	
	FILE_STANDARD_INFORMATION fileInfo;
	SIZE_T size;
	 stat =  NtQueryInformationFile(file, &skip, &fileInfo, sizeof(FILE_STANDARD_INFORMATION), FileStandardInformation);
	if (!(NT_SUCCESS(stat))) {
	}
	if (NT_SUCCESS(stat)) {
		size = fileInfo.EndOfFile.QuadPart;
	}
	else {
		size = 148574;
	}          
	SIZE_T oryginalFileSize = size;
	PVOID mem = NULL;

	stat = NtAllocateVirtualMemory(hProc, &mem, 0, &size, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
	if (!(NT_SUCCESS(stat))) {
		NtClose(file);
		ShowError();
	}
	stat = NtReadFile(file, NULL, NULL, NULL, &skip, mem, (ULONG)oryginalFileSize, NULL, NULL);
	if (!(NT_SUCCESS(stat))) {
		NtClose(file);
		ShowError();
	}
	ULONG seed = 2137;
	ULONG random = RtlRandomEx(&seed);
	random %= oryginalFileSize - 2000; //bc i don't want to take the last line
	for (;random < oryginalFileSize && ((char*)mem)[random] != '\n';random++); //segv 4free
	random++; //random is a first char

	UINT i = random;
	for (;i < oryginalFileSize - 1000 && ((char*)mem)[i] != '\n';i++); //i is a last char
	i-=1; //just because
	//i is last char
	
	
	//AKT 3
	STRING utf8string;
	utf8string.Buffer = (char*)mem + random;
	utf8string.Length = (USHORT)(i - random);
	utf8string.MaximumLength = utf8string.Length + 2;

	SIZE_T size2 = 1;
	PVOID mem2 = NULL;
	stat = NtAllocateVirtualMemory(NtCurrentProcess(), &mem2, 0, &size2, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
	if (!(NT_SUCCESS(stat))) {
		ShowError();
	}

	UNICODE_STRING line;
	line.MaximumLength = utf8string.MaximumLength * sizeof(WCHAR);
	line.Buffer = mem2;
	line.Length = utf8string.Length*2;
	stat = RtlUTF8StringToUnicodeString(&line, &utf8string,0);
	if (!(NT_SUCCESS(stat))) {
		ShowError();
	}


	LARGE_INTEGER delay;
	delay.QuadPart = -(50 * 1000000);
	
	//NtDisplayString(&line);
	NtDrawText(&line);
	NtDelayExecution(FALSE, &delay);
	NtTerminateProcess(hProc, 0);
}


/*
Trzeba mieć duży takt.
By skończyć trzeci akt.
To nie złudzenie — to fakt.
Koniec aktu trzeciego i ostatniego
*/
