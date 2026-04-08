#define _CRT_SECURE_NO_WARNINGS

#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <string>

using namespace std; // std:: 생략을 위해 사용

// ==========================================
// 1. 최상위 부모 클래스 (Character)
// ==========================================
class Character {
protected:
    string name;
    int level;
    int hp, maxHp;
    int mp, maxMp;
    int atk, def;

public:
    Character(string n, int lv, int h, int m, int a, int d)
        : name(n), level(lv), hp(h), maxHp(h), mp(m), maxMp(m), atk(a), def(d) {}

    string getName() const { return name; }
    int getLevel() const { return level; }
    bool isAlive() const { return hp > 0; }

    // 피해 입기
    void takeDamage(int dmg) {
        int actualDmg = dmg - def;
        if (actualDmg < 1) actualDmg = 1; // 최소 데미지 1 보장
        
        hp -= actualDmg;
        if (hp < 0) hp = 0;
        
        printf("%s(은)는 %d의 피해를 입었다! (남은 HP: %d/%d)\n", name.c_str(), actualDmg, hp, maxHp);
    }

    // 체력 회복
    void heal(int amount) {
        hp += amount;
        if (hp > maxHp) hp = maxHp;
        printf("%s(은)는 체력을 %d 회복했다! (현재 HP: %d/%d)\n", name.c_str(), amount, hp, maxHp);
    }

    // 마나 사용 (성공하면 true, 부족하면 false 반환)
    bool useMp(int cost) {
        if (mp >= cost) {
            mp -= cost;
            return true;
        }
        return false;
    }

    virtual void printStatus() const {
        printf("[%s Lv.%d] HP: %d/%d | MP: %d/%d | ATK: %d | DEF: %d\n",
               name.c_str(), level, hp, maxHp, mp, maxMp, atk, def);
    }
};

// ==========================================
// 2. 플레이어 클래스 (Character 상속)
// ==========================================
class Player : public Character {
private:
    int exp;
    int maxExp;

public:
    // 생성자에서 부모(Character) 생성자 호출
    Player(string n) : Character(n, 1, 100, 50, 15, 5), exp(0), maxExp(100) {}

    int getNormalAttack() const { return atk; }
    int getSmashAttack() const { return atk * 2; } // 강타는 공격력 2배

    // 경험치 획득 및 레벨업 처리
    void gainExp(int amount) {
        exp += amount;
        printf("\n경험치를 %d 획득했습니다! (현재 EXP: %d / %d)\n", amount, exp, maxExp);
        
        if (exp >= maxExp) {
            levelUp();
        }
    }

    void levelUp() {
        level++;
        exp -= maxExp;
        maxExp = (int)(maxExp * 1.5); // 다음 레벨업 요구치 증가
        
        // 스탯 상승
        maxHp += 20; maxMp += 10; atk += 5; def += 2;
        hp = maxHp; mp = maxMp; // 레벨업 시 풀피 회복
        
        printf("\n*** 레벨업! Lv.%d 가 되었습니다! 스탯 상승 및 체력이 모두 회복됩니다! ***\n", level);
    }

    int chooseAction() {
        int action = 0;
        printf("\n[내 턴] 행동을 선택하세요.\n");
        printf("1) 일반공격  2) 강타(MP 10)  3) 힐(MP 15) : ");
        scanf("%d", &action);
        return action;
    }
};

// ==========================================
// 3. 몬스터 클래스 (Character 상속)
// ==========================================
class Monster : public Character {
public:
    Monster(string n, int lv, int h, int a, int d)
        : Character(n, lv, h, 0, a, d) {} // 몬스터는 MP를 안 쓴다고 가정

    int getAttack() const { return atk; }
};

