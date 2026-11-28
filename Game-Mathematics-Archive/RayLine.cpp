#include <algorithm>
#include <iostream>
#include <vector>

struct Vector2D final {
    float X, Y;
    Vector2D operator*(const Vector2D& other) const {
        return {this->X * other.X, this->Y * other.Y};
    }
    Vector2D operator*(float param) const {
        return {this->X * param, this->Y * param};
    }
    
    Vector2D operator+(const Vector2D& other) {
        return { X + other.X, Y + other.Y };
    }
    
    Vector2D operator-(const Vector2D& other) {
        return { X - other.X, Y - other.Y };
    }
    Vector2D operator/(const Vector2D& other) {
        return { X / other.X, Y / other.Y };
    }
    
    Vector2D operator/(const float& other) {
        return { X / other, Y / other };
    }
    
    const float Get_Distance() { return std::sqrtf(X * X + Y * Y); }
};

const Vector2D& Normalize(Vector2D Vec)
{
    
    return Vec / Vec.Get_Distance();
}

inline Vector2D operator*(const float& Val, const Vector2D& Vec) {
    return Vec * Val;
}

int main() {
    
    // Day 3
    {
        std::vector<float> t = { -1.f, 0.f, 1.f, 2.f };
        Vector2D A = {0.f, 2.f };
        Vector2D B = { 1.f, -1.f };
        
        for (const auto& Val : t ) {
            Vector2D P = A + Val * B;
            std::cout << "{ " << P.X << ", " << P.Y << " }" << ", ";
        }
        std::cout << '\n';
    }
    
    // Day 4
    {
        Vector2D A = {0.f, 0.f }, B = { 4.f, 0.f }, Q = { 3.f, 2.f };
        Vector2D Ray = B - A;
        float t = (Ray.X * Q.X + Ray.Y * Q.Y) / (Ray.X * Ray.X + Ray.Y * Ray.Y);
        Vector2D Proj = A + Ray * std::clamp(t, 0.f, 1.f);
        
        std::cout << "Projection : { " << Proj.X << ", " << Proj.Y << " }" << '\n';
        
        A = {1.f, 1.f }, B = { 1.f, 1.f };
        Ray = B - A;
        float LengthSq = (Ray.X * Ray.X + Ray.Y * Ray.Y);
        if (LengthSq == 0.f) std::cout << "Projection : { " << A.X << ", " << A.Y << " }" << '\n';
        
        std::cout << "Projection : { " << Proj.X << ", " << Proj.Y << " }" << '\n';
    }
    
    // Day 5
    {
        Vector2D A = {0.f, 0.f }, B = { 4.f, 0.f };
        std::vector<Vector2D> Q = {{-2.f, 1.f }, { 6.f, 1.f }, { 2.f, 1.f } };
        
        for (auto& Val : Q) {
            Vector2D OriginVec = B - A;
            Vector2D Dir = Normalize(OriginVec);
            float Proj = (OriginVec.X * Val.X + OriginVec.Y * Val.Y) / OriginVec.Get_Distance();
            
            Proj = std::max(std::min(Proj, OriginVec.Get_Distance()), 0.f);

            Vector2D ProjPos = Dir * Proj;
            
            std::cout << "{ " << ProjPos.X << ", " << ProjPos.Y << " }" << ", ";
        }
    }
    
    // Day 6
    {
        Vector2D A = {0.f, 0.f }, B = { 4.f, 0.f };
        float Radius = 1.f;
        Vector2D CenterA = {4.f, 1.f};
        Vector2D CenterB = {5.f, 1.f};
        
        Vector2D RayVec = B - A;
        
        float t = (RayVec.X * CenterA.X + RayVec.Y * CenterA.Y) / (RayVec.X * RayVec.X + RayVec.Y * RayVec.Y);

        Vector2D Proj = A + RayVec * std::clamp(t, 0.f, 1.f);
        std::cout << "Distance : " << (CenterA - Proj).Get_Distance() << '\n';
        if ((CenterA - Proj).Get_Distance() <= Radius) std::cout << "CenterA Hit" << '\n';
        
         t = (RayVec.X * CenterB.X + RayVec.Y * CenterB.Y) / (RayVec.X * RayVec.X + RayVec.Y * RayVec.Y);

         Proj = A + RayVec * std::clamp(t, 0.f, 1.f);
        std::cout << "Distance : " << (CenterB - Proj).Get_Distance() << '\n';
        if ((CenterB - Proj).Get_Distance() <= Radius) std::cout << "CenterB Hit" << '\n';
    }
    return 0;
}
