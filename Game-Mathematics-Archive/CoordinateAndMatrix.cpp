#include <iostream>
#include <numbers>

using namespace std;

struct Vector2D {
    double X, Y;
};

struct Vector3D {
    double X, Y, Z;
};

struct Vector4D {
    double X, Y, Z, W;
};

struct Matrix4x4 {
    double x11, x12, x13, x14;
    double x21, x22, x23, x24;
    double x31, x32, x33, x34;
    double x41, x42, x43, x44;

    // 행렬 * 행렬
   
    
    Matrix4x4 operator*(const Matrix4x4& Mat) const noexcept {
        return {
            // 1번째 행
            x11 * Mat.x11 + x12 * Mat.x21 + x13 * Mat.x31 + x14 * Mat.x41,
            x11 * Mat.x12 + x12 * Mat.x22 + x13 * Mat.x32 + x14 * Mat.x42,
            x11 * Mat.x13 + x12 * Mat.x23 + x13 * Mat.x33 + x14 * Mat.x43,
            x11 * Mat.x14 + x12 * Mat.x24 + x13 * Mat.x34 + x14 * Mat.x44,

            // 2번째 행
            x21 * Mat.x11 + x22 * Mat.x21 + x23 * Mat.x31 + x24 * Mat.x41,
            x21 * Mat.x12 + x22 * Mat.x22 + x23 * Mat.x32 + x24 * Mat.x42,
            x21 * Mat.x13 + x22 * Mat.x23 + x23 * Mat.x33 + x24 * Mat.x43,
            x21 * Mat.x14 + x22 * Mat.x24 + x23 * Mat.x34 + x24 * Mat.x44,

            // 3번째 행
            x31 * Mat.x11 + x32 * Mat.x21 + x33 * Mat.x31 + x34 * Mat.x41,
            x31 * Mat.x12 + x32 * Mat.x22 + x33 * Mat.x32 + x34 * Mat.x42,
            x31 * Mat.x13 + x32 * Mat.x23 + x33 * Mat.x33 + x34 * Mat.x43,
            x31 * Mat.x14 + x32 * Mat.x24 + x33 * Mat.x34 + x34 * Mat.x44,

            // 4번째 행
            x41 * Mat.x11 + x42 * Mat.x21 + x43 * Mat.x31 + x44 * Mat.x41,
            x41 * Mat.x12 + x42 * Mat.x22 + x43 * Mat.x32 + x44 * Mat.x42,
            x41 * Mat.x13 + x42 * Mat.x23 + x43 * Mat.x33 + x44 * Mat.x43,
            x41 * Mat.x14 + x42 * Mat.x24 + x43 * Mat.x34 + x44 * Mat.x44
        };
    }



    // 행렬 * 벡터 (열벡터 방식)
    Vector3D operator*(const Vector3D& Vec) const noexcept {
        return {
            x11 * Vec.X + x12 * Vec.Y + x13 * Vec.Z,
            x21 * Vec.X + x22 * Vec.Y + x23 * Vec.Z,
            x31 * Vec.X + x32 * Vec.Y + x33 * Vec.Z
        };
    }
    
    // 행렬 * 벡터 (열벡터 방식)
    Vector4D operator*(const Vector4D& Vec) const noexcept {
        return {
            x11 * Vec.X + x12 * Vec.Y + x13 * Vec.Z + x14 * Vec.W,
            x21 * Vec.X + x22 * Vec.Y + x23 * Vec.Z + x24 * Vec.W,
            x31 * Vec.X + x32 * Vec.Y + x33 * Vec.Z + x34 * Vec.W,
            x41 * Vec.X + x42 * Vec.Y + x43 * Vec.Z + x44 * Vec.W
        };
    }
};

struct Matrix3x3 {
    double x11, x12, x13;
    double x21, x22, x23;
    double x31, x32, x33;

    // 행렬 * 행렬
    Matrix3x3 operator*(const Matrix3x3& Mat) const noexcept {
        return {
            x11 * Mat.x11 + x12 * Mat.x21 + x13 * Mat.x31,
            x11 * Mat.x12 + x12 * Mat.x22 + x13 * Mat.x32,
            x11 * Mat.x13 + x12 * Mat.x23 + x13 * Mat.x33,

            x21 * Mat.x11 + x22 * Mat.x21 + x23 * Mat.x31,
            x21 * Mat.x12 + x22 * Mat.x22 + x23 * Mat.x32,
            x21 * Mat.x13 + x22 * Mat.x23 + x23 * Mat.x33,

            x31 * Mat.x11 + x32 * Mat.x21 + x33 * Mat.x31,
            x31 * Mat.x12 + x32 * Mat.x22 + x33 * Mat.x32,
            x31 * Mat.x13 + x32 * Mat.x23 + x33 * Mat.x33
        };
    }

    // 행렬 * 벡터 (열벡터 방식)
    Vector3D operator*(const Vector3D& Vec) const noexcept {
        return {
            x11 * Vec.X + x12 * Vec.Y + x13 * Vec.Z,
            x21 * Vec.X + x22 * Vec.Y + x23 * Vec.Z,
            x31 * Vec.X + x32 * Vec.Y + x33 * Vec.Z
        };
    }
    
    bool TryInverse(Matrix3x3& Out) const noexcept
    {
        // 1. 행렬식 계산
        double Det =
            x11 * (x22 * x33 - x23 * x32)
            - x12 * (x21 * x33 - x23 * x31)
            + x13 * (x21 * x32 - x22 * x31);

        // 2. 역행렬 존재 여부 확인
        if (std::abs(Det) < 1e-12)
            return false;

        // 3. 역행렬 계산
        double InvDet = 1.0 / Det;

        Out = {
            (x22 * x33 - x23 * x32) * InvDet,
            (x13 * x32 - x12 * x33) * InvDet,
            (x12 * x23 - x13 * x22) * InvDet,

            (x23 * x31 - x21 * x33) * InvDet,
            (x11 * x33 - x13 * x31) * InvDet,
            (x13 * x21 - x11 * x23) * InvDet,

            (x21 * x32 - x22 * x31) * InvDet,
            (x12 * x31 - x11 * x32) * InvDet,
            (x11 * x22 - x12 * x21) * InvDet
        };

        return true;
    }
};

