#include "./s21_matrix_oop.h"

// constructors

S21Matrix::S21Matrix() : rows_(0), cols_(0), matrix_(nullptr) {}

S21Matrix::S21Matrix(int rows, int cols) : rows_(rows), cols_(cols) {
  if (cols < 1 || rows < 1)
    throw std::length_error(
        "The number of rows and columns in the matrix cannot by zero");
  else {
    matrix_ = new double *[rows];
    for (int i = 0; i < rows; i++) {
      matrix_[i] = new double[cols];
    }
    for (int i = 0; i < rows; i++) {
      for (int j = 0; j < cols; j++) {
        matrix_[i][j] = 0;
      }
    }
  }
}

S21Matrix::S21Matrix(const S21Matrix &other) {
  rows_ = other.rows_;
  cols_ = other.cols_;
  matrix_ = new double *[rows_];
  for (int i = 0; i < rows_; i++) {
    matrix_[i] = new double[cols_];
    for (int j = 0; j < cols_; j++) {
      matrix_[i][j] = other.matrix_[i][j];
    }
  }
}

S21Matrix::S21Matrix(S21Matrix &&other) {
  this->rows_ = other.rows_;
  this->cols_ = other.cols_;
  this->matrix_ = other.matrix_;

  other.rows_ = 0;
  other.cols_ = 0;
  other.matrix_ = nullptr;
}

// destructor

S21Matrix::~S21Matrix() {
  for (int i = 0; i < rows_; i++) delete[] matrix_[i];
  delete[] matrix_;
}

// help function

bool S21Matrix::isValid() const {
  return matrix_ != nullptr && cols_ > 0 && rows_ > 0;
}

// fuctions

bool S21Matrix::EqMatrix(const S21Matrix &other) const {
  bool flag = true;
  if (!this->isValid() || !other.isValid()) {
    throw std::logic_error("Invalid Matrix");
  }
  if (rows_ != other.rows_ || cols_ != other.cols_) {
    flag = false;
  } else if (flag != false) {
    for (int i = 0; i < rows_; i++) {
      for (int j = 0; j < cols_; j++) {
        if (EPS < std::fabs(matrix_[i][j] - other.matrix_[i][j])) flag = false;
      }
    }
  }
  return flag;
}

void S21Matrix::SumMatrix(const S21Matrix &other) {
  if (!this->isValid() || !other.isValid()) {
    throw std::logic_error("Invalid Matrix");
  }
  if (rows_ != other.rows_ || cols_ != other.cols_) {
    throw std::logic_error("The dimensions of the matrix must match");
  }
  for (int i = 0; i < rows_; i++) {
    for (int j = 0; j < cols_; j++) {
      this->matrix_[i][j] += other.matrix_[i][j];
    }
  }
}

void S21Matrix::SubMatrix(const S21Matrix &other) {
  if (!this->isValid() || !other.isValid()) {
    throw std::logic_error("Invalid Matrix");
  }
  if (rows_ != other.rows_ || cols_ != other.cols_) {
    throw std::logic_error("The dimensions of the matrix must match");
  }
  for (int i = 0; i < rows_; i++) {
    for (int j = 0; j < cols_; j++) {
      this->matrix_[i][j] -= other.matrix_[i][j];
    }
  }
}

void S21Matrix::MulNumber(const double num) {
  if (!this->isValid()) {
    throw std::logic_error("Invalid Matrix");
  }
  for (int i = 0; i < rows_; i++) {
    for (int j = 0; j < cols_; j++) {
      this->matrix_[i][j] *= num;
    }
  }
}

void S21Matrix::MulMatrix(const S21Matrix &other) {
  if (!this->isValid() || !other.isValid()) {
    throw std::logic_error("Invalid Matrix");
  }
  if (this->cols_ != other.rows_) {
    throw std::logic_error(
        "The number of first matrix should be equal to the number of rows in "
        "the second");
  }
  S21Matrix result(this->rows_, other.cols_);
  for (int i = 0; i < this->rows_; i++) {
    for (int j = 0; j < other.cols_; j++) {
      result.matrix_[i][j] = 0;
      for (int k = 0; k < other.rows_; k++) {
        result.matrix_[i][j] += this->matrix_[i][k] * other.matrix_[k][j];
      }
    }
  }
  *this = std::move(result);
}

S21Matrix S21Matrix::Transpose() {
  if (!this->isValid()) {
    throw std::logic_error("Invalid Matrix");
  }
  S21Matrix result(cols_, rows_);
  for (int i = 0; i < rows_; i++) {
    for (int j = 0; j < cols_; j++) {
      result.matrix_[j][i] = matrix_[i][j];
    }
  }
  return result;
}

S21Matrix S21Matrix::CalcComplements() {
  if (!this->isValid()) {
    throw std::logic_error("Invalid Matrix");
  }
  if (rows_ != cols_ || (rows_ < 2 && cols_ < 2)) {
    throw std::logic_error(
        "The matrix must be square and rows must be greater than 1");
  }
  S21Matrix result(cols_, rows_);
  for (int i = 0; i < rows_; i++) {
    for (int j = 0; j < cols_; j++) {
      S21Matrix minor = Minor(i, j);
      result.matrix_[i][j] = pow(-1, (i + j)) * minor.Determinant();
    }
  }
  return result;
}

