#include <fstream>
#include <string>

using namespace std;

// 현재 메모리 사용량(VmRSS)과 피크 메모리 사용량(VmPeak)을 읽어 반환하는 함수
pair<size_t, size_t> getMemoryUsage() {
    ifstream proc("/proc/self/status"); // 프로세스 메모리 정보를 담고 있는 파일
    string line;
    size_t currentMemory = 0; // 현재 메모리 사용량 (KB)
    size_t peakMemory = 0;    // 피크 메모리 사용량 (KB)

    // 파일에서 라인을 읽으며 "VmRSS"와 "VmPeak" 키워드를 검색
    while (getline(proc, line)) {
        // 정규식을 이용하여 숫자만 추출
        if (line.find("VmRSS:") != string::npos) {
            currentMemory = stoul(line.substr(line.find_first_of("0123456789")));
        } else if (line.find("VmPeak:") != string::npos) {
            peakMemory = stoul(line.substr(line.find_first_of("0123456789")));
        }
    }
    return make_pair(currentMemory, peakMemory);
}
