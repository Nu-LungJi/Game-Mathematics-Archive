#include <iostream>
#include "Vector.h"

enum Result { Cast, Parellel, OnPlane, Opposite };
struct Ray {
    Vector3D Origin;
    Vector3D Direction;
    
    Vector3D Get_Coord(const float& Power) { return Origin + Direction * Power; }
};

Vector3D Normalize(Vector3D Vec) {
    return Vec / Vec.Get_Distance();
}

float DotProduct(Vector3D Vec1, Vector3D Vec2) {
    return Vec1.X * Vec2.X + Vec1.Y * Vec2.Y + Vec1.Z * Vec2.Z;
}

Result Intersecion(const Vector3D& O, const Vector3D& D, const Vector3D& N, float d) {
    Normalize(N);
    float NdotO = DotProduct(O, N);
    float NdotD = DotProduct(D, N);
    
    if (NdotD == 0.f) {
        return NdotO == -d ? OnPlane : Parellel;
    }
    else {
        float t = - (NdotO + d) / NdotD;
        return t >= 0 ? Cast : Opposite;
    }
    
    return Cast;
}

int main() {
    // Day 3
    // Normal * Ray + d = 0
    // Ray = O + tD;
    // N * O + t * (N * D) + d = 0
    // t = - (N * O + d) / (N * D)
    
    // 조건	결과
    //(N dot D != 0 | t >= 0)	정상 교차
    //(N dot D != 0 | t < 0)	뒤쪽 교차
    //(N dot D == 0 | N dot O + d != 0)	평행 (법선 벡터와 이루는 각이 90 or -90 == 평면과 평행하다)
    //(N dot D == 0 | N dot O + d == 0)	광선 전체가 평면에 포함
    //{
    //    Vector3D O = {0.f, 0.f, 0.f};
    //    Vector3D D = {1.f, 1.f, 0.f};
    //
    //    Vector3D PlaneNor = {-1.f, 1.f, 0.f};
    //    PlaneNor = Normalize(PlaneNor);
    //    float NO = DotProduct(PlaneNor, O);
    //    float ND = DotProduct(PlaneNor, D);
    //    
    //    if (ND == 0)
    //    {
    //        if (NO != 0) std::cout << "Ray is parallel with Plane" << '\n';
    //        else if (NO == 0) std::cout << "Ray is parallel with Plane and Placed on Plane" << '\n';
    //        return 0;
    //    }
    //    else
    //    {
    //        float t = - NO / ND;
    //        if (t < 0)
    //        {
    //            std::cout << "Ray will not be transaction" <<'\n';
    //            return 0;
    //        }
    //        else
    //        {
    //            std::cout << "Ray will be transaction" <<'\n';
    //        }
    //        
    //        Vector3D Casted = O + D * t;
    //    
    //        std::cout << "t = " << t << ", Casted = { " << Casted.X << ", " << Casted.Y << ", " << Casted.Z << " } " << '\n';
    //    }
    //}
    
    // Day 4
    {
        //std::cout << Intersecion({0.f, 3.f, 0.f}, {1.f, -2.f, 0.f}, {-1.f, 1.f, 0.f}, 0.f) << " \n";
        //std::cout << Intersecion({0.f, 3.f, 0.f}, {2.f, -1.f, 0.f}, {-1.f, 1.f, 0.f}, 0.f) << " \n";
        //std::cout << Intersecion({0.f, 3.f, 0.f}, {1.f, 0.f, 0.f}, {-1.f, 1.f, 0.f}, 0.f) << " \n";
        //std::cout << Intersecion({0.f, 3.f, 0.f}, {1.f, 1.f, 0.f}, {-1.f, 1.f, 0.f}, 0.f) << " \n";
        //std::cout << Intersecion({0.f, 3.f, 0.f}, {-1.f, 1.f, 0.f}, {-1.f, 1.f, 0.f}, 0.f) << " \n";
    }
    
    // Day 5
    {
        std::cout << Intersecion({0.f, 3.f, 0.f}, {1.f, -2.f, 0.f}, {-1.f, 1.f, 0.f}, -2.f) << " \n";
        std::cout << Intersecion({0.f, 3.f, 0.f}, {2.f, -1.f, 0.f}, {-1.f, 1.f, 0.f}, 0.f) << " \n";
        std::cout << Intersecion({0.f, 3.f, 0.f}, {1.f, 0.f, 0.f}, {-1.f, 1.f, 0.f}, 2.f) << " \n";

        std::cout << Intersecion({0.f, 3.f, 0.f}, {1.f, -2.f, 0.f}, {-1.f, 1.f, 0.f}, 0.f) << " \n";
        std::cout << Intersecion({0.f, 5.f, 0.f}, {2.f, -1.f, 0.f}, {-1.f, 1.f, 0.f}, 0.f) << " \n";
        std::cout << Intersecion({2.f, 2.f, 0.f}, {1.f, 0.f, 0.f}, {-1.f, 1.f, 0.f}, 0.f) << " \n";
        std::cout << Intersecion({3.f, 0.f, 0.f}, {1.f, 1.f, 0.f}, {-1.f, 1.f, 0.f}, 0.f) << " \n";
    }
    return 0;
}
