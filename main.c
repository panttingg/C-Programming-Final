
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_SUBJECTS 100
#define FILE_NAME "grades.dat"

// 과목 구조체
typedef struct
{
    char name[100];
    int year;
    int semester;
    int credit;
    char grade[4];
} Subject;

// 전체 데이터
Subject subjects[MAX_SUBJECTS];
int subjectCount = 0;

double scholarshipGPA = 3.5;
double targetGPA = 4.0;

// 성적 종류 및 평점
const char* gradeNames[] = {
    "A+", "A", "B+", "B", "C+", "C",
    "D+", "D", "F", "S", "U"
};

const double gradePoints[] = {
    4.5, 4.0, 3.5, 3.0, 2.5, 2.0,
    1.5, 1.0, 0.0, -1.0, -1.0
};

// 문자열 입력
void inputLine(const char* message, char* buffer, int size)
{
    while (1)
    {
        printf("%s", message);

        if (fgets(buffer, size, stdin) == NULL)
        {
            exit(0);
        }

        if (strchr(buffer, '\n') == NULL)
        {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF)
            {
            }

            printf("입력 내용이 너무 깁니다.\n");
            continue;
        }

        buffer[strcspn(buffer, "\r\n")] = '\0';

        if (strlen(buffer) > 0)
            return;

        printf("내용을 입력해주세요.\n");
    }
}

// 정수 입력 및 오류 검사
int inputInt(const char* message, int min, int max)
{
    char buffer[100];
    char* end;
    long value;

    while (1)
    {
        inputLine(message, buffer, sizeof(buffer));

        value = strtol(buffer, &end, 10);

        if (end != buffer && *end == '\0' &&
            value >= min && value <= max)
        {
            return (int)value;
        }

        printf("%d~%d 사이의 숫자를 입력하세요.\n", min, max);
    }
}

// 실수 입력
double inputDouble(const char* message, double min, double max)
{
    char buffer[100];
    char* end;
    double value;

    while (1)
    {
        inputLine(message, buffer, sizeof(buffer));

        value = strtod(buffer, &end);

        if (end != buffer && *end == '\0' &&
            isfinite(value) &&
            value >= min && value <= max)
        {
            return value;
        }

        printf("%.1f~%.1f 사이의 값을 입력하세요.\n",
            min, max);
    }
}

// 성적을 평점으로 변환
double gradeToPoint(const char* grade)
{
    for (int i = 0; i < 11; i++)
    {
        if (strcmp(grade, gradeNames[i]) == 0)
            return gradePoints[i];
    }

    return -2.0;
}

// 성적 입력
void inputGrade(char grade[])
{
    char buffer[100];

    while (1)
    {
        inputLine("성적 (A+~F, S, U) : ",
            buffer, sizeof(buffer));

        for (int i = 0; buffer[i] != '\0'; i++)
        {
            buffer[i] = (char)toupper(
                (unsigned char)buffer[i]);
        }

        if (gradeToPoint(buffer) != -2.0)
        {
            strcpy(grade, buffer);
            return;
        }

        printf("올바른 성적을 입력하세요.\n");
    }
}

// 데이터 저장
void saveData(void)
{
    FILE* fp = fopen(FILE_NAME, "wb");

    if (fp == NULL)
    {
        printf("파일 저장에 실패했습니다.\n");
        return;
    }

    int success =
        fwrite(&subjectCount, sizeof(int), 1, fp) == 1 &&
        fwrite(subjects, sizeof(Subject),
            subjectCount, fp) == (size_t)subjectCount &&
        fwrite(&scholarshipGPA, sizeof(double), 1, fp) == 1 &&
        fwrite(&targetGPA, sizeof(double), 1, fp) == 1;

    if (fclose(fp) != 0)
        success = 0;

    if (!success)
        printf("데이터 저장 중 오류가 발생했습니다.\n");
}

// 데이터 불러오기
void loadData(void)
{
    FILE* fp = fopen(FILE_NAME, "rb");

    if (fp == NULL)
        return;

    int success =
        fread(&subjectCount, sizeof(int), 1, fp) == 1 &&
        subjectCount >= 0 &&
        subjectCount <= MAX_SUBJECTS &&
        fread(subjects, sizeof(Subject),
            subjectCount, fp) == (size_t)subjectCount &&
        fread(&scholarshipGPA, sizeof(double), 1, fp) == 1 &&
        fread(&targetGPA, sizeof(double), 1, fp) == 1;

    fclose(fp);

    if (!success)
    {
        subjectCount = 0;
        scholarshipGPA = 3.5;
        targetGPA = 4.0;

        printf("저장 파일을 읽을 수 없습니다.\n");
        return;
    }

    printf("저장된 과목 %d개를 불러왔습니다.\n",
        subjectCount);
}

