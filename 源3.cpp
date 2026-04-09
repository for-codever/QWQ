#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <initializer_list>
#include <algorithm>

namespace CampusNav {
    namespace V4 {

        class CampusNav {
        private:
            std::unordered_map<int, std::string> locationMap;
            std::unordered_set<std::string> locationNameSet;
            std::vector<std::string> searchHistory;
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
                if (locationNameSet.count(locationName)) return false;
                locationMap[nextId] = locationName;
                locationNameSet.insert(locationName);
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

            bool batchAddLocations(const std::vector<std::string>& locationNames) {
                bool allSuccess = true;
                for (const auto& name : locationNames) {
                    if (!addLocation(name)) allSuccess = false;
                }
                return allSuccess;
            }

            bool deleteLocation(int locationId) {
                auto it = locationMap.find(locationId);
                if (it == locationMap.end()) return false;
                locationNameSet.erase(it->second);
                locationMap.erase(it);
                return true;
            }

            bool updateLocation(int locationId, const std::string& newLocationName) {
                auto it = locationMap.find(locationId);
                if (it == locationMap.end()) return false;
                if (locationNameSet.count(newLocationName) && newLocationName != it->second) return false;
                locationNameSet.erase(it->second);
                locationMap[locationId] = newLocationName;
                locationNameSet.insert(newLocationName);
                return true;
            }

            bool exactSearch(const std::string& locationName) {
                if (!locationName.empty()) {
                    searchHistory.push_back(locationName);
                }
                return locationNameSet.count(locationName) > 0;
            }

            std::vector<std::pair<int, std::string>> fuzzySearch(const std::string& keyword) {
                std::vector<std::pair<int, std::string>> result;
                if (keyword.empty()) return result;
                searchHistory.push_back(keyword);
                for (const auto& pair : locationMap) {
                    if (pair.second.find(keyword) != std::string::npos) {
                        result.emplace_back(pair.first, pair.second);
                    }
                }
                return result;
            }

            std::vector<std::string> getSearchHistory() {
                return searchHistory;
            }

            std::unordered_map<int, std::string> getAllLocations() {
                return locationMap;
            }
        };

    } // namespace V4
} // namespace CampusNav

int main() {
    CampusNav::V4::CampusNav nav;
    nav.initDefaultLocations();

    auto res = nav.fuzzySearch("宿舍楼");
    for (const auto& pair : res) {
        std::cout << "ID: " << pair.first << " 名称: " << pair.second << std::endl;
    }
    return 0;
}