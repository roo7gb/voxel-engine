#pragma once

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <memory>
#include <mutex>
#include <string>

enum COMP_TYPE {
  VERTEX,
  FRAGMENT,
  PROGRAM
};

constexpr std::string_view to_string(COMP_TYPE ct) {
  switch (ct) {
    case COMP_TYPE::FRAGMENT: return "FRAGMENT";
    case COMP_TYPE::VERTEX:   return "VERTEX";
    case COMP_TYPE::PROGRAM:  return "PROGRAM";
  }
  return "UNKNOWN";
}

class Shader {
public:
  unsigned int id;

  Shader(const Shader&) = delete;
  Shader& operator=(const Shader&) = delete;
  Shader(Shader&&) = delete;
  Shader& operator=(Shader&&) = delete;

  static void init(const char* vertexPath, const char* fragmentPath);

  static Shader& getInstance();

  void use() const;

  void setBool(const std::string& name, bool value) const;

  void setInt(const std::string& name, int value) const;

  void setFloat(const std::string& name, float value) const;

  void setVec2(const std::string& name, const glm::vec2& value) const;
  void setVec2(const std::string& name, float x, float y) const;

  void setVec3(const std::string& name, const glm::vec3& value) const;
  void setVec3(const std::string& name, float x, float y, float z) const;

  void setVec4(const std::string& name, const glm::vec4& value) const;
  void setVec4(const std::string& name, float x, float y, float z, float w) const;

  void setMat2(const std::string& name, const glm::mat2& value) const;

  void setMat3(const std::string& name, const glm::mat3& value) const;

  void setMat4(const std::string& name, const glm::mat4& value) const;

private:

  static std::unique_ptr<Shader> instance;
  static std::once_flag initFlag;

  explicit Shader(const char* vertexPath, const char* fragmentPath);

  void checkCompileErrors(GLuint shader, COMP_TYPE type);
};

