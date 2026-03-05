#include "PartJoin.h"
#include <iostream>
#include <fstream>
#include <chrono>

using namespace std;
using namespace chrono; // 시간 측정용 namespace


// 현재 메인에서는 2.(최종) 데이터 병렬처리까지 진행, 추가적으로 이 코드 작성하면 UnorderMap hash 처리까지 해놨음
// 최적화마다 이거 다 새로 파는거 귀찮아서 못하겠음 ㅠㅠ.. 오류 터지면 말해주셈 0번이랑 1번
int main() {
    // 각 part와 PartSupp에 대해 vector 선언
    vector<Part> parts;
    vector<PartSupp> partSupps;

    // 벡터 사이즈를 예약하여 성능 최적화
    parts.reserve(partSize);
    partSupps.reserve(partSuppSize);

    // Buffer Size와 Threads, Hash size를 출력하여 최적화할 수 있는 값을 찾음
    cout << "=== Execution Settings ===" << endl;
    cout << "Buffer Size: " << bufferSize << endl;
    cout << "Number of Threads: " << threadCount << endl;
    cout << "Hash Size: " << hashSize << endl;
    cout << "==========================" << endl;

    parallelReadFiles(parts, partSupps); // 병렬 파일 읽기

    cout << "Start Blocked Nested Loop Join.." << endl;

    // 시작 시간과 종료 시간을 계산, BNLJ를 실행한 시간을 확인
    auto start = high_resolution_clock::now();
    parallelBlockNestedLoopJoin(parts, partSupps, threadCount); 
    auto end = high_resolution_clock::now();

    // 조인 완료 후 메모리 사용량 확인
    auto memoryAfterJoin = getMemoryUsage();
    cout << "Memory usage after join: " << memoryAfterJoin.first << " KB (Current), "
         << memoryAfterJoin.second << " KB (Peak)" << endl;

    // 소요된 시간을 계산
    duration<double, milli> duration = end - start;
    cout << "Function execution time: " << duration.count() << " ms" << endl;

    return 0;
}

/*
// 기존에 사용하던 main은 여기에 저장. (0. 최적화 전)
int main() {
    ifstream partFileStream(partFile);
    ifstream partSuppFileStream(partSuppFile);

    cout << "process" << endl;

    vector<Part> parts;
    parts.reserve(partSize); // 벡터의 용량을 partSize로 예약 (성능 최적화)
    vector<PartSupp> partSupps;
    partSupps.reserve(partSuppSize); // 벡터의 용량을 partSuppSize로 예약

    cout << "=== Execution Settings ===" << endl;
    cout << "Buffer Size: " << bufferSize << endl;
    cout << "Number of Threads: " << threadCount << endl;
    cout << "==========================" << endl;

    cout << "Struct array declaration" << endl;

    // part.tbl과 partsupp.tbl 데이터를 읽어 벡터에 저장
    readPart(partFileStream, parts); // Part 데이터 읽기
    readPartSupp(partSuppFileStream, partSupps); // PartSupp 데이터 읽기

    cout << "Start Blocked Nested Loop Join.. " << endl;

     // Blocked Nested Loop Join 시작 전 시간 측정 시작
    auto start = high_resolution_clock::now();
    blockNestedLoopJoin(parts, partSupps); // BlockNestedLoopJoin 실행
    auto end = high_resolution_clock::now();

    // 조인 완료 후 메모리 사용량 확인
    auto memoryAfterJoin = getMemoryUsage();
    cout << "Memory usage after join: " << memoryAfterJoin.first << " KB (Current), "
         << memoryAfterJoin.second << " KB (Peak)" << endl;

    duration<double, milli> duration = end - start;

    cout << "function execution time: " << duration.count() << " ms" << endl;

    // 파일 스트림 닫기
    partFileStream.close();
    partSuppFileStream.close();

    return 0;
}
*/

/* 1번 파일 입출력 최적화 후 main(1. 파일 입출력 최적화 후)
int main() {
    vector<Part> parts;
    vector<PartSupp> partSupps;
    parts.reserve(partSize);
    partSupps.reserve(partSuppSize);

    cout << "=== Execution Settings ===" << endl;
    cout << "Buffer Size: " << bufferSize << endl;
    cout << "Number of Threads: " << threadCount << endl;
    cout << "==========================" << endl;

    cout << "Reading files in parallel..." << endl;
    parallelReadFiles(parts, partSupps); // 병렬로 파일 읽기

    cout << "Start Blocked Nested Loop Join.." << endl;

    auto start = high_resolution_clock::now();
    blockNestedLoopJoin(parts, partSupps);
    auto end = high_resolution_clock::now();

    // 조인 완료 후 메모리 사용량 확인
    auto memoryAfterJoin = getMemoryUsage();
    cout << "Memory usage after join: " << memoryAfterJoin.first << " KB (Current), "
         << memoryAfterJoin.second << " KB (Peak)" << endl;

    duration<double, milli> duration = end - start;
    cout << "Function execution time: " << duration.count() << " ms" << endl;

    return 0;
}
*/