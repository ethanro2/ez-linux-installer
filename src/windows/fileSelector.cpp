#include "fileSelector.h"
#include <iostream>
#include <string>
#include <windows.h>
#include <shlobj.h>

std::string openFilePicker() {
    OPENFILENAMEA ofn;
    char fileBuffer[260] = {0};

    ZeroMemory(&ofn, sizeof(ofn));
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = nullptr;
    ofn.lpstrFile = fileBuffer;
    ofn.nMaxFile = sizeof(fileBuffer);
    ofn.lpstrFilter = "All Files\0*.*\0Text Files\0*.txt\0\0";
    ofn.nFilterIndex = 1;
    ofn.lpstrFileTitle = nullptr;
    ofn.nMaxFileTitle = 0;
    ofn.lpstrInitialDir = nullptr;
    ofn.Flags = OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST | OFN_NOCHANGEDIR;

    if (GetOpenFileNameA(&ofn) == TRUE) {
        std::string selectedPath = fileBuffer;
        return selectedPath;
    }

    return "";
}

std::string driveSelector() {
    BROWSEINFOA browseInfo = {};
    char buffer[MAX_PATH] = {0};

    browseInfo.hwndOwner = nullptr;
    browseInfo.pidlRoot = nullptr;
    browseInfo.pszDisplayName = buffer;
    browseInfo.lpszTitle = "Select a drive";
    browseInfo.ulFlags = BIF_RETURNONLYFSDIRS | BIF_NEWDIALOGSTYLE;
    browseInfo.lpfn = nullptr;
    browseInfo.lParam = 0;

    PIDLIST_ABSOLUTE selectedItem = SHBrowseForFolderA(&browseInfo);
    if (selectedItem != nullptr) {
        if (SHGetPathFromIDListA(selectedItem, buffer)) {
            std::string selectedPath = buffer;
            CoTaskMemFree(selectedItem);
            return selectedPath;
        }

        ILFree(selectedItem);
    }

    return "";
}