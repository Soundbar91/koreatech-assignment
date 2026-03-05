#include "PartJoin.h"
#include <iostream>
#include <fstream>
#include <thread>
#include <unordered_map>
#include <map>

using namespace std;

// unordered_map 자료구조에 적용할 커스텀 해시
struct JoinHash {
    size_t operator()(const string& key) const {
        size_t hash = 0;
        for (char ch : key) {
            hash = hash * hashSize + ch;
        }
        return hash;
    }
};

// 전역 벡터 버퍼 선언
vector<string> joinBuffer;

// 기존 BNLJ(0. 최적화 전, 1. 파일 입출력 최적화 후)
void blockNestedLoopJoin(const vector<Part>& parts, const vector<PartSupp>& partSupps) {
    joinBuffer.reserve(bufferSize); // 버퍼 크기 예약 (성능 최적화)
    const char* resultFile = "join.txt"; // 파일 이름은 Join.txt
    ofstream resultFileStream(resultFile);

    if (!resultFileStream.is_open()) {
        cerr << "Error: Could not open result file!" << endl;
        return;
    }

    map<string, vector<string>> partSuppIndex;

    // PartSupp 데이터를 인덱싱 (key: partkey, value: content 벡터)
    for (const auto& partSupp : partSupps) {
        partSuppIndex[partSupp.partkey].push_back(partSupp.content);
    }

    // Block Nested Loop Join 수행
    for (const auto& part : parts) {
        // 현재 Part의 partkey와 일치하는 PartSupp 검색
        auto it = partSuppIndex.find(part.partkey);
        if (it != partSuppIndex.end()) {
            // 검색 결과가 있으면 해당 PartSupp 데이터와 조인
            for (const string& partSuppContent : it->second) {
                // 조인 결과를 버퍼에 추가
                joinBuffer.push_back(part.content + partSuppContent);

                // 버퍼가 가득 찼을 경우 파일에 기록하고 버퍼를 비움
                if (joinBuffer.size() == bufferSize) {
                    for (const auto& entry : joinBuffer) {
                        resultFileStream << entry << endl;
                    }
                    joinBuffer.clear();
                }
            }
        }
    }

    // 버퍼에 남아 있는 데이터를 파일에 기록
    for (const auto& entry : joinBuffer) {
        resultFileStream << entry << endl;
    }

    cout << "Join process completed" << endl;

    // 파일 스트림 닫기
    resultFileStream.close();
}

// 벡터로 저장된 Part와 PartSupp 데이터를 조인하여 결과를 파일로 저장(2. 데이터 병렬처리)
void parallelBlockNestedLoopJoin(const vector<Part>& parts, const vector<PartSupp>& partSupps, int threadCount) {
    vector<thread> threads; // 작업을 분할하기 위한 스레드 저장
    vector<vector<string>> threadBuffers(threadCount); // 각 스레드의 조인 결과를 저장할 버퍼

    // PartSupp 데이터를 인덱싱 (partkey를 기준으로 매핑 진행)
    // Unordered_map을 사용하여 시간 복잡도 O(1)의 검색 가능
    // Hash를 이용한 Map이며, 들어온 자료가 많기 때문에 vector보다 더 빠를거라 판단하여 사용
    // 추가적으로 JoinHash를 이용하였고, 기존에 Hash 함수보다 성능 향상을 보임
    unordered_map<string, vector<string>, JoinHash> partSuppIndex; 
    partSuppIndex.reserve(partSupps.size()); // 초기 크기 예약하여 재해싱 최소화
    for (const auto& partSupp : partSupps) {
        partSuppIndex[partSupp.partkey].push_back(partSupp.content);
    }

    // 스레드 작업 함수
    auto threadTask = [&](int start, int end, int threadIdx) {
        for (int i = start; i < end; ++i) {
            const auto& part = parts[i];
            // 여기서 auto로 설정되는 변수의 자료형은 unordered_map
            auto it = partSuppIndex.find(part.partkey);
            // 현재 part의 Partkey와 매칭
            if (it != partSuppIndex.end()) {
                // 반복문에서 참고하는 값은 second, 즉 Content
                for (const string& partSuppContent : it->second) {
                    // 조인 결과를 해당 스레드의 버퍼에 추가 
                    threadBuffers[threadIdx].push_back(part.content + partSuppContent);
                }
            }
        }
    };

    // 작업량을 스레드 수로 분할하며, 스레드에 작업을 할당함 
    int blockSize = parts.size() / threadCount; // 각 스레드가 처리할 Part를 Blocksize로 표기
    for (int i = 0; i < threadCount; ++i) {
        // 시작 인덱스는 blocksize * i의 값으로 설정
        int start = i * blockSize; 
        // 종료 인덱스는 blocksize를 다 채운 값으로 설정
        int end = (i == threadCount - 1) ? parts.size() : start + blockSize;
        // 각 스레드를 생성하여 threads에 추가하고, 각 스레드의 범위와 버퍼 인덱스를 인자로 받음
        // emplace_back을 이용하여 threadTask 형태의 thread를 생성 할 수 있도록 하였음 
        threads.emplace_back(threadTask, start, end, i); 
    }

    // 모든 스레드가 작업을 완료할 때까지 대기
    for (auto& t : threads) t.join();

    // 결과 병합 및 파일 저장
    const char* resultFile = "join.txt";
    ofstream resultFileStream(resultFile);

    // 각 스레드의 결과를 버퍼 파일에 기록
    for (const auto& buffer : threadBuffers) {
        for (const auto& entry : buffer) {
            resultFileStream << entry << endl;
        }
    }

    cout << "Join process completed" << endl;
    resultFileStream.close();
}
