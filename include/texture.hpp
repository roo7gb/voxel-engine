#pragma once

class Texture {
public:

  Texture(const char* path);

  Texture(const Texture&) = delete;
  Texture& operator=(const Texture&) = delete;

  void bind(unsigned int slot = 0) const;

  void release();

  unsigned int getID() const;

private:

  unsigned int id = 0;
};

