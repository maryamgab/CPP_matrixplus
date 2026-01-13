#include <gtest/gtest.h>

#include <cstdio>
#include <fstream>
#include <iostream>

#include "s21_matrix_oop.h"

TEST(CreateMatrix1, StandartConstructor) {
  S21Matrix matrix_a;
  ASSERT_TRUE(matrix_a.GetCols() == 0);
  ASSERT_TRUE(matrix_a.GetRows() == 0);
}
TEST(CreateMatrix2, WrongSize) {
  EXPECT_THROW(S21Matrix matrix(-1, 2), std::length_error);
}

TEST(CreateMatrix3, Move) {
  S21Matrix matrix_a(2, 2);
  ASSERT_NO_THROW(S21Matrix matrix_b = std::move(matrix_a));
}

TEST(CreateMatrix4, Copy) {
  S21Matrix matrix_a(2, 2);
  ASSERT_NO_THROW(S21Matrix matrix_b(matrix_a));
}

TEST(EqMatrix1, Equal) {
  S21Matrix matrix_1(2, 2);
  S21Matrix matrix_2(2, 2);
  matrix_1(0, 0) = 1;
  matrix_1(0, 1) = 2;
  matrix_1(1, 0) = 3;
  matrix_1(1, 1) = 4;
  matrix_2(0, 0) = 1;
  matrix_2(0, 1) = 2;
  matrix_2(1, 0) = 3;
  matrix_2(1, 1) = 4;
  ASSERT_TRUE(matrix_1 == matrix_2);
}

TEST(EqMatrix2, NotEqual) {
  S21Matrix matrix_1(2, 2);
  S21Matrix matrix_2(2, 2);
  matrix_1(0, 0) = 1.193356;
  matrix_1(0, 1) = 2.232123;
  matrix_1(1, 0) = 3.788984;
  matrix_1(1, 1) = 4.123321;
  matrix_2(0, 0) = 1.193359;
  matrix_2(0, 1) = 2.232123;
  matrix_2(1, 0) = 3.788984;
  matrix_2(1, 1) = 4.123321;
  ASSERT_FALSE(matrix_1 == matrix_2);
}

TEST(EqMatrix3, NotEqual) {
  S21Matrix matrix_1(2, 2);
  S21Matrix matrix_2(1, 2);
  matrix_1(0, 0) = 1.193356;
  matrix_1(0, 1) = 2.232123;
  matrix_1(1, 0) = 3.788984;
  matrix_1(1, 1) = 4.123321;
  matrix_2(0, 0) = 1.193359;
  matrix_2(0, 1) = 2.232123;
  ASSERT_FALSE(matrix_1 == matrix_2);
}

TEST(EqMatrix4, logic_error_isValid) {
  S21Matrix matrix_1;
  S21Matrix matrix_2;
  EXPECT_THROW(matrix_1.EqMatrix(matrix_2), std::logic_error);
}

TEST(SumMatrix1, sum) {
  S21Matrix matrix_1(2, 2);
  S21Matrix matrix_2(2, 2);
  S21Matrix matrix_3(2, 2);
  matrix_1(0, 0) = 1.193356;
  matrix_1(0, 1) = 2.232123;
  matrix_1(1, 0) = 3.788984;
  matrix_1(1, 1) = 4.123321;
  matrix_2(0, 0) = 1.193359;
  matrix_2(0, 1) = 2.232123;
  matrix_2(1, 0) = 3.788984;
  matrix_2(1, 1) = 4.123321;

  matrix_3(0, 0) = 2.386715;
  matrix_3(0, 1) = 4.464246;
  matrix_3(1, 0) = 7.577968;
  matrix_3(1, 1) = 8.246642;
  matrix_1 += matrix_2;
  ASSERT_TRUE(matrix_1 == matrix_3);
}

TEST(SumMatrix2, logic_error_isValid) {
  S21Matrix matrix_1(2, 2);
  S21Matrix matrix_2;
  EXPECT_THROW(matrix_1.SumMatrix(matrix_2), std::logic_error);
}

TEST(SumMatrix3, logic_error_diff_size) {
  S21Matrix matrix_1(2, 2);
  S21Matrix matrix_2(3, 2);
  EXPECT_THROW(matrix_1.SumMatrix(matrix_2), std::logic_error);
}

