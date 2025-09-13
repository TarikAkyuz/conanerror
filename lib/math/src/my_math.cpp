#include "math/my_math.h"

namespace X::Math::Types {


aiMatrix4x4 Matrix4f::toAssimp() const noexcept {
    aiMatrix4x4 result;
    result.a1 = m[0][0]; result.a2 = m[0][1]; result.a3 = m[0][2]; result.a4 = m[0][3];
    result.b1 = m[1][0]; result.b2 = m[1][1]; result.b3 = m[1][2]; result.b4 = m[1][3];
    result.c1 = m[2][0]; result.c2 = m[2][1]; result.c3 = m[2][2]; result.c4 = m[2][3];
    result.d1 = m[3][0]; result.d2 = m[3][1]; result.d3 = m[3][2]; result.d4 = m[3][3];
    return result;
}

void Matrix4f::copyToAssimp(aiMatrix4x4& target) const noexcept {
    target.a1 = m[0][0]; target.a2 = m[0][1]; target.a3 = m[0][2]; target.a4 = m[0][3];
    target.b1 = m[1][0]; target.b2 = m[1][1]; target.b3 = m[1][2]; target.b4 = m[1][3];
    target.c1 = m[2][0]; target.c2 = m[2][1]; target.c3 = m[2][2]; target.c4 = m[2][3];
    target.d1 = m[3][0]; target.d2 = m[3][1]; target.d3 = m[3][2]; target.d4 = m[3][3];
}

void Matrix4f::copyFromAssimp(const aiMatrix4x4& source) noexcept {
    m[0][0] = source.a1; m[0][1] = source.a2; m[0][2] = source.a3; m[0][3] = source.a4;
    m[1][0] = source.b1; m[1][1] = source.b2; m[1][2] = source.b3; m[1][3] = source.b4;
    m[2][0] = source.c1; m[2][1] = source.c2; m[2][2] = source.c3; m[2][3] = source.c4;
    m[3][0] = source.d1; m[3][1] = source.d2; m[3][2] = source.d3; m[3][3] = source.d4;
}

Matrix4f Matrix4f::fromAssimp(const aiMatrix4x4& assimpMat) noexcept {
    return Matrix4f(assimpMat);
}

void Matrix4f::print(bool newline) const {
    for (int i = 0; i < 4; i++) {
        std::printf("[ %5.2f %5.2f %5.2f %5.2f ]\n", m[i][0], m[i][1], m[i][2], m[i][3]);
    }
    if (newline) std::printf("\n");
}

void Matrix4f::printWithName(const char* extra, bool newline) const {
    if (extra) {
        std::printf("======== %s ========\n", extra);
    }
    print(newline);
}

} // namespace X::Math::Types