#ifndef PART_JOIN_H
#define PART_JOIN_H

#include <string>
#include <vector>
#include <map>
#include <fstream>

using namespace std;

// 전역 변수로 사용할 벡터 joinBuffer 선언
// 이 벡터는 조인 결과를 임시로 저장하는 버퍼 역할을 수행
extern vector<string> joinBuffer;

// 각각의 파일 경로를 나타냄. partFile은 파트 데이터를, partSuppFile은 파트 공급 데이터를 저장한 파일의 경로
constexpr const char* partFile = "./tbl/part.tbl";
constexpr const char* partSuppFile = "./tbl/partsupp.tbl";

// 데이터 크기와 버퍼 크기를 정의
constexpr int partSize = 200000; // 파트 데이터의 최대 크기
constexpr int partSuppSize = 800000; // 파트 공급 데이터의 최대 크기
constexpr int bufferSize = 200000; // 조인 결과를 저장하는 임시 버퍼의 크기
constexpr int threadCount = 4; // 사용할 병렬 스레드 크기
constexpr int hashSize = 63; // 해시 크기

// 파트 데이터를 나타내는 구조체
struct Part {
    string partkey; // 파트의 키값
    string content; // 파트 데이터 전체를 저장
};

// 파트 공급 데이터를 나타내는 구조체
struct PartSupp {
    string partkey; // 파트의 키값 (Part와 조인할 때 사용하는 공통 키)
    string content; // 파트 공급 데이터 전체를 저장
};

struct PartAndPartSupp {
    string partContent;        // Part 데이터
    string partSuppContent;    // PartSupp 데이터

    string toString() const {  // 문자열로 변환
        return partContent + "|" + partSuppContent;
    }
};

// 교수님 제안, 제네릭 테이블을 만들어서 관리(일단은 만들어놨음)
template <typename T>
struct GenericPart {
    string partkey;   // 파트 키
    T content;    // 데이터 콘텐츠
};

// 기존에 있던 코드들(0, 1, 2)
void blockNestedLoopJoin(const vector<Part>& parts, const vector<PartSupp>& partSupps);
void readPart(ifstream& file, vector<Part>& parts);
void readPartSupp(ifstream& file, vector<PartSupp>& partSupps);
void parallelReadFiles(vector<Part>& parts, vector<PartSupp>& partSupps);
void parallelBlockNestedLoopJoin(const vector<Part>& parts, const vector<PartSupp>& partSupps, int threadCount);
pair<size_t, size_t> getMemoryUsage();

#endif