// ==========================================
// 4. 전투 관리 클래스 (사진 우측 코드 구현)
// ==========================================
class Battle {
public:
    static bool fight(Player& player, Monster& monster) {
        printf("\n========================================\n");
        printf("앗! 야생의 %s(Lv.%d)이(가) 나타났다!\n", monster.getName().c_str(), monster.getLevel());
        printf("========================================\n");

        while (player.isAlive() && monster.isAlive()) {
            printf("\n--- 현재 상태 ---\n");
            player.printStatus();
            monster.printStatus();

            int action = player.chooseAction();
            int dmg = 0;

            // 플레이어 턴 (switch 구문)
            switch (action) {
                case 1:
                    dmg = player.getNormalAttack();
                    printf("\n▶ %s의 일반 공격!\n", player.getName().c_str());
                    monster.takeDamage(dmg);
                    break;
                case 2:
                    if (player.useMp(10)) {
                        dmg = player.getSmashAttack();
                        printf("\n▶ %s의 강타!!\n", player.getName().c_str());
                        monster.takeDamage(dmg);
                    } else {
                        printf("\n▶ MP가 부족합니다! 일반 공격으로 전환.\n");
                        dmg = player.getNormalAttack();
                        monster.takeDamage(dmg);
                    }
                    break;
                case 3:
                    if (player.useMp(15)) {
                        printf("\n▶ %s이(가) 힐을 시전했다!\n", player.getName().c_str());
                        player.heal(30);
                    } else {
                        printf("\n▶ MP가 부족합니다! 턴을 날렸습니다.\n");
                    }
                    break;
                default:
                    printf("\n▶ 잘못된 입력! 턴을 날렸습니다.\n");
                    break;
            }

            // 몬스터 처치 확인
            if (!monster.isAlive()) {
                printf("\n%s을(를) 물리쳤다!\n", monster.getName().c_str());
                return true; // 승리
            }

            // 몬스터 턴
            printf("\n▶ %s의 공격!\n", monster.getName().c_str());
            player.takeDamage(monster.getAttack());

            if (!player.isAlive()) {
                printf("\n눈앞이 깜깜해졌다...\n");
                return false; // 패배
            }
        }
        return false;
    }
};

// ==========================================
// 5. 메인 함수 (게임 루프)
// ==========================================
int main() {
    //랜덤 seed를 생성하는 존재 
    srand((unsigned int)time(NULL)); // 랜덤 시드 설정
    
    // 윈도우 한글 깨짐 방지 (필요 시 주석 해제)
    // system("chcp 65001 > nul"); 

    printf("용사의 이름을 입력하세요: ");
    char nameInput[50];
    scanf("%s", nameInput);
    
    Player player(nameInput); // 객체 생성

    while (true) {
        printf("\n========== 마을 ==========\n");
        printf("1) 사냥터로 간다\n");
        printf("2) 내 상태 확인\n");
        printf("9) 게임 종료\n");
        printf("선택: ");
        
        int choice = 0;
        scanf("%d", &choice);

        if (choice == 1) {
            int r = rand() % 4; // 0 ~ 3 랜덤
            int pLv = player.getLevel();
            Monster* m = nullptr; // 동적 할당을 위한 포인터

            // 플레이어 레벨에 비례하여 몬스터 스탯 생성
            if (r == 0) m = new Monster("슬라임", pLv, 30+pLv*5, 5+pLv*2, 2);
            else if (r == 1) m = new Monster("고블린", pLv, 45+pLv*8, 8+pLv*2, 3);
            else if (r == 2) m = new Monster("늑대", pLv+1, 60+pLv*10, 12+pLv*3, 4);
            else m = new Monster("오크전사", pLv+2, 100+pLv*12, 18+pLv*4, 8);

            bool win = Battle::fight(player, *m); // 참조자로 넘김
            
            if (win) {
                player.gainExp(20 + m->getLevel() * 15);
            } else {
                printf("\n--- GAME OVER ---\n");
                delete m; 
                break; // 사망 시 게임 루프 종료
            }
            
            delete m; // 전투가 끝나면 생성한 몬스터 메모리 해제
        } 
        else if (choice == 2) {
            printf("\n");
            player.printStatus();
        } 
        else if (choice == 9) {
            printf("게임을 종료합니다.\n");
            break; // while 루프 탈출
        } 
        else {
            printf("잘못된 입력입니다.\n");
        }
    }

    return 0;
}