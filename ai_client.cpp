#include "ai_client.h"
#include "httplib.h"
#include "json.hpp"
#include <cstdlib>
#include <sstream>

AiClient::AiClient() {
    const char* ep = std::getenv("AI_ENDPOINT");
    const char* key = std::getenv("AI_API_KEY");
    endpoint_ = ep ? ep : ""; // e.g. https://generativelanguage.googleapis.com/v1beta/models/gemini-1.0-flash:generateContent
    apiKey_   = key ? key : "";
}

std::optional<std::string> AiClient::getResponse(const std::string& userMessage) const {
    if (endpoint_.empty() || apiKey_.empty()) return std::nullopt;

    // Building final URL with API key as query parameter
    std::string url = endpoint_ + "?key=" + apiKey_;
    httplib::Client cli(url.c_str());
    cli.set_default_headers({{"Content-Type", "application/json"}});

    // Build Gemini request payload
    nlohmann::json payload = {
        {"contents", {{{"role", "user"}, {"parts", {{{"text", userMessage}}}}}}}
    };

    auto res = cli.Post("/", payload.dump(), "application/json");
    if (!res || res->status != 200) return std::nullopt;

    try {
        auto j = nlohmann::json::parse(res->body);
        if (j.contains("candidates") && !j["candidates"].empty()) {
            const auto& parts = j["candidates"][0]["content"]["parts"];
            if (!parts.empty() && parts[0].contains("text")) {
                return parts[0]["text"].get<std::string>();
            }
        }
    } catch (...) {
        // parsing error
    }
    return std::nullopt;
}
