from conan import ConanFile
from conan.tools.cmake import CMakeToolchain, CMake, cmake_layout, CMakeDeps
from conan.tools.files import save, load

#conan w/ clion tutorial
#https://github.com/conan-io/conan-clion-plugin#using-the-plugin
class fittrackRecipe(ConanFile):
    name = "fittrack"
    version = "0.1.0"
    settings = "os", "compiler", "build_type", "arch"

    requires = (
        "libpqxx/8.0.2",
        "drogon/1.9.13",
    )

    def layout(self):
        cmake_layout(self)

    def package_info(self):
        f = "C:/Qt/6.11.2/wasm_multithread/lib/cmake/Qt6/qt.toolchain.cmake"
        self.conf_info.define("tools.cmake.cmaketoolchain:user_toolchain", [f])

    def generate(self):
        deps = CMakeDeps(self)
        deps.generate()
        tc = CMakeToolchain(self)
        tc.generate()

    def build(self):
        cmake = CMake(self)
        cmake.configure()
        cmake.build()