TEST(SumMatrix4, operator) {
  S21Matrix matrix_1(2, 2);
  S21Matrix matrix_2(2, 2);
  S21Matrix matrix_3(2, 2);
  matrix_1(0, 0) = 1.193356;
  matrix_1(0, 1) = 2.232123;
  matrix_1(1, 0) = 3.788984;
  matrix_1(1, 1) = 4.123321;
  matrix_2(0, 0) = 1.193359;
  matrix_2(0, 1) = 2.232123;
  matrix_2(1, 0) = 3.788984;
  matrix_2(1, 1) = 4.123321;

  matrix_3(0, 0) = 2.386715;
  matrix_3(0, 1) = 4.464246;
  matrix_3(1, 0) = 7.577968;
  matrix_3(1, 1) = 8.246642;
  S21Matrix res = matrix_1 + matrix_2;
  ASSERT_TRUE(res == matrix_3);
}

TEST(SubMatrix1, sub) {
  S21Matrix matrix_1(2, 2);
  S21Matrix matrix_2(2, 2);
  S21Matrix matrix_3(2, 2);
  matrix_1(0, 0) = 9;
  matrix_1(0, 1) = 8;
  matrix_1(1, 0) = 7;
  matrix_1(1, 1) = 6;
  matrix_2(0, 0) = 2;
  matrix_2(0, 1) = 3;
  matrix_2(1, 0) = 4;
  matrix_2(1, 1) = 5;

  matrix_3(0, 0) = 7;
  matrix_3(0, 1) = 5;
  matrix_3(1, 0) = 3;
  matrix_3(1, 1) = 1;
  matrix_1 -= matrix_2;
  ASSERT_TRUE(matrix_1 == matrix_3);
}

TEST(SubMatrix2, logic_error_isValid) {
  S21Matrix matrix_1(2, 2);
  S21Matrix matrix_2;
  EXPECT_THROW(matrix_1.SubMatrix(matrix_2), std::logic_error);
}

TEST(SubMatrix3, logic_error_diff_size) {
  S21Matrix matrix_1(2, 2);
  S21Matrix matrix_2(3, 2);
  EXPECT_THROW(matrix_1.SubMatrix(matrix_2), std::logic_error);
}

TEST(SubMatrix4, operator) {
  S21Matrix matrix_1(2, 2);
  S21Matrix matrix_2(2, 2);
  S21Matrix matrix_3(2, 2);
  matrix_1(0, 0) = 9;
  matrix_1(0, 1) = 8;
  matrix_1(1, 0) = 7;
  matrix_1(1, 1) = 6;
  matrix_2(0, 0) = 2;
  matrix_2(0, 1) = 3;
  matrix_2(1, 0) = 4;
  matrix_2(1, 1) = 5;

  matrix_3(0, 0) = 7;
  matrix_3(0, 1) = 5;
  matrix_3(1, 0) = 3;
  matrix_3(1, 1) = 1;
  S21Matrix res = matrix_1 - matrix_2;
  ASSERT_TRUE(res == matrix_3);
}

TEST(MulNumber1, logic_error_isValid) {
  S21Matrix matrix_1;
  double num = 3.125;
  EXPECT_THROW(matrix_1.MulNumber(num), std::logic_error);
}

TEST(MulNumber2, with_operator) {
  S21Matrix matrix_1(2, 2);
  S21Matrix matrix_2(2, 2);

  matrix_1(0, 0) = 9;
  matrix_1(0, 1) = 8;
  matrix_1(1, 0) = 7;
  matrix_1(1, 1) = 6;

  matrix_2(0, 0) = 28.125;
  matrix_2(0, 1) = 25;
  matrix_2(1, 0) = 21.875;
  matrix_2(1, 1) = 18.75;
  double num = 3.125;
  matrix_1 *= num;
  ASSERT_TRUE(matrix_1 == matrix_2);
}

TEST(MulNumber3, with_operator_2) {
  S21Matrix matrix_1(2, 2);
  S21Matrix matrix_2(2, 2);

  matrix_1(0, 0) = 9;
  matrix_1(0, 1) = 8;
  matrix_1(1, 0) = 7;
  matrix_1(1, 1) = 6;

  matrix_2(0, 0) = 28.125;
  matrix_2(0, 1) = 25;
  matrix_2(1, 0) = 21.875;
  matrix_2(1, 1) = 18.75;
  double num = 3.125;
  S21Matrix res = matrix_1 * num;
  ASSERT_TRUE(res == matrix_2);
}

