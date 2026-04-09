#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <initializer_list>
#include <algorithm>

namespace CampusNav {
    namespace V2 {

        class CampusNav {
        private:
            std::unordered_map<int, std::string> idToLocation;
            std::unordered_set<std::string> locationSet;
            int nextId = 1;

            const std::vector<std::string> defaultLocations = {
                "图书馆", "致远楼", "健身房", "食堂", "弘义楼",
                "明德楼", "明善楼", "航空航天实验", "弘义楼西", "弘义楼东",
                "3B宿舍楼", "3A宿舍楼", "2B宿舍楼", "2A宿舍楼", "1B宿舍楼",
                "1A宿舍楼", "师生活动中心", "快递站", "东门", "北门", "荒地"
            };

        public:
            bool initDefaultLocations() {
                bool allSuccess = true;
                for (const auto& loc : defaultLocations) {
                    if (!addLocation(loc)) allSuccess = false;
                }
                return allSuccess;
            }

            bool addLocation(const std::string& locationName) {
                if (locationSet.count(locationName)) return false;
                idToLocation[nextId] = locationName;
                locationSet.insert(locationName);
                nextId++;
                return true;
            }

            bool batchAddLocations(const std::initializer_list<std::string>& locationNames) {
                bool allSuccess = true;
                for (const auto& name : locationNames) {
                    if (!addLocation(name)) allSuccess = false;
                }
                return allSuccess;
            }

            bool exactSearch(const std::string& locationName) {
                return locationSet.count(locationName) > 0;
            }

       
            std::vector<std::pair<int, std::string>> fuzzySearch(const std::string& keyword) {
                std::vector<std::pair<int, std::string>> result;
                if (keyword.empty()) return result;
                for (const auto& pair : idToLocation) {
                    if (pair.second.find(keyword) != std::string::npos) {
                        result.emplace_back(pair.first, pair.second);
                    }
                }
                return result;
            }

            std::string getLocationById(int id) {
                auto it = idToLocation.find(id);
                return it != idToLocation.end() ? it->second : "";
            }

            std::unordered_map<int, std::string> getAllLocations() {
                return idToLocation;
            }
        };

    } // namespace V2
} // namespace CampusNav

int main() {
    CampusNav::V2::CampusNav nav;
    nav.initDefaultLocations();

    auto res = nav.fuzzySearch("宿舍楼");
    for (const auto& loc : res) {
        std::cout << "ID: " << loc.first << " 名称: " << loc.second << std::endl;
    }
    return 0;
}