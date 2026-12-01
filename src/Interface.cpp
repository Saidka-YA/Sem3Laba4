#include "../headers/Interface.h"
#include "../headers/Banker.h"
#include "../headers/Synchronization.h"
#include "../headers/Tasks.h"

#include <chrono>
#include <iostream>
#include <vector>

using namespace std;

namespace
{
void schoolTask()
{
    int count;
    cout << "Количество школьников: ";
    cin >> count;
    if (count < 0)
        return;
    vector<Student> students(count);
    cout << "Для каждого школьника введите ФИО, возраст, номер школы, "
         << "число экзаменов, затем название предмета и балл:\n";
    for (Student& student : students)
    {
        cin >> ws;
        getline(cin, student.name);
        int examCount;
        cin >> student.age >> student.school >> examCount;
        if (examCount < 0)
            return;
        student.exams.resize(examCount);
        for (ExamResult& exam : student.exams)
            cin >> exam.subject >> exam.score;
    }
    int threadCount;
    cout << "Количество потоков: ";
    cin >> threadCount;
    if (threadCount < 1)
    {
        cout << "Количество потоков должно быть положительным.\n";
        return;
    }
    auto start = chrono::steady_clock::now();
    vector<SchoolResult> sequential = FindTopSchools(students);
    auto sequentialTime = chrono::duration_cast<chrono::microseconds>(chrono::steady_clock::now() - start).count();
    start = chrono::steady_clock::now();
    vector<SchoolResult> parallel = FindTopSchoolsParallel(students, threadCount);
    auto parallelTime = chrono::duration_cast<chrono::microseconds>(chrono::steady_clock::now() - start).count();
    cout << "Последовательно: " << sequentialTime << " мкс\n"
         << "Параллельно: " << parallelTime << " мкс\n"
         << "Топ-3 школы (школа — число учеников со 100 баллами):\n";
    for (const SchoolResult& result : parallel)
        cout << result.school << " — " << result.students << '\n';
    if (sequential.size() != parallel.size())
        cout << "Ошибка сравнения результатов.\n";
    else
        for (size_t i = 0; i < sequential.size(); i++)
            if (sequential[i].school != parallel[i].school || sequential[i].students != parallel[i].students)
            {
                cout << "Ошибка сравнения результатов.\n";
                break;
            }
}

void bankerTask()
{
    int processes, resources;
    cout << "Количество процессов и типов ресурсов: ";
    cin >> processes >> resources;
    if (processes < 0 || resources < 1)
        return;
    vector<int> available(resources);
    vector<vector<int>> allocation(processes, vector<int>(resources));
    vector<vector<int>> maximum(processes, vector<int>(resources));
    cout << "Доступные ресурсы: ";
    for (int& value : available)
        cin >> value;
    cout << "Матрица выделения:\n";
    for (auto& row : allocation)
        for (int& value : row)
            cin >> value;
    cout << "Матрица максимальной потребности:\n";
    for (auto& row : maximum)
        for (int& value : row)
            cin >> value;
    vector<int> order;
    if (!IsSafeState(available, allocation, maximum, order))
    {
        cout << "Безопасной последовательности нет.\n";
        return;
    }
    cout << "Безопасная последовательность: ";
    for (size_t i = 0; i < order.size(); i++)
        cout << (i ? " -> " : "") << 'P' << order[i];
    cout << '\n';
}
}

int RunInterface()
{
    cout << "Лабораторная работа №4\n"
         << "1 — сравнение примитивов синхронизации\n"
         << "2 — вариант 22: топ-3 школы\n"
         << "3 — алгоритм банкира (вариант 1)\n"
         << "Выберите задание: ";
    int task;
    if (!(cin >> task))
        return 1;
    if (task == 1)
    {
        int threads, rounds;
        cout << "Количество потоков и символов на поток: ";
        cin >> threads >> rounds;
        if (threads < 1 || rounds < 1)
            return 1;
        RunSynchronizationRace(threads, rounds);
    }
    else if (task == 2)
        schoolTask();
    else if (task == 3)
        bankerTask();
    else
    {
        cerr << "Неизвестное задание.\n";
        return 1;
    }
    return cin ? 0 : 1;
}