S21Matrix S21Matrix::Minor(const int rows_2, const int cols_2) {
  S21Matrix result(cols_ - 1, rows_ - 1);
  int k = 0;
  for (int i = 0; i < rows_; i++) {
    if (i != rows_2) {
      int l = 0;
      for (int j = 0; j < cols_; j++)
        if (j != cols_2) {
          result.matrix_[k][l] = matrix_[i][j];
          l++;
        }
      k++;
    }
  }
  return result;
}

double S21Matrix::Determinant() {
  if (!this->isValid()) {
    throw std::logic_error("Invalid Matrix");
  }
  if (this->cols_ != this->rows_) {
    throw std::logic_error("The matrix must be square");
  }
  double det;
  switch (rows_) {
    case 1:
      det = matrix_[0][0];
      break;
    case 2:
      det = matrix_[0][0] * matrix_[1][1] - matrix_[0][1] * matrix_[1][0];
      break;
    default:
      det = 0;
      for (int i = 0; i < rows_; i++) {
        S21Matrix minor = Minor(i, 0);
        double deter = minor.Determinant();
        det += pow(-1, i) * matrix_[i][0] * deter;
      }
  }
  return det;
}

S21Matrix S21Matrix::InverseMatrix() {
  if (!this->isValid()) {
    throw std::logic_error("Invalid Matrix");
  }
  if (rows_ != cols_) {
    throw std::logic_error("The matrix must be square");
  }
  double det = Determinant();
  if (det == 0) {
    throw std::logic_error(
        "The determinant of the matrix must not be equal to 0");
  }
  S21Matrix result = CalcComplements();

  S21Matrix result2 = result.Transpose();
  result2.MulNumber(1 / det);
  return result2;
}

// operators

double &S21Matrix::GetElement(int row, int col) {
  if (row < 0 || row >= rows_ || col < 0 || col >= cols_) {
    throw std::out_of_range("Invalid row or column index");
  }
  return matrix_[row][col];
}

double &S21Matrix::operator()(int row, int col) { return GetElement(row, col); }

S21Matrix &S21Matrix::operator=(const S21Matrix &other) {
  if (!other.isValid()) {
    throw std::logic_error("invalid matrix");
  }
  if (this->matrix_ != nullptr) {
    for (int i = 0; i < rows_; ++i) {
      delete[] matrix_[i];
    }
    delete[] this->matrix_;
  }
  this->rows_ = other.rows_;
  this->cols_ = other.cols_;

  matrix_ = new double *[rows_];

  for (int i = 0; i < rows_; ++i) {
    matrix_[i] = new double[cols_];
    for (int j = 0; j < cols_; ++j) {
      matrix_[i][j] = other.matrix_[i][j];
    }
  }

  return *this;
}

S21Matrix S21Matrix::operator+(const S21Matrix &other) {
  S21Matrix res(*this);
  res.SumMatrix(other);
  return res;
}

S21Matrix S21Matrix::operator-(const S21Matrix &other) {
  S21Matrix res(*this);
  res.SubMatrix(other);
  return res;
}

S21Matrix S21Matrix::operator*(double number) {
  S21Matrix res(*this);
  res.MulNumber(number);
  return res;
}

S21Matrix S21Matrix::operator*(S21Matrix &other) {
  S21Matrix res(*this);
  res.MulMatrix(other);
  return res;
}

bool S21Matrix::operator==(const S21Matrix &other) const {
  return EqMatrix(other);
}

S21Matrix &S21Matrix::operator+=(const S21Matrix &other) {
  SumMatrix(other);
  return *this;
}

S21Matrix &S21Matrix::operator-=(const S21Matrix &other) {
  SubMatrix(other);
  return *this;
}

S21Matrix &S21Matrix::operator*=(const S21Matrix &other) {
  MulMatrix(other);
  return *this;
}

S21Matrix &S21Matrix::operator*=(const double number) {
  MulNumber(number);
  return *this;
}

// functions for test

int S21Matrix::GetRows() { return rows_; }
int S21Matrix::GetCols() { return cols_; }

void S21Matrix::setRows(int new_rows) {
  if (new_rows < 1) {
    throw std::length_error("There must be more than one row in the matrix");
  }
  if (new_rows != rows_) {
    S21Matrix new_matrix(new_rows, cols_);
    int min = std::min(rows_, new_rows);
    for (int i = 0; i < min; ++i) {
      for (int j = 0; j < cols_; ++j) {
        new_matrix(i, j) = (*this)(i, j);
      }
    }
    *this = std::move(new_matrix);
  }
}

void S21Matrix::setCols(int new_cols) {
  if (new_cols < 1) {
    throw std::length_error("There must be more than one col in the matrix");
  }
  S21Matrix new_matrix(rows_, new_cols);
  int min = std::min(cols_, new_cols);
  for (int i = 0; i < rows_; ++i) {
    for (int j = 0; j < min; ++j) {
      new_matrix(i, j) = (*this)(i, j);
    }
  }
  *this = std::move(new_matrix);
}