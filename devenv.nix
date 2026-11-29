{ pkgs, ... }: {

  packages = with pkgs; [
    ninja
    glfw
    glm
    stb
    cmake
    clang-tools
    valgrind
    libnoise
  ];

  languages.cplusplus = {
    enable = true;
    lsp.enable = false;
  };

  tasks = {
    "voxel:setup".exec = "cmake -B build -G Ninja";
    "voxel:setup:debug".exec = "cmake -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug";
    "voxel:build".exec = "cmake --build build";
    "voxel:run" = {
      after = [ "voxel:build" ];
      exec = "./build/VoxelEngine";
    };
  };

  env.STB_INCLUDE_DIR = "${pkgs.stb}/include";
}