Matrix3x3 Inverse_Matrix(const Matrix3x3 Mat) {
    return Matrix3x3 {
        Mat.x11, Mat.x21, Mat.x31, 
        Mat.x12, Mat.x22, Mat.x32,
        Mat.x13, Mat.x23, Mat.x33
    };
}

int main() {
    
    // Day 03
    {
        Vector2D Pos = { 5.f, 2.f };
        double Rotation = 90.f;
        double Radian = Rotation * (std::numbers::pi / 180.f);
        Vector3D LocalPosin = {2.f, 0.f, 1.f };
        
        Matrix3x3 RotMat = {
            cosf(Radian), -sinf(Radian), 0.f, 
            sinf(Radian), cosf(Radian), 0.f, 
            0.f, 0.f,1.f
        };
        
        Matrix3x3 PosMat = {
            1.f, 0.f, Pos.X,
            0.f, 1.f, Pos.Y,
            0.f, 0.f, 1.f
        };
        
        Matrix3x3 Combined = PosMat * RotMat;
        Vector3D NewPos = Combined * LocalPosin;
        
        std::cout << NewPos.X << " " << NewPos.Y << '\n';
    }
    
    // Day 4 
    {
        double Rotation = 90.f;
        double Radian = Rotation * (std::numbers::pi / 180.f);
        Matrix3x3 ParentWorldPos = {
            1.f, 0.f, 13.f,
            0.f, 1.f, -1.f,
            0.f, 0.f, 1.f
        };
        Matrix3x3 ParentWorldRot = {
            cosf(Radian), -sinf(Radian), 0.f, 
            sinf(Radian), cosf(Radian), 0.f, 
            0.f, 0.f,1.f
        };
        
        Matrix3x3 TurretWorldPos = {
            1.f, 0.f, 2.f,
            0.f, 1.f, 0.f,
            0.f, 0.f, 1.f
        };
        Matrix3x3 TurretWorldRot = {
            cosf(Radian), -sinf(Radian), 0.f, 
            sinf(Radian), cosf(Radian), 0.f, 
            0.f, 0.f,1.f
        };
        
        Matrix3x3 Combined = ParentWorldPos * ParentWorldRot;
        Matrix3x3 TurretLocal = TurretWorldPos * TurretWorldRot;
        Matrix3x3 TurretWorld = Combined * TurretLocal;
        std::cout << "Turret Pos : " << TurretWorld.x13 << " " << TurretWorld.x23 << '\n';
        
        Matrix3x3 MuzzleWorldPos = {
            1.f, 0.f, 1.f,
            0.f, 1.f, 0.f,
            0.f, 0.f, 1.f
        };
        Matrix3x3 MuzzleWorld = TurretWorld * MuzzleWorldPos;
        std::cout << "Muzzle Pos : " << MuzzleWorld.x13 << " " << MuzzleWorld.x23 << '\n';
    }
    
    // Day 05
    {
        Vector4D Point = {2.0, 0.0, 1.0, 1.0};
        Vector4D Vector = {2.0, 0.0, 0.0, 0.0};
        
        double Rotation = 90.f;
        double Radian = Rotation * (std::numbers::pi / 180.f);
        Matrix4x4 RotMat = {
            cosf(Radian), -sinf(Radian), 0.f, 0.f,
            sinf(Radian), cosf(Radian), 0.f, 0.f,
            0.f, 0.f,1.f, 0.f,
            0.f, 0.f,0.f, 1.f,
        };
        Matrix4x4 PosMat = {
            1.f, 0.f, 0.f, 5.f,
            0.f, 1.f, 0.f, 2.f,
            0.f, 0.f, 1.f, 0.f,
            0.f, 0.f, 0.f, 1.f
        };
        
        Matrix4x4 Combined = PosMat * RotMat;
        
        Vector4D PointResult = Combined * Point;
        Vector4D VectorResult = Combined * Vector;
        
        std::cout << "Point Result : " << PointResult.X << " " << PointResult.Y << " " << PointResult.Z << " " << PointResult.W << '\n';
        std::cout << "Vector Result : " << VectorResult.X << " " << VectorResult.Y << " " << VectorResult.Z << " " << VectorResult.W << '\n';
        
    }
    
    // Day 06
    {
        Vector2D Pos = { 5.f, 2.f };
        double Rotation = 90.f;
        double Radian = Rotation * (std::numbers::pi / 180.f);
        Vector3D LocalPosin = {2.f, 0.f, 1.f };
        
        Matrix3x3 RotMat = {
            cosf(Radian), -sinf(Radian), 0.f, 
            sinf(Radian), cosf(Radian), 0.f, 
            0.f, 0.f,1.f
        };
        
        Matrix3x3 PosMat = {
            1.f, 0.f, Pos.X,
            0.f, 1.f, Pos.Y,
            0.f, 0.f, 1.f
        };
        
        Matrix3x3 Combined = PosMat * RotMat;
        Vector3D NewPos = Combined * LocalPosin;
        
        std::cout << NewPos.X << " " << NewPos.Y << '\n';
        
        Matrix3x3 InverseMat;
        Combined.TryInverse(InverseMat);
        Vector3D Past = InverseMat * NewPos;
        
        std::cout << Past.X << " " << Past.Y << '\n';
    }
    return 0;
}