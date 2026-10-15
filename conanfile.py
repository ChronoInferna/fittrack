from conan import ConanFile
from conan.tools.cmake import CMakeToolchain, CMake, cmake_layout, CMakeDeps
from conan.tools.files import save, load

import re


# conan w/ clion tutorial
# https://github.com/conan-io/conan-clion-plugin#using-the-plugin
class fittrackRecipe(ConanFile):
    name = "fittrack"
    version = "0.1.0"
    settings = "os", "compiler", "build_type", "arch"

    def layout(self):
        cmake_layout(self)

    def package_info(self):
        if self.settings.os == "Emscripten":
            try:
                config_file = load(self, "..\\conan_config.txt")
            except:
                save(self, "conan_config.txt", 'qt_dir:""')
                raise Exception("Could not load config file. Saved a version.")

            qt_dir_match = re.search(config_file, 'qt_dir:"(.*)"')
            assert (
                qt_dir_match is not None
            ), "cannot find qt_dir in conan_config.txt, or file DNE"
            assert size(qt_dir_match.groups()) < 2, "missing file path"
            qt_dir = qt_dir_match.group(1)

            self.conf_info.define("tools.cmake.cmaketoolchain:user_toolchain", qt_dir)

    def requirements(self):
        if self.settings.os != "Emscripten":
            self.requires("libpqxx/8.0.2")
            self.requires("drogon/1.9.13")

    def generate(self):
        deps = CMakeDeps(self)
        deps.generate()
        tc = CMakeToolchain(self)
        tc.variables["CMAKE_CXX_STANDARD"] = "23"
        tc.variables["CMAKE_CXX_STANDARD_REQUIRED"] = "ON"
        tc.generate()

    def build(self):
        cmake = CMake(self)
        cmake.configure()
        cmake.build()
