#include <gtest/gtest.h>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <string>
#include <vector>

#define main lab12_2B_main
#include "lab12_2B.cpp"
#undef main

namespace {

Student makeStudent(const char* surname, int course, Speciality spec,
                    int physics, int math, int thirdGrade) {
    Student s{};
    std::strncpy(s.surname, surname, sizeof(s.surname) - 1);
    s.course = course;
    s.speciality = spec;
    s.physics = physics;
    s.math = math;
    setThirdGrade(s, thirdGrade);
    return s;
}

void writeStudentsToFile(const std::string& path, const std::vector<Student>& students) {
    std::ofstream f(path, std::ios::binary);
    for (const auto& s : students) {
        f.write(reinterpret_cast<const char*>(&s), sizeof(Student));
    }
}

TEST(Lab12_2B_Helpers, SpecialityName) {
    EXPECT_STREQ(specialityName(COMPUTER_SCIENCE), "Комп'ютерні науки");
    EXPECT_STREQ(specialityName(INFORMATICS), "Інформатика");
    EXPECT_STREQ(specialityName(MATH_ECONOMICS), "Математика та економіка");
    EXPECT_STREQ(specialityName(PHYSICS_INFORMATICS), "Фізика та інформатика");
    EXPECT_STREQ(specialityName(LABOR_TRAINING), "Трудове навчання");
}

TEST(Lab12_2B_Helpers, ThirdGradeUnionAccess) {
    Student cs = makeStudent("Ivanov", 2, COMPUTER_SCIENCE, 5, 5, 4);
    EXPECT_EQ(getThirdGrade(cs), 4);
    EXPECT_EQ(cs.third.programming, 4);

    Student inf = makeStudent("Petrov", 1, INFORMATICS, 4, 4, 5);
    EXPECT_EQ(getThirdGrade(inf), 5);
    EXPECT_EQ(inf.third.numericalMethods, 5);

    Student ped = makeStudent("Sidorov", 3, LABOR_TRAINING, 3, 4, 5);
    EXPECT_EQ(getThirdGrade(ped), 5);
    EXPECT_EQ(ped.third.pedagogy, 5);
}

TEST(Lab12_2B_Helpers, HasNoThrees) {
    EXPECT_TRUE(hasNoThrees(makeStudent("A", 1, COMPUTER_SCIENCE, 4, 4, 4)));
    EXPECT_TRUE(hasNoThrees(makeStudent("B", 1, COMPUTER_SCIENCE, 5, 5, 5)));
    EXPECT_FALSE(hasNoThrees(makeStudent("C", 1, COMPUTER_SCIENCE, 3, 5, 5)));
    EXPECT_FALSE(hasNoThrees(makeStudent("D", 1, INFORMATICS, 5, 3, 5)));
    EXPECT_FALSE(hasNoThrees(makeStudent("E", 1, MATH_ECONOMICS, 5, 5, 2)));
}

TEST(Lab12_2B_FileQueries, CountPhysicsFive) {
    const std::string file = "test_12_2B_students.bin";
    writeStudentsToFile(file, {
        makeStudent("Ivanenko", 1, COMPUTER_SCIENCE, 5, 4, 5),
        makeStudent("Petrenko", 2, INFORMATICS, 4, 5, 4),
        makeStudent("Kovalenko", 3, MATH_ECONOMICS, 5, 3, 4),
    });

    EXPECT_EQ(countPhysicsFive(file), 2);
    EXPECT_EQ(countPhysicsFive("nonexistent_12_2B.bin"), -1);

    std::remove(file.c_str());
}

TEST(Lab12_2B_FileQueries, PrintSurnamesWithoutThrees) {
    const std::string file = "test_12_2B_threes.bin";
    writeStudentsToFile(file, {
        makeStudent("Ivanenko", 1, COMPUTER_SCIENCE, 5, 4, 5),
        makeStudent("Petrenko", 2, INFORMATICS, 3, 5, 4),
        makeStudent("Shevchenko", 3, LABOR_TRAINING, 4, 4, 4),
    });

    testing::internal::CaptureStdout();
    bool ok = printSurnamesWithoutThrees(file);
    std::string output = testing::internal::GetCapturedStdout();

    EXPECT_TRUE(ok);
    EXPECT_EQ(output, "Ivanenko\nShevchenko\n");
    EXPECT_FALSE(printSurnamesWithoutThrees("nonexistent_12_2B.bin"));

    std::remove(file.c_str());
}

TEST(Lab12_2B_FileQueries, PrintSurnamesWithoutThreesNoneFound) {
    const std::string file = "test_12_2B_none.bin";
    writeStudentsToFile(file, {
        makeStudent("Petrenko", 2, INFORMATICS, 3, 5, 4),
    });

    testing::internal::CaptureStdout();
    bool ok = printSurnamesWithoutThrees(file);
    std::string output = testing::internal::GetCapturedStdout();

    EXPECT_TRUE(ok);
    EXPECT_EQ(output, "Таких студентів немає\n");

    std::remove(file.c_str());
}

} // namespace
