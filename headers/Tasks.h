#pragma once
#include <string>
#include <vector>

struct ExamResult
{
    std::string subject;
    int score;
};

struct Student
{
    std::string name;
    int age;
    int school;
    std::vector<ExamResult> exams;
};

struct SchoolResult
{
    int school;
    int students;
};

std::vector<SchoolResult> FindTopSchools(const std::vector<Student>& students);
std::vector<SchoolResult> FindTopSchoolsParallel(const std::vector<Student>& students, int threadCount);
