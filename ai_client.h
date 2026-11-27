#pragma once

#include <string>
#include <optional>

// Simple AI client that works with Google Gemini (Flash) or OpenAI‑style endpoints.
// Reads environment variables:
//   AI_ENDPOINT – base URL without the ?key= part (e.g. https://generativelanguage.googleapis.com/v1beta/models/gemini-1.0-flash:generateContent)
//   AI_API_KEY – the secret token.
// If either is missing, getResponse returns std::nullopt.
// Uses cpp‑httplib (single‑header) and nlohmann::json (single‑header).

class AiClient {
public:
    AiClient();
    // Sends a user message to the model and returns the generated reply.
    // On any error (network, parse, missing key) returns std::nullopt.
    std::optional<std::string> getResponse(const std::string& userMessage) const;
private:
    std::string endpoint_; // base URL without the key query param
    std::string apiKey_;   // secret key
};
