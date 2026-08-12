#pragma once

#include <filesystem>

namespace black_hole::render {

class ShaderProgram {
public:
    ShaderProgram() = default;
    ~ShaderProgram();

    ShaderProgram(const ShaderProgram&) = delete;
    ShaderProgram& operator=(const ShaderProgram&) = delete;
    ShaderProgram(ShaderProgram&& other) noexcept;
    ShaderProgram& operator=(ShaderProgram&& other) noexcept;

    bool load(const std::filesystem::path& vertex,
              const std::filesystem::path& fragment);
    bool loadCompute(const std::filesystem::path& compute);

    void use() const;
    void destroy();
    unsigned int id() const;
    bool valid() const;

private:
    unsigned int program_ = 0;
};

}  // namespace black_hole::render
