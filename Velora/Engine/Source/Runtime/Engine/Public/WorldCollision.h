#pragma once

#include "HAL/Platform.h"

namespace ECollisionShape
{
    enum Type
    {
        Line,
        Box,
        Sphere,
        Capsule
    };
};

struct FCollisionShape
{
    ECollisionShape::Type ShapeType;

    union
    {
        struct
        {
            float HalfExtentX;
            float HalfExtentY;
            float HalfExtentZ;
        } Box;

        struct
        {
            float Radius;
        } Sphere;

        struct
        {
            float Radius;
            float HalfHeight;
        } Capsule;
    };

    FCollisionShape()
    {
        ShapeType = ECollisionShape::Line;
    }

    void SetSphere(const float Radius)
    {
        ShapeType = ECollisionShape::Sphere;
        Sphere.Radius = Radius;
    }

    void SetCapsule(const float Radius, const float HalfHeight)
    {
        ShapeType = ECollisionShape::Capsule;
        Capsule.Radius = Radius;
        Capsule.HalfHeight = HalfHeight;
    }

    static FCollisionShape MakeSphere(const float SphereRadius)
    {
        FCollisionShape SphereShape;
        SphereShape.SetSphere(SphereRadius);
        return SphereShape;
    }

    static FCollisionShape MakeCapsule(const float CapsuleRadius, const float CapsuleHalfHeight)
    {
        FCollisionShape CapsuleShape;
        CapsuleShape.SetCapsule(CapsuleRadius, CapsuleHalfHeight);
        return CapsuleShape;
    }
};