TEST(MulMatrix1, logic_error_size) {
  S21Matrix matrix_1(2, 2);
  S21Matrix matrix_2(3, 3);
  EXPECT_THROW(matrix_1.MulMatrix(matrix_2), std::logic_error);
}

TEST(MulMatrix2, logic_error_isValid) {
  S21Matrix matrix_1(2, 2);
  S21Matrix matrix_2;
  EXPECT_THROW(matrix_1.MulMatrix(matrix_2), std::logic_error);
}

TEST(MulMatrix3, operator) {
  S21Matrix matrix_1(2, 2);
  S21Matrix matrix_2(2, 2);
  S21Matrix matrix_3(2, 2);
  matrix_1(0, 0) = 1;
  matrix_1(0, 1) = 2;
  matrix_1(1, 0) = 3;
  matrix_1(1, 1) = 4;
  matrix_2(0, 0) = 5;
  matrix_2(0, 1) = 6;
  matrix_2(1, 0) = 7;
  matrix_2(1, 1) = 8;

  matrix_3(0, 0) = 19;
  matrix_3(0, 1) = 22;
  matrix_3(1, 0) = 43;
  matrix_3(1, 1) = 50;
  matrix_1 *= matrix_2;
  ASSERT_TRUE(matrix_1 == matrix_3);
}

TEST(Transpose0, logic_error_isValid) {
  S21Matrix matrix_1;
  EXPECT_THROW(matrix_1.Transpose();, std::logic_error);
}

TEST(Transpose1, transpose) {
  S21Matrix matrix_1(3, 2);
  S21Matrix matrix_2(2, 3);
  matrix_1(0, 0) = 1;
  matrix_1(0, 1) = 2;
  matrix_1(1, 0) = 3;
  matrix_1(1, 1) = 4;
  matrix_1(2, 0) = 5;
  matrix_1(2, 1) = 6;

  matrix_2(0, 0) = 1;
  matrix_2(0, 1) = 3;
  matrix_2(0, 2) = 5;
  matrix_2(1, 0) = 2;
  matrix_2(1, 1) = 4;
  matrix_2(1, 2) = 6;

  S21Matrix res = matrix_1.Transpose();
  ASSERT_TRUE(res == matrix_2);
}

TEST(Transpose2, transpose) {
  S21Matrix matrix_1(3, 3);
  S21Matrix matrix_2(3, 3);
  matrix_1(0, 0) = 1;
  matrix_1(0, 1) = 2;
  matrix_1(0, 2) = 3;
  matrix_1(1, 0) = 4;
  matrix_1(1, 1) = 5;
  matrix_1(1, 2) = 6;
  matrix_1(2, 0) = 7;
  matrix_1(2, 1) = 8;
  matrix_1(2, 2) = 9;

  matrix_2(0, 0) = 1;
  matrix_2(0, 1) = 4;
  matrix_2(0, 2) = 7;
  matrix_2(1, 0) = 2;
  matrix_2(1, 1) = 5;
  matrix_2(1, 2) = 8;
  matrix_2(2, 0) = 3;
  matrix_2(2, 1) = 6;
  matrix_2(2, 2) = 9;

  S21Matrix res = matrix_1.Transpose();
  ASSERT_TRUE(res == matrix_2);
}

TEST(Determinant1, det) {
  S21Matrix matrix_1(3, 3);
  matrix_1(0, 0) = 1;
  matrix_1(0, 1) = 2;
  matrix_1(0, 2) = 3;
  matrix_1(1, 0) = 4;
  matrix_1(1, 1) = 5;
  matrix_1(1, 2) = 6;
  matrix_1(2, 0) = 7;
  matrix_1(2, 1) = 8;
  matrix_1(2, 2) = 10;
  double det = -3;
  double res = matrix_1.Determinant();
  ASSERT_TRUE(det == res);
}

TEST(Determinant2, det) {
  S21Matrix matrix_1(5, 5);
  matrix_1(0, 0) = 2;
  matrix_1(0, 1) = 3;
  matrix_1(0, 2) = 0;
  matrix_1(0, 3) = 4;
  matrix_1(0, 4) = 5;
  matrix_1(1, 0) = 0;
  matrix_1(1, 1) = 1;
  matrix_1(1, 2) = 0;
  matrix_1(1, 3) = -1;
  matrix_1(1, 4) = 2;
  matrix_1(2, 0) = 3;
  matrix_1(2, 1) = 2;
  matrix_1(2, 2) = 1;
  matrix_1(2, 3) = 0;
  matrix_1(2, 4) = 1;
  matrix_1(3, 0) = 0;
  matrix_1(3, 1) = 4;
  matrix_1(3, 2) = 0;
  matrix_1(3, 3) = -5;
  matrix_1(3, 4) = 0;
  matrix_1(4, 0) = 1;
  matrix_1(4, 1) = 1;
  matrix_1(4, 2) = 2;
  matrix_1(4, 3) = -2;
  matrix_1(4, 4) = 1;
  double det = 195;
  double res = matrix_1.Determinant();
  ASSERT_TRUE(det == res);
}

