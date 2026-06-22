#include "knn_engine.hpp"
#include "httplib.h"
#include "json.hpp"

using json = nlohmann::json;

int main()
{
    KNN knn;

    httplib::Server svr;

    svr.Post("/recommend", [&](const httplib::Request& req, httplib::Response& res) {
        try
        {
            json j = json::parse(req.body);

            const auto& target_json = j["target_user_ratings"];
            const auto& others_json = j["other_users_ratings"];
            int num_recs = j["num_recs"];

            int num_movies = target_json.size();
            int num_users = 1 + others_json.size();

            Matrix data(num_users, num_movies);

            for (int col = 0; col < num_movies; ++col) {
                data.set(0, col, target_json[col].get<float>()); 
            }

            for (int row = 0; row < others_json.size(); ++row) {
                for (int col = 0; col < num_movies; ++col) {
                    data.set(row + 1, col, others_json[row][col].get<float>());
                }
            }
            int* recs = knn.recommendations(data, 0, num_recs);

            json response;
            response["recommendations"] = json::array();
            for (int i = 0; i < num_recs; ++i) {
                response["recommendations"].push_back(recs[i]);
            }

            res.status = 200;
            res.set_content(response.dump(), "application/json");
            delete[] recs;
        }catch (const json::exception& e) {
            res.status = 400;
            res.set_content("{\"error\": \"Invalid JSON structure\"}", "application/json");
        }
        
    });

    std::cout << "Сервер запущен на http://localhost:8080" << std::endl;
    svr.listen("0.0.0.0", 8080);

    return 0;
}
