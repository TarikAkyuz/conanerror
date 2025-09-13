#ifndef MY_MATRIX_4F_H
#define MY_MATRIX_4F_H

#include <cmath>
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <assimp/matrix4x4.h>
#include <assimp/matrix3x3.h>

namespace X::Math::Types {


class Matrix4f {
private:
    float m[4][4];

public:
    constexpr Matrix4f() : m{{0.0f,0.0f,0.0f,0.0f}, {0.0f,0.0f,0.0f,0.0f}, 
                             {0.0f,0.0f,0.0f,0.0f}, {0.0f,0.0f,0.0f,0.0f}} {}
    
    constexpr explicit Matrix4f(float t) noexcept 
                        : m{{t,t,t,t}, {t,t,t,t}, {t,t,t,t}, {t,t,t,t}} {}
    
    constexpr Matrix4f(float a00, float a01, float a02, float a03,
                       float a10, float a11, float a12, float a13,
                       float a20, float a21, float a22, float a23,
                       float a30, float a31, float a32, float a33) noexcept
                        : m{{a00, a01, a02, a03}, 
                            {a10, a11, a12, a13}, 
                            {a20, a21, a22, a23}, 
                            {a30, a31, a32, a33}} {}
    
    
    // Assimp constructors
    explicit Matrix4f(const aiMatrix4x4& AssimpMatrix) noexcept {
        m[0][0] = AssimpMatrix.a1; m[0][1] = AssimpMatrix.a2; 
        m[0][2] = AssimpMatrix.a3; m[0][3] = AssimpMatrix.a4;
        m[1][0] = AssimpMatrix.b1; m[1][1] = AssimpMatrix.b2; 
        m[1][2] = AssimpMatrix.b3; m[1][3] = AssimpMatrix.b4;
        m[2][0] = AssimpMatrix.c1; m[2][1] = AssimpMatrix.c2; 
        m[2][2] = AssimpMatrix.c3; m[2][3] = AssimpMatrix.c4;
        m[3][0] = AssimpMatrix.d1; m[3][1] = AssimpMatrix.d2; 
        m[3][2] = AssimpMatrix.d3; m[3][3] = AssimpMatrix.d4;
    }
    
    explicit Matrix4f(const aiMatrix3x3& AssimpMatrix) noexcept {
        m[0][0] = AssimpMatrix.a1; m[0][1] = AssimpMatrix.a2; 
        m[0][2] = AssimpMatrix.a3; m[0][3] = 0.0f;
        m[1][0] = AssimpMatrix.b1; m[1][1] = AssimpMatrix.b2; 
        m[1][2] = AssimpMatrix.b3; m[1][3] = 0.0f;
        m[2][0] = AssimpMatrix.c1; m[2][1] = AssimpMatrix.c2; 
        m[2][2] = AssimpMatrix.c3; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; 
        m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
    

    // Assimp conversions
    [[nodiscard]] aiMatrix4x4 toAssimp() const noexcept;
    void copyToAssimp(aiMatrix4x4& target) const noexcept;
    void copyFromAssimp(const aiMatrix4x4& source) noexcept;
    static Matrix4f fromAssimp(const aiMatrix4x4& assimpMat) noexcept;
    void print(bool newline = true) const;
    void printWithName(const char* extra = nullptr, bool newline = true) const;
};

} // namespace X::Math::Types

#endif // MY_MATRIX_4F_H