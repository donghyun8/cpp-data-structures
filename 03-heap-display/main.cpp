//2019323043 신동현

#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include <cmath>

using namespace std;

const int MAX_HEAP_SIZE = 200; // n은 최대 200
const int V[4][2] = { {-1, 0}, {1, 0}, {0, 1}, {0, -1} }; // 방향 벡터 (위, 아래, 오른쪽, 왼쪽) for H-tree..

// Rotated 형태 출력 함수
void printRotatedHeap(const vector<char>& heap, int index, int depth, int width)
{
    if (index >= heap.size()) return; // 힙의 끝에 도달하면 종료

    // 오른쪽 자식부터 출력 (뒤쪽부터 출력하므로, 오른쪽 자식부터 먼저 출력)
    printRotatedHeap(heap, 2 * index + 2, depth + 1, width);

    // 현재 노드를 depth만큼 공백을 두고 출력
    cout << string(width * depth, ' ') << heap[index] << endl;

    // 왼쪽 자식 출력
    printRotatedHeap(heap, 2 * index + 1, depth + 1, width);
}

// Unrotated 형태 출력 함수
void printUnRotatedHeap(const vector<char>& heap)
{
    int n = heap.size();
    if (n == 0) return; // 힙이 비어있으면 종료

    int maxDepth = log2(n) + 1; // 최대 깊이를 계산
    int width = (1 << (maxDepth - 1));  // 최대 너비 계산 (트리의 가장 밑 레벨의 노드 수)

    // 각 깊이별로 트리 출력
    for (int depth = 0; depth < maxDepth; ++depth)
    {
        int level_start = (1 << depth) - 1; // 현재 레벨의 시작 인덱스
        int level_end = min((1 << (depth + 1)) - 1, n); // 현재 레벨의 끝 인덱스
        int node_count = level_end - level_start;  // 현재 레벨에서 출력할 노드 수

        // 각 레벨에서 간격 계산
        int spacing = width / (1 << depth);  // 노드 간의 간격 계산 (각 레벨에서 간격을 조절)
        int offset = spacing / 2;  // 첫 번째 노드 앞에 출력할 공백 크기

        // 첫 번째 공백 출력 (현재 레벨에서 첫 노드 전 공백)
        cout << string(offset, ' ');

        // 현재 레벨의 노드들을 출력
        for (int i = level_start; i < level_end; ++i)
        {
            cout << heap[i]; // 현재 노드 출력
            if (i < level_end - 1) cout << string(spacing - 1, ' '); // 노드 간 간격을 출력
        }
        cout << endl;
    }
}

int main()
{
    vector<char> heap;  // 힙을 저장할 벡터
    string input;

    // 입력 루프
    while (cin >> input)
    {
        if (input[0] == 'e')
            break; // "e"가 입력되면 종료
        else if (input[0] == 'i')
        { // "i#"가 입력되면 힙에 삽입
            if (input.length() < 2)
            {
                cerr << "Error: Invalid input format for insertion." << endl;
                continue;
            }

            char val = input[1]; // 삽입할 값 (문자)
            if (heap.size() >= MAX_HEAP_SIZE)
            {
                cerr << "Error: Heap size exceeded the maximum limit of " << MAX_HEAP_SIZE << endl;
                continue;
            }
            heap.push_back(val); // 힙에 삽입
            push_heap(heap.begin(), heap.end()); // 힙 속성 유지
        }
        else if (input[0] == 'd')
        {
            // "d"가 입력되면 루트 노드를 삭제
            if (heap.empty())
            {
                cerr << "Error: Heap is empty. Cannot delete root." << endl;
                continue;
            }
            pop_heap(heap.begin(), heap.end()); // 루트 노드를 삭제
            heap.pop_back(); // 삭제된 값을 힙에서 제거
        }
        else
        {
            //잘못된 format input 오류 처리
            cerr << "Error: Invalid input format. Use 'i#', 'd', or 'e'." << endl;
        }
    }

    // 힙이 비어있다면 오류 처리
    if (heap.empty()) {
        cerr << "Error: No valid heap constructed." << endl;
        return 1;
    }

    // 힙 출력
    cout << "[Rotated form]" << endl;
    printRotatedHeap(heap, 0, 0, 4);  // 힙을 회전된 형태로 출력

    cout << "\n[Unrotated form]" << endl;
    printUnRotatedHeap(heap);  // 힙을 회전되지 않은 형태로 출력

    return 0;
}
