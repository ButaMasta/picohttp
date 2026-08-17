#include <iostream>
#include "../include/picohttp.hpp"

int main() {
    static HttpRequestBuilder<1024> builder;
    
    const char* my_json_payload = "{\"content\": \"Bananas\"}";

    builder.begin_request("POST", "/api/channels/123456789/messages")
           .add_header("Host", "discord.com")
           .add_header("Authorization", "Bot EXAMPLE_TOKEN")
           .add_header("Content-Type", "application/json")
           .add_header("Content-Length", "35") 
           .set_body(my_json_payload);

    if (builder.is_valid()) {
        std::cout << "Request successfully built.\n\n";
        std::cout << builder.get_result() << std::endl;
    } else {
        std::cout << "Error: Request exceeded the templated buffer size." << std::endl;
    }
    
    builder.clear();
    builder.begin_request("GET", "/api/users/@me").add_header("Host", "discord.com").set_body(nullptr);

    return 0;
}