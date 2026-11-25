class Solution {
public:
    vector<string> removeSubfolders(vector<string>& paths) {
        std::ranges::sort(paths);
        
        std::unordered_set<std::string> folders{};
        std::unordered_set<int> subfolders{};

        for (int i = 0; i < paths.size(); ++i) {
            const auto& path = paths[i];

            if (path.empty()) { continue; }

            std::vector<std::string> subpaths{};
            
            std::size_t pos = path.find('/', 1);
            while (pos != std::string::npos) {
                subpaths.push_back(path.substr(0, pos));
                pos = path.find('/', pos + 1);
            }
            if (path.back() != '/') {
                subpaths.push_back(path);
            }

            if (subpaths.empty()) { continue; }

            bool is_folder = true;
            for (const auto& subpath : subpaths) {
                if (folders.contains(subpath)) {
                    is_folder = false;
                    break;
                }
            }
            if (is_folder) {
                folders.emplace(subpaths.back());
            }
            else {
                subfolders.emplace(i);
            }
        }

        std::vector<std::string> result{};
        for (int i = 0; i < paths.size(); ++i) {
            if (!subfolders.contains(i)) {
                result.push_back(paths[i]);
            }
        }

        return result;
    }
};