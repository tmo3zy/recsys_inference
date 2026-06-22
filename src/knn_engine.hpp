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
    int k_neighbors;

    float similarity(const Matrix& matrix, int user1_id, int user2_id) const;
    void sift_down(Neighbor* heap, int size, int index) const;
    void sift_down(Movie* heap, int size, int index) const;
    
    Neighbor* top_k(const Matrix& matrix, int user_id) const; 

public:
    KNN(int neighbors = 20) : k_neighbors(neighbors) {} 

    int* recommendations(const Matrix& matrix, int user_id, int num_recs) const;
};