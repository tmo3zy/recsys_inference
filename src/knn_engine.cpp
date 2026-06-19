#include "knn_engine.hpp"

float KNN::similarity(const Matrix& matrix, int user1_id, int user2_id) const {
    const float* user1_ratings = matrix.get_row(user1_id);
    const float* user2_ratings = matrix.get_row(user2_id);
    
    int n_movies = matrix.get_height(); 
    
    float dot_product = 0.0f;
    float norm1_sq = 0.0f;
    float norm2_sq = 0.0f;

    for (int i = 0; i < n_movies; i++) {
        float val1 = user1_ratings[i];
        float val2 = user2_ratings[i];
        
        dot_product += val1 * val2;
        norm1_sq += val1 * val1;
        norm2_sq += val2 * val2;
    }

    if (norm1_sq == 0.0f || norm2_sq == 0.0f) {
        return 0.0f;
    }

    return dot_product / (sqrt(norm1_sq) * sqrt(norm2_sq));
}

void KNN::sift_down(Neighbor* heap, int size, int index) const {
    while (true) {
        int smallest = index;
        int left = 2 * index + 1;
        int right = 2 * index + 2;

        if (left < size && heap[left].sim < heap[smallest].sim) {
            smallest = left;
        }
        if (right < size && heap[right].sim < heap[smallest].sim) {
            smallest = right;
        }

        if (smallest == index) {
            break; 
        }

        Neighbor temp = heap[index];
        heap[index] = heap[smallest];
        heap[smallest] = temp;

        index = smallest;
    }
}

void KNN::sift_down(Movie* heap, int size, int index) const {
        while (true) {
        int smallest = index;
        int left = 2 * index + 1;
        int right = 2 * index + 2;

        if (left < size && heap[left].exp_eval < heap[smallest].exp_eval) {
            smallest = left;
        }
        if (right < size && heap[right].exp_eval < heap[smallest].exp_eval) {
            smallest = right;
        }

        if (smallest == index) {
            break; 
        }

        Movie temp = heap[index];
        heap[index] = heap[smallest];
        heap[smallest] = temp;

        index = smallest;
    }
}

Neighbor* KNN::top_k(const Matrix& matrix, int user_id) const {
    int n_users = matrix.get_width();

    int actual_k = this->k_neighbors;
    if (actual_k >= n_users) {
        actual_k = n_users - 1; 
    }

    Neighbor* heap = new Neighbor[actual_k];
    int heap_size = 0;

    for (int i = 0; i < n_users; ++i) {
        if (i == user_id) continue;

        float current_sim = similarity(matrix, user_id, i);

        if (heap_size < actual_k) {
            heap[heap_size].id = i;
            heap[heap_size].sim = current_sim;
            heap_size++;

            if (heap_size == actual_k) {
                for (int j = actual_k / 2 - 1; j >= 0; --j) {
                    sift_down(heap, actual_k, j);
                }
            }
        } 
        else {
            if (current_sim > heap[0].sim) {
                heap[0].id = i;
                heap[0].sim = current_sim;
                sift_down(heap, actual_k, 0);
            }
        }
    }

    for (int i = actual_k - 1; i >= 0; --i) {
        Neighbor temp = heap[0];
        heap[0] = heap[i];
        heap[i] = temp;

        sift_down(heap, i, 0);
    }

    return heap;
}

int* KNN::recommendations(const Matrix& matrix, int user_id, int num_recs) const{
    Neighbor* top = top_k(matrix, user_id);

    int n_movies = matrix.get_height();

    Movie* reccomended = new Movie[num_recs];
    int rec_size = 0;

    for (int i = 0; i < n_movies; i++)
    {
        if (matrix.get(user_id, i) != 0) continue;

        float eval = 0;
        float weights = 0;

        for (int j = 0; j < k_neighbors; j++) {
            float neighbor_rating = matrix.get(top[j].id, i);
            
            // Учитываем мнение соседа ТОЛЬКО если он посмотрел этот фильм
            if (neighbor_rating > 0.0f) {
                eval += top[j].sim * neighbor_rating;
                weights += top[j].sim; // Прибавляем вес только "компетентного" соседа
            }
        }

        float exp = eval / weights;

        if (rec_size < num_recs)
        {
            reccomended[rec_size].id = i;
            reccomended[rec_size].exp_eval = exp;
            rec_size++;

            if (rec_size == num_recs)
            {
                for (int j = num_recs / 2 - 1; j >= 0; --j)
                {
                   sift_down(reccomended, num_recs, j);
                }
            }

        }
        else
        {
            if (exp > reccomended[0].exp_eval)
            {
                reccomended[0].id = i;
                reccomended[0].exp_eval = exp;
                sift_down(reccomended, num_recs, 0);
            }
                
        }
    }
    
    for (int i = num_recs - 1; i >= 0; --i)
    {
        Movie temp = reccomended[0];
        reccomended[0] = reccomended[i];
        reccomended[i] = temp;

        sift_down(reccomended, i, 0);
    }

    delete[] top;

    int* recs = new int[num_recs];

    for (int i = 0; i < num_recs; i++)
    {
        recs[i] = reccomended[i].id;
    }
    
    delete[] reccomended;

    return recs;
}