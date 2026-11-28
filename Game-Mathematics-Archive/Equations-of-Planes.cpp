#include <charconv>
#include <iostream>
#include <vector>

struct Vector3D final {
    float X, Y, Z;
    
    const Vector3D& operator+(const Vector3D& other) noexcept {
        return { X + other.X, Y + other.Y, Z + other.Z };
    }
    const Vector3D& operator-(const Vector3D& other) noexcept {
        return { X - other.X, Y - other.Y, Z - other.Z };
    }
    const Vector3D& operator*(const Vector3D& other) noexcept {
        return { X * other.X, Y * other.Y, Z * other.Z };
    }
    const Vector3D& operator*(const float& other) noexcept {
        return { X * other, Y * other, Z * other };
    }
    
    const float Get_Distance() { return std::sqrtf(X*X + Y*Y + Z*Z); }
};

Vector3D CrossProduct(Vector3D Vec1, Vector3D Vec2) {
    return {
        Vec1.Y * Vec2.Z - Vec2.Y * Vec1.Z,
        Vec1.Z * Vec2.X - Vec2.Z * Vec1.X,
        Vec1.X * Vec2.Y - Vec2.X * Vec1.Y
    };
}

float DotProduct(Vector3D Vec1, Vector3D Vec2) {
    return Vec1.X * Vec2.X + Vec1.Y * Vec2.Y + Vec1.Z * Vec2.Z;
}

Vector3D Normalize(Vector3D Vec) {
    const float Distance = Vec.Get_Distance();
    return { Vec.X / Distance, Vec.Y / Distance, Vec.Z / Distance };
}

int main() {
    // Day 3
    {
        Vector3D A = {0.f, 0.f, 0.f}, B = {0.f, 0.f, 2.f}, C = {2.f, 2.f, 0.f};
        Vector3D D = {0.f, 0.f, 4.f};
        
        Vector3D AB = B - A;
        Vector3D AC = C - A;
        Vector3D AD = D - A;
        
        Vector3D CPResult = CrossProduct(AB, AC);
        if (CPResult.Get_Distance() == 0.f) {
            std::cout << "Distance cannot be Zero." << '\n';
            return 0;
        }
        
        Vector3D Nor = Normalize(CPResult);
        std::cout << Nor.X << ", " << Nor.Y << ", " << Nor.Z << ", " << '\n';
        
        // Nor = (−0.707,0.707,0)
        // Nor.X * (X - 0.f) + Nor.Y * (Y - 0.f) + Nor.Z * (Z - 0.f) = 0;
        // Nor.X * X + Nor.Y * Y = 0
    }
    
    // Day 4
    {
        Vector3D A = {2.f, 3.f, 0.f}, B = {2.f, 1.f, 0.f}, C = {2.f, 2.f, 0.f};
        
        Vector3D P = {3.f, 3.f, 0.f }; // 평면 위 임의의 점.
        
        Vector3D PtoD = C - P;
        Vector3D PlaneNormal = { -1.f, 1.f, 0.f };
        
        float Distance = DotProduct(PtoD, PlaneNormal) / PlaneNormal.Get_Distance();
        std::cout << "Distance : " << Distance << '\n';
        // Plane y−x=0 ~ Normal = {-1.f, +1.f, 0.f}
    }
    
    // Day 5
    {
        Vector3D A = {1.f, 1.f, 0.f };
        
        Vector3D P = {2.f, 3.f, 0.f };
        Vector3D PlaneNormal = {-1.f, 1.f, 0.f};
        
        Vector3D PA = A - P;
        float Distance = DotProduct(PlaneNormal, PA) / PlaneNormal.Get_Distance();
        PlaneNormal = Normalize(PlaneNormal) * Distance;
        Vector3D ShortPoint = P + PlaneNormal;
        Vector3D DownPoint = P;
        DownPoint.Y = DownPoint.X;
        
        std::cout << "{ " << ShortPoint.X << ", " << ShortPoint.Y << ", " << ShortPoint.Z << " }" << '\n';
        std::cout << "{ " << DownPoint.X << ", " << DownPoint.Y << ", " << DownPoint.Z << " }" << '\n';
        std::cout << "Distance to ShortPoint : " << std::fabsf(Distance) << '\n';
        
        Vector3D Temp = P - DownPoint;
        Distance = Temp.Get_Distance();
        std::cout << "Distance to DownPoint : " << Distance << '\n';
    }
    
    // Day 6
    {
        // -X + Y - 1 = 0 ~ Y = X + 1
        Vector3D A = {0.f, 3.f, 0.f};
        const float Power = -1.f; // 1.f, 2.f, -1.f
        Vector3D Normal = {-1.f, 1.f, 0.f};
        Normal = Normal * Power;
        
        Vector3D P = {0.f, 1.f, 0.f};
        
        Vector3D PA = A - P;
        float Distance = DotProduct(Normal , PA) / Normal.Get_Distance();
        
        std::cout << "Power Distance : " << Distance << '\n';
    }
    return 0;
}