from conan import ConanFile
from conan.tools.cmake import CMake, CMakeDeps, CMakeToolchain

class MainTestConanFile(ConanFile):
    name = "main_test"
    version = "1.0.0"

    settings = "os", "compiler", "build_type", "arch"
    
    def requirements(self):
        self.requires("trash/1.0.0", headers=True, libs=True)

    def generate(self):
        tc = CMakeToolchain(self)
        tc.generate()
        deps = CMakeDeps(self)
        deps.generate()
    
    def build(self):
        cmake = CMake(self)
        cmake.configure()
        cmake.build()

