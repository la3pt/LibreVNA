#ifndef FSPATH_H
#define FSPATH_H

#include <QString>
#include <filesystem>
#include <string>

// Convert a file name to a std::filesystem::path that keeps non-ASCII
// characters (e.g. Norwegian æ, ø, å) intact on every platform.
//
// QString::toStdString() returns UTF-8. On Linux/macOS that is the native
// encoding, but on Windows the narrow std::fstream::open(std::string)
// overload interprets the bytes in the ANSI code page, so any path containing
// non-ASCII characters fails to open. Building the path from the UTF-16
// wide string makes std::fstream use the wide-character Windows file API.
inline std::filesystem::path toFsPath(const QString &name)
{
#ifdef _WIN32
    return std::filesystem::path(name.toStdWString());
#else
    return std::filesystem::path(name.toStdString());
#endif
}

// Same as above, for a UTF-8 encoded std::string (e.g. from QString::toStdString())
inline std::filesystem::path toFsPath(const std::string &utf8name)
{
    return toFsPath(QString::fromStdString(utf8name));
}

#endif // FSPATH_H
