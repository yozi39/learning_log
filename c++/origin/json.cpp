#include <bits/stdc++.h>
#include "json.hpp"
using namespace std;

using json = nlohmann::json;

int main() {
    json result;

    // 1. 像字典一样存数据
    result["gcd"] = 6;
    result["x"] = -1;
    result["y"] = 2;

    // 2. 数组 / 列表
    result["steps"] = json::array();
    json steps;

    result["steps"].push_back({
        {"a", 30},
        {"b", 18},
        {"q", 1},
        {"r", 12}
    });

    result["steps"].push_back({
        {"a", json::array({json::object({{"z",12},{"zz",24}}),12})},//演示一下怎么存数组,以及字典
        {"b", 12},
        {"q", 1},
        {"r", 6}
    });

    // 3. 输出到终端
    cout << result.dump(2) << endl;
    
    // 4. 写入文件
    ofstream fout("result.json");
    fout << result.dump(2);
    fout.close();

    return 0;
}

/*读文件
#include <bits/stdc++.h>
#include "json.hpp"
using namespace std;

using json = nlohmann::json;

int main() {
    ifstream fin("user_info.json");

    json j;
    fin >> j;   // 读文件里的 JSON，解析进 j

    cout << j["name"] << endl;
    cout << j["age"] << endl;

    return 0;
}
*/