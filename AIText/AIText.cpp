#include <cstdio>

//정적 바인딩 
class BaseStatic {
public:
    // 일반 함수 (virtual 키워드 없음)
    void Print() {
        printf("[Static] BaseStatic의 Print() 호출 (껍데기 타입 기준)\n");
    }
};

class DerivedStatic : public BaseStatic {
public:
    void Print() {
        printf("[Static] DerivedStatic의 Print() 호출\n");
    }
};

//동적 바인딩
class BaseDynamic {
public:
    // 가상 함수 (virtual 키워드 있음)
    virtual void Print() {
        printf("[Dynamic] BaseDynamic의 Print() 호출\n");
    }
    
    virtual ~BaseDynamic() {} // 가상 소멸자
};

class DerivedDynamic : public BaseDynamic {
public:
    // 부모의 가상 함수 덮어쓰기 (override)
    void Print() override {
        printf("[Dynamic] DerivedDynamic의 Print() 호출 (실제 객체 기준)\n");
    }
};

//메인함수 
int main() 
{
    printf("--- 정적 바인딩 --- \n");
    DerivedStatic staticObj;
    BaseStatic* staticPtr = &staticObj;
    
    // 컴파일러가 staticPtr의 자료형(BaseStatic*)만 보고 미리 함수를 결정해버림
    staticPtr->Print(); 

    printf("\n--- 동적 바인딩 --- \n");
    DerivedDynamic dynamicObj;
    BaseDynamic* dynamicPtr = &dynamicObj;
    
    // virtual 덕분에 껍데기를 무시하고 실제 만들어진 객체(DerivedDynamic)의 함수를 찾아감
    dynamicPtr->Print(); 

    return 0;
}