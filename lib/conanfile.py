from conan import ConanFile
from conan.tools.cmake import CMake, CMakeDeps, CMakeToolchain


class TrashConanFile(ConanFile):
    name = "trash"
    version = "1.0.0"

    settings = "os", "compiler", "build_type", "arch"
    options = {
        "shared": [True, False],
        "fPIC": [True, False]
    }

    default_options = {
        "shared": True,
        "fPIC": True
    }

    exports_sources = "CMakeLists.txt", "math/*"

    def requirements(self):
        self.requires("assimp/5.4.3", headers=True, libs=True)

    def configure(self):
        # CRITICAL: Force Assimp to be built as shared library for faster linking
        self.options["assimp"].shared = True
        
        # Optional: Configure other libraries as shared too for consistency
        # self.options["glew"].shared = True
        # self.options["freeglut"].shared = True
        
        # Debug output to confirm our settings
        self.output.info("=== LIBRARY CONFIGURATION ===")
        self.output.info(f"Assimp shared: {self.options['assimp'].shared}")
        self.output.info("==============================")

    def generate(self):
        # Generate CMake toolchain with our configuration
        tc = CMakeToolchain(self)
        tc.generate()
        
        # Generate dependency information
        deps = CMakeDeps(self)
        deps.generate()

    def build(self):
        cmake = CMake(self)
        cmake.configure()
        cmake.build()
        
    # Optional: Add method to display build information
    def build_info(self):
        self.output.info("=== BUILD CONFIGURATION ===")
        for require, dependency in self.dependencies.items():
            self.output.info(f"{require}: {dependency.ref}")
        self.output.info("============================")


    def package(self):
        cmake = CMake(self)
        cmake.install()
    
    def package_info(self):
        self.cpp_info.set_property("cmake_file_name", "t_trash")
        self.cpp_info.set_property("cmake_target_name", "T::Trash")

        self.cpp_info.components["math"].includedirs = ["include"]
        self.cpp_info.components["math"].libs = ["x_math_types"]
        self.cpp_info.components["math"].requires = ["assimp::assimp"]

