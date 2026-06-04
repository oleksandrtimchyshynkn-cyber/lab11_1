#include "pch.h"
#include "CppUnitTest.h"
#include <fstream>
#include <cstdio>

#include "../lab11_1/lab11_1.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std;

namespace UnitTestLab111
{
    TEST_CLASS(UnitTestLab111)
    {
    public:

        TEST_METHOD(TestProcessPositiveNumbers)
        {
            char inputFile[] = "test_in.dat";
            char outputFile[] = "test_out.dat";

            ofstream fout(inputFile, ios::binary);

            double a = -5.0;
            double b = 0.0;
            double c = 2.5;
            double d = 7.1;
            double e = -3.4;
            double f = 1.0;

            fout.write((char*)&a, sizeof(double));
            fout.write((char*)&b, sizeof(double));
            fout.write((char*)&c, sizeof(double));
            fout.write((char*)&d, sizeof(double));
            fout.write((char*)&e, sizeof(double));
            fout.write((char*)&f, sizeof(double));

            fout.close();

            Process(inputFile, outputFile);

            ifstream fin(outputFile, ios::binary);

            double r1, r2, r3;

            fin.read((char*)&r1, sizeof(double));
            fin.read((char*)&r2, sizeof(double));
            fin.read((char*)&r3, sizeof(double));

            fin.close();

            Assert::AreEqual(2.5, r1, 0.0001);
            Assert::AreEqual(7.1, r2, 0.0001);
            Assert::AreEqual(1.0, r3, 0.0001);

            remove(inputFile);
            remove(outputFile);
        }

        TEST_METHOD(TestProcessNoPositiveNumbers)
        {
            char inputFile[] = "test_in2.dat";
            char outputFile[] = "test_out2.dat";

            ofstream fout(inputFile, ios::binary);

            double a = -4.0;
            double b = 0.0;
            double c = -1.5;

            fout.write((char*)&a, sizeof(double));
            fout.write((char*)&b, sizeof(double));
            fout.write((char*)&c, sizeof(double));

            fout.close();

            Process(inputFile, outputFile);

            ifstream fin(outputFile, ios::binary);

            double x;
            bool hasData = fin.read((char*)&x, sizeof(double)).good();

            fin.close();

            Assert::IsFalse(hasData);

            remove(inputFile);
            remove(outputFile);
        }

        TEST_METHOD(TestProcessAllPositiveNumbers)
        {
            char inputFile[] = "test_in3.dat";
            char outputFile[] = "test_out3.dat";

            ofstream fout(inputFile, ios::binary);

            double a = 1.2;
            double b = 3.4;
            double c = 5.6;

            fout.write((char*)&a, sizeof(double));
            fout.write((char*)&b, sizeof(double));
            fout.write((char*)&c, sizeof(double));

            fout.close();

            Process(inputFile, outputFile);

            ifstream fin(outputFile, ios::binary);

            double r1, r2, r3;

            fin.read((char*)&r1, sizeof(double));
            fin.read((char*)&r2, sizeof(double));
            fin.read((char*)&r3, sizeof(double));

            fin.close();

            Assert::AreEqual(1.2, r1, 0.0001);
            Assert::AreEqual(3.4, r2, 0.0001);
            Assert::AreEqual(5.6, r3, 0.0001);

            remove(inputFile);
            remove(outputFile);
        }
    };
}