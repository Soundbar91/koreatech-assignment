#include "PartJoin.h"
#include <fstream>
#include <iostream>
#include <thread>

using namespace std;

// 최적화 1. 파일 입출력 병렬화(2에도 씀)
void readPart(ifstream& file, vector<Part>& parts) {
    string line;
    vector<string> lines; // 임시 저장을 위한 벡터
    lines.reserve(partSize); // 성능 최적화를 위해 예약

    cout << "Reading part.tbl" << endl;

    // 파일 데이터를 한 번에 읽고 임시 저장
    while (getline(file, line) && lines.size() < partSize) {
        lines.push_back(line);
    }

    // 읽어들인 데이터를 Part 구조체로 변환하고, parts 벡터에 저장
    for (const auto& line : lines) {
        Part part;
        part.partkey = line.substr(0, line.find('|')); // partkey 추출
        part.content = line; // content에 저장
        parts.push_back(part); 
    }

    cout << "Finished reading part.tbl." << endl;
}

// partsupp.tbl 데이터를 읽어 PartSupp 구조체로 변환하고 partSupps 벡터에 저장, 위와 동일
void readPartSupp(ifstream& file, vector<PartSupp>& partSupps) {
    string line;
    vector<string> lines; // 임시 저장을 위한 벡터
    lines.reserve(partSuppSize);

    cout << "Reading partsupp.tbl" << endl;

    while (getline(file, line) && lines.size() < partSuppSize) {
        lines.push_back(line);
    }

    for (const auto& line : lines) {
        PartSupp partSupp;
        partSupp.partkey = line.substr(0, line.find('|'));
        partSupp.content = line.substr(line.find('|') + 1);
        partSupps.push_back(partSupp);
    }

    cout << "Finished reading partsupp.tbl." << endl;
}

// 병렬로 파일 읽는 메소드 추가
void parallelReadFiles(vector<Part>& parts, vector<PartSupp>& partSupps) {
    ifstream partFileStream(partFile); // part.tbl 파일을 읽기 위한 입력 파일 스트림 생성
    ifstream partSuppFileStream(partSuppFile); // partsupp.tbl 파일을 읽기 위한 입력 파일 스트림 생성

    // 파일 읽기 작업을 병렬로 실행하기 위해 두 개의 스레드를 생성
    thread partThread(readPart, ref(partFileStream), ref(parts)); // part.tbl 데이터를 읽고 parts 벡터에 저장
    thread partSuppThread(readPartSupp, ref(partSuppFileStream), ref(partSupps)); // partsupp.tbl 데이터를 읽고 partSupps 벡터에 저장

    // 두 스레드가 작업을 완료할 때까지 기다림 (스레드 동기화)
    partThread.join();
    partSuppThread.join();

    // 파일 스트림 닫음
    partFileStream.close();
    partSuppFileStream.close();
}

/* 기존 코드 주석화(0. 최적화 전 그냥 굴러가던 코드)
// part.tbl 파일을 읽어 Part 구조체로 변환한 후 벡터에 저장
void readPart(ifstream& file, vector<Part>& parts) {
    string line;
    cout << "Reading part.tbl" << endl;

    // 파일에서 한 줄씩 읽어서 Part 구조체로 변환하고 벡터에 추가
    while (getline(file, line) && parts.size() < partSize) {
        Part part;
        part.partkey = line.substr(0, line.find('|')); // 첫 번째 구분자 '|' 앞의 문자열을 partkey로 저장
        part.content = line; // 전체 내용을 content에 저장
        parts.push_back(part); // 벡터에 Part 추가
    }

    cout << "Finished reading part.tbl." << endl;
}

// partsupp.tbl 파일을 읽어 PartSupp 구조체로 변환한 후 벡터에 저장
void readPartSupp(ifstream& file, vector<PartSupp>& partSupps) {
    string line;
    cout << "Reading partsupp.tbl" << endl;

    // 파일에서 한 줄씩 읽어서 PartSupp 구조체로 변환하고 벡터에 추가
    while (getline(file, line) && partSupps.size() < partSuppSize) {
        PartSupp partSupp;
        partSupp.partkey = line.substr(0, line.find('|')); // 첫 번째 구분자 '|' 앞의 문자열을 partkey로 저장
        partSupp.content = line.substr(line.find('|') + 1); // 구분자 뒤의 내용을 content에 저장
        partSupps.push_back(partSupp); // 벡터에 PartSupp 추가
    }

    cout << "Finished reading partsupp.tbl." << endl;
}
*/
