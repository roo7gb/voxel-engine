#include <check_gl_err.hpp>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>

void checkGLError(const char* location) {
  GLenum error;

  while ((error = glGetError()) != GL_NO_ERROR) {
    std::cerr << "OpenGL Error at " << location << ": " << error << '\n';
  }
}

