#include <iostream>
#include <cpr/cpr.h>
#include <vector>
#include <string>
#include <nlohmann/json.hpp>
#include <windows.h>

const std::string url = "https://jsonplaceholder.typicode.com/posts";

class Post {
private:
    int id;
    int userId;
    std::string title;
    std::string body;

public:
    Post(int id, int userId, const std::string& title, const std::string& body) : id(id), userId(userId), title(title), body(body) {}

    std::string toString() const {
        std::ostringstream ss;
        ss << "{"
           << "\"id\": " << id << ","
           << "\"userId\": " << userId << ","
           << "\"title\": \"" << title << "\","
           << "\"body\": \"" << body << "\""
           << "}";
        return ss.str();
    }
};


class HttpClient {
public:
    static std::vector<Post> get() {
        try {
            auto response = cpr::Get(cpr::Url{url});

            if (response.status_code != 200) {
                std::cerr << "Ошибка: " << response.status_code << std::endl;
                return {};
            }

            nlohmann::json data = nlohmann::json::parse(response.text);
            std::vector<Post> posts;

            for (const auto& item : data) {
                posts.emplace_back(
                    item["id"].get<int>(),
                    item["userId"].get<int>(),
                    item["title"].get<std::string>(),
                    item["body"].get<std::string>()
                );
            }

            return posts;
        } catch (const std::exception& e) {
            std::cerr << "Ошибка: " << e.what() << std::endl;
            return {};
        }
    }

    static std::string post(const Post& post) {
        try {
            auto response = cpr::Post(
                cpr::Url{url},
                cpr::Body{post.toString()},
                cpr::Header{{"Content-Type", "application/json"}}
            );

            return response.text;
        } catch (const std::exception& e) {
            std::cerr << "Ошибка: " << e.what() << std::endl;
            return "";
        }
    }
};

class PostManager {
public:
    static std::vector<Post> fetchPosts() {
        return HttpClient::get();
    }

    static void createPost(const Post& post) {
        HttpClient::post(post);
        std::cout << "Пост успешно создан!" << std::endl;
    }
};

int main() {
    SetConsoleOutputCP(CP_UTF8);

    Post post(1, 1, "Hello", "World!");

    std::vector<Post> posts = PostManager::fetchPosts();

    std::cout << "Количество постов: " << posts.size() << std::endl;

    PostManager::createPost(post);
}