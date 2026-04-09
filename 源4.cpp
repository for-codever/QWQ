#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <initializer_list>
#include <algorithm>
#include "源2.cpp"
#include "源3.cpp"

namespace CampusNav {
    namespace V5 {

        class CampusNav {
        private:
            std::unordered_map<int, std::string> locationMap; // ID -> 地点名
            std::unordered_set<std::string> locationNameSet;  // 地点名去重集合
            std::vector<std::string> searchHistory;            // 搜索历史
            int nextId = 1;                                     // 下一个地点ID

            // 默认地点列表
            const std::vector<std::string> defaultLocations = {
                "图书馆", "致远楼", "健身房", "食堂", "弘义楼",
                "明德楼", "明善楼", "航空航天实验", "弘义楼西", "弘义楼东",
                "3B宿舍楼", "3A宿舍楼", "2B宿舍楼", "2A宿舍楼", "1B宿舍楼",
                "1A宿舍楼", "师生活动中心", "快递站", "东门", "北门", "荒地"
            };

            // 计算匹配分数：关键词在开头得100分，在中间得50分，不匹配得0分
            int getMatchScore(const std::string& locationName, const std::string& keyword) {
                size_t pos = locationName.find(keyword);
                if (pos == std::string::npos) return 0;       // 未找到
                if (pos == 0) return 100;                      // 关键词在开头
                return 50;                                      // 关键词在中间
            }

        public:
            // 初始化默认地点
            bool initDefaultLocations() {
                bool allSuccess = true;
                for (const auto& loc : defaultLocations) {
                    if (!addLocation(loc)) allSuccess = false;
                }
                return allSuccess;
            }

            // 添加单个地点
            bool addLocation(const std::string& locationName) {
                // 修复：补全截断的逻辑
                if (locationName.empty() || locationNameSet.count(locationName)) {
                    return false; // 空字符串或地点已存在，添加失败
                }
                locationMap[nextId] = locationName;
                locationNameSet.insert(locationName);
                nextId++;
                return true;
            }

            // 批量添加地点（initializer_list 版本）
            bool batchAddLocations(const std::initializer_list<std::string>& locationNames) {
                bool allSuccess = true;
                for (const auto& name : locationNames) {
                    if (!addLocation(name)) allSuccess = false;
                }
                return allSuccess;
            }

            // 批量添加地点（vector 版本）
            bool batchAddLocations(const std::vector<std::string>& locationNames) {
                bool allSuccess = true;
                for (const auto& name : locationNames) {
                    if (!addLocation(name)) allSuccess = false;
                }
                return allSuccess;
            }

            // 删除地点（通过ID）
            bool deleteLocation(int locationId) {
                auto it = locationMap.find(locationId);
                if (it == locationMap.end()) return false;
                locationNameSet.erase(it->second); // 同步删除去重集合中的记录
                locationMap.erase(it);
                return true;
            }

            // 更新地点名称
            bool updateLocation(int locationId, const std::string& newLocationName) {
                if (newLocationName.empty()) return false;
                auto it = locationMap.find(locationId);
                if (it == locationMap.end()) return false;
                // 如果新名称已存在且不是当前名称，则更新失败
                if (locationNameSet.count(newLocationName) && newLocationName != it->second) {
                    return false;
                }
                locationNameSet.erase(it->second);
                locationMap[locationId] = newLocationName;
                locationNameSet.insert(newLocationName);
                return true;
            }

            // 精确搜索
            bool exactSearch(const std::string& locationName) {
                if (!locationName.empty()) {
                    searchHistory.push_back(locationName);
                }
                return locationNameSet.count(locationName) > 0;
            }

            // 模糊搜索（按匹配分数排序）
            std::vector<std::pair<int, std::string>> fuzzySearch(const std::string& keyword) {
                std::vector<std::pair<int, std::string>> result;
                if (keyword.empty()) return result;
                searchHistory.push_back(keyword);

                // 临时列表：存储 <ID, <地点名, 匹配分数>>
                std::vector<std::pair<int, std::pair<std::string, int>>> tempList;
                for (const auto& pair : locationMap) {
                    int score = getMatchScore(pair.second, keyword);
                    if (score > 0) {
                        tempList.emplace_back(pair.first, std::make_pair(pair.second, score));
                    }
                }

                // 修复：Lambda 表达式参数列表修正为正确的语法
                std::sort(tempList.begin(), tempList.end(), []

            // 提取结果（只保留 ID 和地点名）
            for (const auto& item : tempList) {
                result.emplace_back(item.first, item.second.first);
            }
            return result;
        }

        // 获取完整搜索历史;;;;
            std::vector<std::string>; auto getSearchHistory() {
            return CampusNav::V3::CampusNav::searchHistory;
        }

        // 清空搜索历史
        bool clearSearchHistory() {
            CampusNav::V3::CampusNav::searchHistory.clear();
            return true;
        }

        // 删除指定索引的历史记录
        bool deleteHistoryItem(size_t index) {
            if (index >= CampusNav::V3::CampusNav::CampusNav::V3::CampusNav::searchHistory.size()) return false;
            CampusNav::V3::CampusNav::searchHistory.erase(CampusNav::V3::CampusNav::searchHistory.begin() + index);
            return true;
        }

        // 获取去重后的搜索历史（保留最近一次搜索的顺序）
        std::vector<std::string> getUniqueSearchHistory() {
            std::unordered_set<std::string> uniqueSet;
            std::vector<std::string> uniqueList;
            // 反向遍历，保留最近的搜索
            for (auto it = CampusNav::V3::CampusNav::searchHistory.rbegin(); it != CampusNav::V3::CampusNav::searchHistory.rend(); ++it) {
                if (uniqueSet.insert(*it).second) {
                    uniqueList.push_back(*it);
                }
            }
            std::reverse(uniqueList.begin(), uniqueList.end()); // 恢复顺序
            return uniqueList;
        }

        // 获取所有地点
        std::unordered_map<int, std::string> getAllLocations() {
            return CampusNav::V4::CampusNav::locationMap;
        }
    };

} // namespace V5
} // namespace CampusNav

int main() {
    CampusNav::V5::CampusNav nav;
    nav.initDefaultLocations();

    // 测试模糊搜索"弘义楼"
    std::cout << "=== 模糊搜索'弘义楼' ===" << std::endl;
    auto res = nav.fuzzySearch("弘义楼");
    for (const auto& pair : res) {
        std::cout << "ID: " << pair.first << "  名称: " << pair.second << std::endl;
    }

    return 0;
}