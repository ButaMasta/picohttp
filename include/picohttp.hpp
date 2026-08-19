#ifndef HTTP_REQUEST_BUILDER_HPP
#define HTTP_REQUEST_BUILDER_HPP

#include <cstddef>
#include <cstring>
#include <charconv>
#include <string_view>

template <size_t MaxBytes>
class HttpRequestBuilder {
public:
    HttpRequestBuilder() : current_len_(0), is_valid_(true) {
        if (MaxBytes > 0) {
            buffer_[0] = '\0';
        } else {
            is_valid_ = false;
        }
    }

    void clear() {
        current_len_ = 0;
        is_valid_ = (MaxBytes > 0);
        if (is_valid_) {
            buffer_[0] = '\0';
        }
    }

    HttpRequestBuilder& begin_request(const char* method, const char* path) {
        append(method);
        append(" ");
        append(path);
        append(" HTTP/1.1\r\n");
        return *this;
    }

    HttpRequestBuilder& add_header(const char* key, const char* value) {
        append(key);
        append(": ");
        append(value);
        append("\r\n");
        return *this;
    }

    HttpRequestBuilder& add_header(const char* key, const size_t value) {
        append(key);
        append(": ");
        char buf[32];
        auto [ptr, ec] = std::to_chars(buf, buf + sizeof(buf), value);
        if (ec == std::errc()) {
            append(buf, ptr - buf);
        }
        append("\r\n");
        return *this;
    }

    HttpRequestBuilder& set_body(const char* body) {
        append("\r\n");
        if (body != nullptr) {
            append(body);
        }
        return *this;
    }

    HttpRequestBuilder& set_body(std::string_view body) {
        append("\r\n");
        if (!body.empty()) {
            append(body.data(), body.length());
        }
        return *this;
    }

    bool is_valid() {
        return is_valid_;
    }

    const char* get_result() const {
        return buffer_;
    }

    size_t get_length() const {
        return current_len_;
    }

private:
    char buffer_[MaxBytes];
    size_t current_len_;
    bool is_valid_;

    void append(const char* str, const size_t len) {
        if (!is_valid_ || str == nullptr) { return; }

        if ((current_len_ + len + 1) > MaxBytes) {
            is_valid_ = false;
            return;
        }

        std::memcpy(buffer_ + current_len_, str, len);
        current_len_ += len;

        buffer_[current_len_] = '\0';
    }

    void append(const char* str) {
        if (!is_valid_ || str == nullptr) { return; }

        size_t len = std::strlen(str);

        append(str, len);
    }
};

#endif // HTTP_REQUEST_BUILDER_HPP