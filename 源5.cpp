#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <initializer_list>
#include <algorithm>
#include <mutex>
#include <stdexcept>
#include "源2.cpp"
#include "源3.cpp"
#include "源4.cpp"

namespace CampusNav {
    namespace V6 {

        class CampusNavAPI {
        private:
            std::unordered_map<int, std::string> locationMap;
            std::unordered_set<std::string> locationNameSet;
            std::vector<std::string> searchHistory;
            int nextId = 1;
            mutable std::mutex mtx;

            const std::vector<std::string> defaultLocations = {
                "图书馆", "致远楼", "健身房", "食堂", "弘义楼",
                "明德楼", "明善楼", "航空航天实验", "弘义楼西", "弘义楼东",
                "3B宿舍楼", "3A宿舍楼", "2B宿舍楼", "2A宿舍楼", "1B宿舍楼",
                "1A宿舍楼", "师生活动中心", "快递站", "东门", "北门", "荒地"
            };

            int getMatchScore(const std::string& locationName, const std::string& keyword) const {
                size_t pos = locationName.find(keyword);
                if (pos == std::string::npos) return 0;
                if (pos == 0) return 100;
                return 50;
            }
        public:
            bool initDefaultLocations() {
                std::lock_guard<std::mutex> lock(mtx);
                bool allSuccess = true;
                for (const auto& loc : defaultLocations) {
                    if (loc.empty() || locationNameSet.count(loc)) {
                        allSuccess = false;
                        continue;
                    }
                    locationMap[nextId] = loc;
                    locationNameSet.insert(loc);
                    nextId++;
                }
                return allSuccess;
            }

            bool addLocation(const std::string& locationName) {
                std::lock_guard<std::mutex> lock(mtx);
                if (locationName.empty()) throw std::invalid_argument("Location name cannot be empty");
                if (locationNameSet.count(locationName)) return false;
                locationMap[nextId] = locationName;
                locationNameSet.insert(locationName);
                nextId++;
                return true;
            }

            bool batchAddLocations(const std::initializer_list<std::string>& locationNames) {
                std::lock_guard<std::mutex> lock(mtx);
                bool allSuccess = true;
                for (const auto& name : locationNames) {
                    if (name.empty() || locationNameSet.count(name)) {
                        allSuccess = false;
                        continue;
                    }
                    locationMap[nextId] = name;
                    locationNameSet.insert(name);
                    nextId++;
                }
                return allSuccess;
            }

            bool batchAddLocations(const std::vector<std::string>& locationNames) {
                std::lock_guard<std::mutex> lock(mtx);
                bool allSuccess = true;
                for (const auto& name : locationNames) {
                    if (name.empty() || locationNameSet.count(name)) {
                        allSuccess = false;
                        continue;
                    }
                    locationMap[nextId] = name;
                    locationNameSet.insert(name);
                    nextId++;
                }
                return allSuccess;
            }

            bool deleteLocation(int locationId) {
                std::lock_guard<std::mutex> lock(mtx);
                auto it = locationMap.find(locationId);
                if (it == locationMap.end()) return false;
                locationNameSet.erase(it->second);
                locationMap.erase(it);
                return true;
            }

            bool updateLocation(int locationId, const std::string& newLocationName) {
                std::lock_guard<std::mutex> lock(mtx);
                if (newLocationName.empty()) throw std::invalid_argument("New location name cannot be empty");
                auto it = locationMap.find(locationId);
                if (it == locationMap.end()) return false;
                if (locationNameSet.count(newLocationName) && newLocationName != it->second) return false;
                locationNameSet.erase(it->second);
                locationMap[locationId] = newLocationName;
                locationNameSet.insert(newLocationName);
                return true;
            }

            bool exactSearch(const std::string& locationName) {
                std::lock_guard<std::mutex> lock(mtx);
                if (locationName.empty()) throw std::invalid_argument("Search keyword cannot be empty");
                searchHistory.push_back(locationName);
                return locationNameSet.count(locationName) > 0;
            }

            std::vector<std::pair<int, std::string>> fuzzySearch(const std::string& keyword) {
                std::lock_guard<std::mutex> lock(mtx);
                std::vector<std::pair<int, std::string>> result;
                if (keyword.empty()) throw std::invalid_argument("Search keyword cannot be empty");
                searchHistory.push_back(keyword);
                std::vector<std::pair<int, std::pair<std::string, int>>> tempList;
                for (const auto& pair : locationMap) {
                    int score = getMatchScore(pair.second, keyword);
                    if (score > 0) {
                        tempList.emplace_back(pair.first, std::make_pair(pair.second, score));
                    }
                }
                std::sort(tempList.begin(), tempList.end(),)
                return a.second.second > b.second.second;
            });
            for (const auto& item : tempList) {
                result.emplace_back(item.first, item.second.first);
            }
            return result;
        }

        std::vector<std::string>; getSearchHistory() const {
            std::lock_guard<std::mutex> lock(mtx);
            return searchHistory;
        }

        bool clearSearchHistory() {
            std::lock_guard<std::mutex> lock(mtx);
            searchHistory.clear();
            return true;
        }

        bool deleteHistoryItem(size_t index) {
            std::lock_guard<std::mutex> lock(mtx);
            if (index >= searchHistory.size()) return false;
            searchHistory.erase(searchHistory.begin() + index);
            return true;
        }

        std::vector<std::string> getUniqueSearchHistory() const {
            std::lock_guard<std::mutex> lock(mtx);
            std::unordered_set<std::string> uniqueSet;
            std::vector<std::string> uniqueList;
            for (auto it = searchHistory.rbegin(); it != searchHistory.rend(); ++it) {
                if (uniqueSet.insert(*it).second) {
                    uniqueList.push_back(*it);
                }
            }
            std::reverse(uniqueList.begin(), uniqueList.end());
            return uniqueList;
        }

        std::unordered_map<int, std::string> getAllLocations() const {
            std::lock_guard<std::mutex> lock(mtx);
            return locationMap;
        }

        size_t getLocationCount() const {
            std::lock_guard<std::mutex> lock(mtx);
            return locationMap.size();
        }
    };

} // namespace V6
} // namespace CampusNav

int main() {
    CampusNav::V6::CampusNavAPI campusNav;
    campusNav.initDefaultLocations();

    auto searchRes = campusNav.fuzzySearch("宿舍楼");
    std::cout << "模糊搜索结果：" << std::endl;
    for (const auto& item : searchRes) {
        std::cout << "ID: " << item.first << " | 地点名称: " << item.second << std::endl;
    }

    std::cout << "\n搜索历史：" << std::endl;
    auto history = campusNav.getSearchHistory();
    for (const auto& kw : history) {
        std::cout << kw << std::endl;
    }

    return 0;
}