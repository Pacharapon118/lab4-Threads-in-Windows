#include <iostream>
#include <windows.h>
#include <string>
int main()
{
    STARTUPINFO si;
    PROCESS_INFORMATION pi;
    ZeroMemory(&si, sizeof(si));
    si.cb = sizeof(si);
    ZeroMemory(&pi, sizeof(pi));
    std::wstring cmdLine = L"cmd.exe /c dir";
    if (CreateProcess(
            NULL,
            const_cast<LPWSTR>(cmdLine.c_str()),
            NULL,
            NULL,
            FALSE,
            CREATE_NO_WINDOW,
            NULL,
            NULL,
            &si,
            &pi
            ))
    {
        std::wcout << L"DIR command process created successfully!" << std::endl;
        std::wcout << L"Process ID: " << pi.dwProcessId << std::endl;
        WaitForSingleObject(pi.hProcess, INFINITE);
        DWORD exitCode;
        GetExitCodeProcess(pi.hProcess, &exitCode);
        std::wcout << L"Process finished with exit code: " << exitCode << std::endl;
        CloseHandle(pi.hProcess);
        CloseHandle(pi.hThread);
    }
    else
    {
        std::wcerr << L"Failed to create process. Error: " << GetLastError() << std::endl;
    }

    return 0;
}