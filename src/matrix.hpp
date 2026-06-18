class Matrix{
    private:
        int M;
        int N;
        double** values;
    public:
        Matrix(int n);
        Matrix(int m, int n, double fill_value = 0);
        Matrix(const Matrix& other);
        Matrix(Matrix&& other);

        Matrix& operator= (const Matrix& other);
        Matrix& operator*= (double inc);
        Matrix& operator+= (const Matrix& other);
        Matrix& operator/= (double inc);
        Matrix& operator-= (const Matrix& other);
        Matrix operator+(const Matrix& other) const;
        Matrix operator-(const Matrix& other) const;
        Matrix operator*(const Matrix& other) const;
        Matrix operator* (double inc) const;
        Matrix operator/ (double inc) const;
        Matrix& operator=(Matrix&& other);
        ~Matrix();

        double get(int i, int j);
        void set(int i, int j, double value);
        int get_width();
        int get_height();
        void negate();
        void add_in_place(const Matrix& other);
        Matrix multiply(const Matrix& other);

};

Matrix operator*(double inc, const Matrix& m);
Matrix operator-(const Matrix& m);