TEST(Determinant2, logic_error_isValid) {
  S21Matrix matrix_1;
  EXPECT_THROW(matrix_1.Determinant();, std::logic_error);
}

TEST(Determinant3, logic_error_size) {
  S21Matrix matrix_1(1, 2);
  EXPECT_THROW(matrix_1.Determinant();, std::logic_error);
}

TEST(Determinant4, det) {
  S21Matrix matrix_1(1, 1);
  matrix_1(0, 0) = 4;
  double det = 4;
  double res = matrix_1.Determinant();
  ASSERT_TRUE(det == res);
}

TEST(CalcComplements1, calccompl) {
  S21Matrix matrix_1(3, 3);
  S21Matrix matrix_2(3, 3);
  matrix_1(0, 0) = 1;
  matrix_1(0, 1) = 2;
  matrix_1(0, 2) = 3;
  matrix_1(1, 0) = 0;
  matrix_1(1, 1) = 4;
  matrix_1(1, 2) = 2;
  matrix_1(2, 0) = 5;
  matrix_1(2, 1) = 2;
  matrix_1(2, 2) = 1;

  matrix_2(0, 0) = 0;
  matrix_2(0, 1) = 10;
  matrix_2(0, 2) = -20;
  matrix_2(1, 0) = 4;
  matrix_2(1, 1) = -14;
  matrix_2(1, 2) = 8;
  matrix_2(2, 0) = -8;
  matrix_2(2, 1) = -2;
  matrix_2(2, 2) = 4;

  S21Matrix res = matrix_1.CalcComplements();
  ASSERT_TRUE(res == matrix_2);
}

TEST(CalcComplements2, calccompl) {
  S21Matrix matrix_1(4, 4);
  S21Matrix matrix_2(4, 4);
  matrix_1(0, 0) = 1;
  matrix_1(0, 1) = 4;
  matrix_1(0, 2) = -3;
  matrix_1(0, 3) = 0;
  matrix_1(1, 0) = 0;
  matrix_1(1, 1) = -2;
  matrix_1(1, 2) = 3;
  matrix_1(1, 3) = -4;
  matrix_1(2, 0) = 3;
  matrix_1(2, 1) = -6;
  matrix_1(2, 2) = -2;
  matrix_1(2, 3) = 2;
  matrix_1(3, 0) = 2;
  matrix_1(3, 1) = 5;
  matrix_1(3, 2) = 0;
  matrix_1(3, 3) = 5;

  matrix_2(0, 0) = 100;
  matrix_2(0, 1) = 49;
  matrix_2(0, 2) = -86;
  matrix_2(0, 3) = -89;
  matrix_2(1, 0) = 160;
  matrix_2(1, 1) = 23;
  matrix_2(1, 2) = 84;
  matrix_2(1, 3) = -87;
  matrix_2(2, 0) = 90;
  matrix_2(2, 1) = -39;
  matrix_2(2, 2) = -22;
  matrix_2(2, 3) = 3;
  matrix_2(3, 0) = 92;
  matrix_2(3, 1) = 34;
  matrix_2(3, 2) = 76;
  matrix_2(3, 3) = 40;

  S21Matrix res = matrix_1.CalcComplements();
  ASSERT_TRUE(res == matrix_2);
}

TEST(CalcComplements3, logic_error_isValid) {
  S21Matrix matrix_1;
  EXPECT_THROW(matrix_1.CalcComplements();, std::logic_error);
}

TEST(CalcComplements4, logic_error_size) {
  S21Matrix matrix_1(1, 2);
  EXPECT_THROW(matrix_1.CalcComplements();, std::logic_error);
}

