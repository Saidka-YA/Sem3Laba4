#include "../headers/Tasks.h"

#include <algorithm>
#include <map>
#include <thread>

namespace
{
std::vector<SchoolResult> topThree(const std::map<int, int>& counts)
{
    std::vector<SchoolResult> result;
    for (const auto& entry : counts)
        result.push_back({entry.first, entry.second});
    std::sort(result.begin(), result.end(), [](const SchoolResult& first, const SchoolResult& second) {
        if (first.students != second.students)
            return first.students > second.students;
        return first.school < second.school;
    });
    if (result.size() > 3)
        result.resize(3);
    return result;
}

bool hasHundred(const Student& student)
{
    for (const ExamResult& exam : student.exams)
        if (exam.score == 100)
            return true;
    return false;
}
}

std::vector<SchoolResult> FindTopSchools(const std::vector<Student>& students)
{
    std::map<int, int> counts;
    for (const Student& student : students)
        if (hasHundred(student))
            counts[student.school]++;
    return topThree(counts);
}

std::vector<SchoolResult> FindTopSchoolsParallel(const std::vector<Student>& students, int threadCount)
{
    if (threadCount < 1)
        return {};
    std::vector<std::map<int, int>> counts(threadCount);
    std::vector<std::thread> threads;
    size_t block = (students.size() + threadCount - 1) / threadCount;
    for (int i = 0; i < threadCount; i++)
        threads.emplace_back([&, i]() {
            size_t begin = static_cast<size_t>(i) * block;
            size_t end = std::min(students.size(), begin + block);
            for (size_t j = begin; j < end; j++)
                if (hasHundred(students[j]))
                    counts[i][students[j].school]++;
        });
    for (std::thread& thread : threads)
        thread.join();
    std::map<int, int> total;
    for (const auto& part : counts)
        for (const auto& entry : part)
            total[entry.first] += entry.second;
    return topThree(total);
}
