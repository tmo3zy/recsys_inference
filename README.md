# RecSys Inference

A lightweight, stateless recommendation system inference server. It accepts HTTP POST requests in JSON format, performs kNN algorithm inference on raw arrays using efficient in-place heap sorting, and can be seamlessly integrated into any user-based collaborative filtering system without modifying the server's source code

To get recommendations, simply run the server and send a request containing the target user's ratings vector alongside the ratings matrix of other users

### Tech Stack & Dependencies

* **C++17** or higher
* [nlohmann/json](https://github.com/nlohmann/json) for JSON parsing
* [yhirose/cpp-httplib](https://github.com/yhirose/cpp-httplib) for HTTP server capabilities

*Note: The core `Matrix` and `BaseFile` classes were originally implemented as part of a university laboratory assignment and are optimized for educational and local benchmarking purposes*

### API Endpoint
`POST /recommend`

**Request Body:**
```json
{
  "num_recs": 3,
  "target_user_ratings": [5.0, 0.0, 3.0],
  "other_users_ratings": [
    [4.0, 1.0, 0.0],
    [0.0, 0.0, 5.0]
  ]
}
```

### How to Build & Run

Ensure you have CMake (version 3.10 or higher) and a C++17 compatible compiler installed.

```bash
# 1. Clone the repository
git clone [https://github.com/tmo3zy/RecSys-Inference.git](https://github.com/tmo3zy/RecSys-Inference.git)
cd RecSys-Inference

# 2. Create and navigate to the build directory
mkdir build && cd build

# 3. Configure the project using CMake
cmake ..

# 4. Build the executable
cmake --build .

# 5. Run the recommendation server
./server
```