{ pkgs, ... }: {

  packages = with pkgs; [
    ninja
    glfw
    glm
    stb
    cmake
    clang-tools
  ];

  languages.cplusplus = {
    enable = true;
    lsp.enable = false;
  };

  tasks = {
    "voxel:setup".exec = "cmake -B build -G Ninja";
    "voxel:build".exec = "cmake --build build";
    "voxel:run" = {
      after = [ "voxel:build" ];
      exec = "./build/VoxelEngine";
    };
  };

  env.STB_INCLUDE_DIR = "${pkgs.stb}/include";
}
