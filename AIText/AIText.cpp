#include <cstdio>

int main() {
    // 1. 이중 for문: 루프 안의 루프 (예: 3x3 그리드 출력)
    printf("--- [1] 이중 for문 (3x3 좌표) ---\n");
    for (int i = 1; i <= 3; i++) {           // 외부 루프 (행)
        for (int j = 1; j <= 3; j++) {       // 내부 루프 (열)
            printf("(%d, %d) ", i, j);
        }
        printf("\n"); // 내부 루프가 한 번 끝날 때마다 줄바꿈
    }

    // 2. do-while문: 조건과 무관하게 무조건 1회 실행
    printf("\n--- [2] do-while문 ---\n");
    int n = 5;
    
    do {
        // 조건(count < 5)이 처음부터 거짓이지만, 코드가 먼저 실행되므로 1회 출력됨
        printf("do-while: n=%d\n", n);
        ++n;
    } while (n < 5); // 실행 후 조건을 검사하여 반복 여부 결정

    return 0;
}