// 과목 정보 입력
Subject inputSubject(void)
{
    Subject s = { 0 };

    inputLine("과목명 : ", s.name, sizeof(s.name));

    s.year = inputInt("학년 (1~4) : ", 1, 4);
    s.semester = inputInt("학기 (1~2) : ", 1, 2);
    s.credit = inputInt("과목 학점 (1~6) : ", 1, 6);

    inputGrade(s.grade);

    return s;
}

// 과목 등록
void addSubject(void)
{
    printf("\n========== 과목 등록 ==========\n");

    if (subjectCount >= MAX_SUBJECTS)
    {
        printf("최대 등록 가능 과목 수를 초과했습니다.\n");
        return;
    }

    subjects[subjectCount] = inputSubject();
    subjectCount++;

    saveData();

    printf("과목 등록 완료!\n");
}

// 과목이 선택한 학기에 해당하는지 확인
int matchesSemester(int index, int year, int semester)
{
    return year == 0 ||
        (subjects[index].year == year &&
            subjects[index].semester == semester);
}

// 취득학점 계산
int getTotalCredits(int year, int semester)
{
    int total = 0;

    for (int i = 0; i < subjectCount; i++)
    {
        if (!matchesSemester(i, year, semester))
            continue;

        if (strcmp(subjects[i].grade, "F") != 0 &&
            strcmp(subjects[i].grade, "U") != 0)
        {
            total += subjects[i].credit;
        }
    }

    return total;
}

// 평균 평점 계산
double calculateGPA(int year, int semester)
{
    double totalPoints = 0.0;
    int totalCredits = 0;

    for (int i = 0; i < subjectCount; i++)
    {
        if (!matchesSemester(i, year, semester))
            continue;

        double point = gradeToPoint(subjects[i].grade);

        // S/U 과목은 평균 평점에서 제외
        if (point < 0)
            continue;

        totalPoints += point * subjects[i].credit;
        totalCredits += subjects[i].credit;
    }

    if (totalCredits == 0)
        return -1.0;

    return totalPoints / totalCredits;
}

// 과목 목록 출력
void printSubjects(int year, int semester)
{
    int count = 0;

    printf("\n========== 성적 목록 ==========\n");

    for (int i = 0; i < subjectCount; i++)
    {
        if (!matchesSemester(i, year, semester))
            continue;

        printf("[%d] %s | %d학년 %d학기 | %d학점 | %s\n",
            i + 1,
            subjects[i].name,
            subjects[i].year,
            subjects[i].semester,
            subjects[i].credit,
            subjects[i].grade);

        count++;
    }

    if (count == 0)
    {
        printf("등록된 과목이 없습니다.\n");
        return;
    }

    printf("--------------------------------------\n");
    printf("등록 과목 : %d개\n", count);
    printf("취득학점 : %d학점\n",
        getTotalCredits(year, semester));

    double gpa = calculateGPA(year, semester);

    if (gpa >= 0)
        printf("평균 평점 : %.2f / 4.50\n", gpa);
    else
        printf("평균 평점 : 계산 불가\n");
}

// 조회할 학기 선택
void selectSemester(int* year, int* semester)
{
    *year = inputInt(
        "학년 선택 (0: 전체, 1~4: 학년) : ", 0, 4);

    if (*year == 0)
        *semester = 0;
    else
        *semester = inputInt("학기 (1~2) : ", 1, 2);
}

// 성적 조회
void viewSubjects(void)
{
    int year, semester;

    printf("\n========== 성적 조회 ==========\n");

    selectSemester(&year, &semester);
    printSubjects(year, semester);
}

// 성적 수정
void editSubject(void)
{
    if (subjectCount == 0)
    {
        printf("수정할 과목이 없습니다.\n");
        return;
    }

    printSubjects(0, 0);

    int index = inputInt(
        "수정할 과목 번호 (0: 취소) : ",
        0, subjectCount);

    if (index == 0)
        return;

    printf("\n새로운 과목 정보를 입력하세요.\n");

    subjects[index - 1] = inputSubject();

    saveData();

    printf("과목 수정 완료!\n");
}

// 과목 삭제
void deleteSubject(void)
{
    if (subjectCount == 0)
    {
        printf("삭제할 과목이 없습니다.\n");
        return;
    }

    printSubjects(0, 0);

    int index = inputInt(
        "삭제할 과목 번호 (0: 취소) : ",
        0, subjectCount);

    if (index == 0)
        return;

    printf("삭제할 과목 : %s\n",
        subjects[index - 1].name);

    int confirm = inputInt(
        "정말 삭제하시겠습니까? (1: 예, 0: 아니오) : ",
        0, 1);

    if (confirm == 0)
        return;

    for (int i = index - 1; i < subjectCount - 1; i++)
    {
        subjects[i] = subjects[i + 1];
    }

    subjectCount--;

    saveData();

    printf("과목 삭제 완료!\n");
}

