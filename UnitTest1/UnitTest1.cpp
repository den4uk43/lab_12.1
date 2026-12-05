#include "pch.h"
#include "CppUnitTest.h"
#include "/ap_labs/lab_12.1/lab_12.1/lab_12.1.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTestLab121
{
    TEST_CLASS(UnitTestLab121)
    {
    public:

        TEST_METHOD(TestProcessBINMixed)
        {
            const char* fname = "test_src1.bin";
            const char* gname = "test_res1.bin";

            double a[] = { -2, 4, -4, 2, 6, 0 };
            {
                ofstream fout(fname, ios::binary);
                for (int i = 0; i < 6; i++)
                    fout.write((char*)&a[i], sizeof(double));
            }

            Assert::IsTrue(ProcessBIN(fname, gname));

            double r[2] = { 0, 0 };
            {
                ifstream fin(gname, ios::binary);
                fin.read((char*)&r[0], sizeof(double));
                fin.read((char*)&r[1], sizeof(double));
            }
            Assert::AreEqual(-3.0, r[0], 1e-9);
            Assert::AreEqual(4.0, r[1], 1e-9);

            remove(fname);
            remove(gname);
        }

        TEST_METHOD(TestProcessBINNoNegative)
        {
            const char* fname = "test_src2.bin";
            const char* gname = "test_res2.bin";

            double a[] = { 1, 2, 3 };
            {
                ofstream fout(fname, ios::binary);
                for (int i = 0; i < 3; i++)
                    fout.write((char*)&a[i], sizeof(double));
            }

            Assert::IsTrue(ProcessBIN(fname, gname));

            double r[2] = { 1, 1 };
            {
                ifstream fin(gname, ios::binary);
                fin.read((char*)&r[0], sizeof(double));
                fin.read((char*)&r[1], sizeof(double));
            }
            Assert::AreEqual(0.0, r[0], 1e-9);
            Assert::AreEqual(2.0, r[1], 1e-9);

            remove(fname);
            remove(gname);
        }

        TEST_METHOD(TestProcessBINNoFile)
        {
            Assert::IsFalse(ProcessBIN("no_such_file.bin", "test_res3.bin"));
        }
    };
}