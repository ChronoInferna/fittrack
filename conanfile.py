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

    def configure(self):
        if self.settings.os != "Emscripten":
            self.options["drogon/1.9.14"].with_boost = False
            self.options["drogon/1.9.14"].with_postgres = True

    def requirements(self):
        if self.settings.os != "Emscripten":
            self.requires("drogon/1.9.14")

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