// 평균 학점 관리
void showGPA(void)
{
    int year, semester;

    printf("\n========== 평균 학점 계산 ==========\n");

    selectSemester(&year, &semester);

    double gpa = calculateGPA(year, semester);

    printf("취득학점 : %d학점\n",
        getTotalCredits(year, semester));

    if (gpa < 0)
    {
        printf("계산 가능한 성적이 없습니다.\n");
        return;
    }

    printf("평균 평점 : %.2f / 4.50\n", gpa);
}

// 장학금 관리
void checkScholarship(void)
{
    printf("\n========== 장학금 관리 ==========\n");

    printf("현재 장학금 기준 : %.2f\n",
        scholarshipGPA);

    printf("[1] 장학금 기준 충족 여부 확인\n");
    printf("[2] 장학금 기준 변경\n");
    printf("[0] 돌아가기\n");

    int choice = inputInt("메뉴 선택 : ", 0, 2);

    if (choice == 0)
        return;

    if (choice == 2)
    {
        scholarshipGPA = inputDouble(
            "새로운 장학금 기준 (0~4.5) : ",
            0, 4.5);

        saveData();

        printf("장학금 기준이 변경되었습니다.\n");
        return;
    }

    int year = inputInt("학년 (1~4) : ", 1, 4);
    int semester = inputInt("학기 (1~2) : ", 1, 2);

    double gpa = calculateGPA(year, semester);

    if (gpa < 0)
    {
        printf("계산 가능한 성적이 없습니다.\n");
        return;
    }

    printf("\n평균 평점 : %.2f\n", gpa);
    printf("장학금 기준 : %.2f\n", scholarshipGPA);

    if (gpa >= scholarshipGPA)
    {
        printf("[결과] 장학금 평점 기준 충족!\n");
        printf("기준 초과 평점 : %.2f\n",
            gpa - scholarshipGPA);
    }
    else
    {
        printf("[결과] 장학금 평점 기준 미충족\n");
        printf("부족한 평점 : %.2f\n",
            scholarshipGPA - gpa);
    }
}

// 목표 학점 관리
void manageTarget(void)
{
    printf("\n========== 목표 학점 관리 ==========\n");

    double gpa = calculateGPA(0, 0);

    printf("목표 평점 : %.2f / 4.50\n", targetGPA);

    if (gpa >= 0)
    {
        printf("현재 평점 : %.2f / 4.50\n", gpa);

        if (gpa >= targetGPA)
        {
            printf("[결과] 목표 달성!\n");
        }
        else
        {
            printf("목표까지 부족한 평점 : %.2f\n",
                targetGPA - gpa);
        }
    }
    else
    {
        printf("계산 가능한 성적이 없습니다.\n");
    }

    printf("\n[1] 목표 평점 변경\n");
    printf("[0] 돌아가기\n");

    int choice = inputInt("메뉴 선택 : ", 0, 1);

    if (choice == 1)
    {
        targetGPA = inputDouble(
            "새로운 목표 평점 (0~4.5) : ",
            0, 4.5);

        saveData();

        printf("목표 평점이 변경되었습니다.\n");
    }
}

// 메인 메뉴
void showMenu(void)
{
    double gpa = calculateGPA(0, 0);

    printf("\n========================================\n");
    printf("         대학생 학점 관리 시스템\n");
    printf("========================================\n");
    printf(" 등록 과목 : %d개\n", subjectCount);
    printf(" 취득학점 : %d학점\n", getTotalCredits(0, 0));

    if (gpa >= 0)
        printf(" 평균 평점 : %.2f / 4.50\n", gpa);
    else
        printf(" 평균 평점 : 계산 불가\n");

    printf("----------------------------------------\n");
    printf(" [1] 과목 등록\n");
    printf(" [2] 성적 조회\n");
    printf(" [3] 성적 수정\n");
    printf(" [4] 과목 삭제\n");
    printf(" [5] 평균 학점 계산\n");
    printf(" [6] 장학금 관리\n");
    printf(" [7] 목표 학점 관리\n");
    printf(" [0] 저장 및 종료\n");
    printf("========================================\n");
}

// 프로그램 시작
int main(void)
{
    loadData();

    while (1)
    {
        showMenu();

        int choice = inputInt("메뉴 선택 : ", 0, 7);

        switch (choice)
        {
        case 1:
            addSubject();
            break;

        case 2:
            viewSubjects();
            break;

        case 3:
            editSubject();
            break;

        case 4:
            deleteSubject();
            break;

        case 5:
            showGPA();
            break;

        case 6:
            checkScholarship();
            break;

        case 7:
            manageTarget();
            break;

        case 0:
            saveData();
            printf("\n프로그램을 종료합니다.\n");
            return 0;
        }
    }
}
