#include "WannaCryScanner.hpp"
#include <cstdlib>
#include <stdexcept>
#include <algorithm>
#include <filesystem>

namespace fs = std::filesystem;
using std::string;
using std::vector;

// Define static member
vector<string> WannaCryScanner::wannacryExts;

WannaCryScanner::WannaCryScanner()
{
	const char *home = std::getenv("HOME");
	if (!home)
		throw std::runtime_error("Can't determine HOME dir");
	infectionPath = string(home) + "/infection";

	if (wannacryExts.empty())
		loadWannaCryExtensions();
}

WannaCryScanner::WannaCryScanner(const string &path) : infectionPath(path)
{
	if (wannacryExts.empty())
		loadWannaCryExtensions();
}

void WannaCryScanner::loadWannaCryExtensions()
{
	wannacryExts = {
		".doc", ".docx", ".xls", ".xlsx", ".ppt", ".pptx", ".pst", ".ost",
		".msg", ".eml", ".vsd", ".vsdx", ".txt", ".csv", ".rtf", ".123",
		".wks", ".wk1", ".pdf", ".dwg", ".onetoc2", ".snt", ".jpeg", ".jpg",
		".docb", ".docm", ".dot", ".dotm", ".dotx", ".xlsm", ".xlsb", ".xlw",
		".xlt", ".xlm", ".xlc", ".xltx", ".xltm", ".pptm", ".pot", ".pps",
		".ppsm", ".ppsx", ".ppam", ".potx", ".potm", ".edb", ".hwp", ".602",
		".sxi", ".sti", ".sldx", ".sldm", ".vdi", ".vmdk", ".vmx", ".gpg",
		".aes", ".ARC", ".PAQ", ".bz2", ".tbk", ".bak", ".tar", ".tgz",
		".gz", ".7z", ".rar", ".zip", ".backup", ".iso", ".vcd", ".bmp",
		".png", ".gif", ".raw", ".cgm", ".tif", ".tiff", ".nef", ".psd",
		".ai", ".svg", ".djvu", ".m4u", ".m3u", ".mid", ".wma", ".flv",
		".3g2", ".mkv", ".3gp", ".mp4", ".mov", ".avi", ".asf", ".mpeg",
		".vob", ".mpg", ".wmv", ".fla", ".swf", ".wav", ".mp3", ".sh",
		".class", ".jar", ".java", ".rb", ".asp", ".php", ".jsp", ".brd",
		".sch", ".dch", ".dip", ".pl", ".vb", ".vbs", ".ps1", ".bat",
		".cmd", ".js", ".asm", ".h", ".pas", ".cpp", ".c", ".cs", ".suo",
		".sln", ".ldf", ".mdf", ".ibd", ".myi", ".myd", ".frm", ".odb",
		".dbf", ".db", ".mdb", ".accdb", ".sql", ".sqlitedb", ".sqlite3",
		".asc", ".lay6", ".lay", ".mml", ".sxm", ".otg", ".odg", ".uop",
		".std", ".sxd", ".otp", ".odp", ".wb2", ".slk", ".dif", ".stc",
		".sxc", ".ots", ".ods", ".3dm", ".max", ".3ds", ".uot", ".stw",
		".sxw", ".ott", ".odt", ".pem", ".p12", ".csr", ".crt", ".key",
		".pfx", ".der"};
}

bool WannaCryScanner::hasVulnerableExtension(const string &filename) const
{
	size_t dotPos = filename.find_last_of('.');
	if (dotPos == string::npos)
		return false;

	string ext = filename.substr(dotPos);
	return std::find(wannacryExts.begin(), wannacryExts.end(), ext) != wannacryExts.end();
}

bool WannaCryScanner::hasFtExtension(const string &filename) const
{
	return filename.size() > 3 && filename.substr(filename.size() - 3) == ".ft";
}

bool WannaCryScanner::isValidTarget(const string &filename, bool reverseMode) const
{
	if (reverseMode)
		return hasFtExtension(filename);
	return hasVulnerableExtension(filename) && !hasFtExtension(filename);
}

vector<string> WannaCryScanner::scan(bool reverseMode)
{
	vector<string> files;

	if (!fs::exists(infectionPath) || !fs::is_directory(infectionPath))
		return files;

	for (const auto &entry : fs::directory_iterator(infectionPath))
	{
		if (entry.is_regular_file())
		{
			string filepath = entry.path().string();
			string filename = entry.path().filename().string();

			if (isValidTarget(filename, reverseMode))
				files.push_back(filepath);
		}
	}

	return files;
}