#include "scanner.h"
#include <filesystem>

namespace fs = std::filesystem;

std::vector<std::wstring> ScanForExeFiles() {
	std::vector<std::wstring> results;

	std::vector<fs::path> paths = {
		L"C:\\Program Files",
		L"C:\\Program Files (x86"

	};
	for (const auto& base : paths) {
		try {
			for (const auto& entry :
				fs::recursive_directory_iterator(base)) {
				if (fs::is_regular_file(entry.path()) && entry.path().extension() == L".exe") {

					results.push_back(entry.path().wstring());

				}
			}
		}
		catch (...) {
			// skip protected files

		}
	}
	return results;
}