TEST(InverseMatrix1, inverse) {
  S21Matrix matrix_1(3, 3);
  S21Matrix matrix_2(3, 3);
  matrix_1(0, 0) = 3;
  matrix_1(0, 1) = 5;
  matrix_1(0, 2) = -2;
  matrix_1(1, 0) = 1;
  matrix_1(1, 1) = -3;
  matrix_1(1, 2) = 2;
  matrix_1(2, 0) = 6;
  matrix_1(2, 1) = 7;
  matrix_1(2, 2) = -3;

  matrix_2(0, 0) = -0.5;
  matrix_2(0, 1) = 0.1;
  matrix_2(0, 2) = 0.4;
  matrix_2(1, 0) = 1.5;
  matrix_2(1, 1) = 0.3;
  matrix_2(1, 2) = -0.8;
  matrix_2(2, 0) = 2.5;
  matrix_2(2, 1) = 0.9;
  matrix_2(2, 2) = -1.4;

  S21Matrix res = matrix_1.InverseMatrix();
  ASSERT_TRUE(res == matrix_2);
}

TEST(InverseMatrix2, inverse) {
  S21Matrix matrix_1(4, 4);
  S21Matrix matrix_2(4, 4);
  matrix_1(0, 0) = 1;
  matrix_1(0, 1) = 4;
  matrix_1(0, 2) = -3;
  matrix_1(0, 3) = 0;
  matrix_1(1, 0) = 0;
  matrix_1(1, 1) = -2;
  matrix_1(1, 2) = 3;
  matrix_1(1, 3) = -4;
  matrix_1(2, 0) = 3;
  matrix_1(2, 1) = -6;
  matrix_1(2, 2) = -2;
  matrix_1(2, 3) = 2;
  matrix_1(3, 0) = 2;
  matrix_1(3, 1) = 5;
  matrix_1(3, 2) = 0;
  matrix_1(3, 3) = 5;

  matrix_2(0, 0) = 50 / 277.0;
  matrix_2(0, 1) = 80 / 277.0;
  matrix_2(0, 2) = 45 / 277.0;
  matrix_2(0, 3) = 46 / 277.0;
  matrix_2(1, 0) = 49 / 554.0;
  matrix_2(1, 1) = 23 / 554.0;
  matrix_2(1, 2) = -39 / 554.0;
  matrix_2(1, 3) = 17 / 277.0;
  matrix_2(2, 0) = -43 / 277.0;
  matrix_2(2, 1) = 42 / 277.0;
  matrix_2(2, 2) = -11 / 277.0;
  matrix_2(2, 3) = 38 / 277.0;
  matrix_2(3, 0) = -89 / 554.0;
  matrix_2(3, 1) = -87 / 554.0;
  matrix_2(3, 2) = 3 / 554.0;
  matrix_2(3, 3) = 20 / 277.0;

  S21Matrix res = matrix_1.InverseMatrix();
  ASSERT_TRUE(res == matrix_2);
}

TEST(InverseMatrix3, logic_error_isValid) {
  S21Matrix matrix_1;
  EXPECT_THROW(matrix_1.InverseMatrix();, std::logic_error);
}

TEST(InverseMatrix4, logic_error_size) {
  S21Matrix matrix_1(1, 2);
  EXPECT_THROW(matrix_1.InverseMatrix();, std::logic_error);
}

TEST(InverseMatrix5, logic_error_det) {
  S21Matrix matrix_1(3, 3);
  matrix_1(0, 0) = 1;
  matrix_1(0, 1) = 2;
  matrix_1(0, 2) = 3;
  matrix_1(1, 0) = 4;
  matrix_1(1, 1) = 5;
  matrix_1(1, 2) = 6;
  matrix_1(2, 0) = 7;
  matrix_1(2, 1) = 8;
  matrix_1(2, 2) = 9;

  EXPECT_THROW(matrix_1.InverseMatrix();, std::logic_error);
}

TEST(setRows1, okey) {
  S21Matrix matrix_1(2, 2);
  matrix_1.setRows(3);
  EXPECT_EQ(matrix_1.GetRows(), 3);
}

TEST(setRows1, logic_error) {
  S21Matrix matrix_1(2, 2);
  EXPECT_THROW(matrix_1.setRows(-1), std::length_error);
}

TEST(setCols1, okey) {
  S21Matrix matrix_1(2, 2);
  matrix_1.setCols(3);
  EXPECT_EQ(matrix_1.GetCols(), 3);
}

TEST(setCols1, logic_error) {
  S21Matrix matrix_1(2, 2);
  EXPECT_THROW(matrix_1.setCols(-1), std::length_error);
}

int main(int argc, char **argv) {
  testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}