#include "matrix.hpp"

struct Neighbor {
    int id;
    float sim;
};

struct Movie{
    int id;
    float exp_eval;
};

class KNN {
private:
    int k_neighbors; // Гиперпараметр алгоритма (храним в объекте)

    float similarity(const Matrix& matrix, int user1_id, int user2_id) const;
    void sift_down(Neighbor* heap, int size, int index) const;
    void sift_down(Movie* heap, int size, int index) const;
    
    // В top_k больше не нужно передавать k, он берет его из this->k_neighbors
    Neighbor* top_k(const Matrix& matrix, int user_id) const; 

public:
    // Инициализируем движок, по умолчанию анализируем 20 соседей
    KNN(int neighbors = 20) : k_neighbors(neighbors) {} 

    // Выдает массив из num_recs фильмов (например, 5)
    int* recommendations(const Matrix& matrix, int user_id, int num_recs) const;
};