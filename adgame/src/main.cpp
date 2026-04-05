//#include "application.hpp"
//#include "src/gameobject/game.hpp"
//#include "src/scene/default_scene.hpp"
//
//int main() {
//    Application app("adgame", 960, 540, "defaultScene", defaultScene);
//    app.run();
//    return 0;
//}
#include <iostream>
#include <vector>
#include <cmath>
#include <memory>
#include <unordered_set>
#include <cstdlib>


// 数学工具类
struct Vector2 {
    float x, y;
    Vector2(float x = 0, float y = 0) : x(x), y(y) {}

    Vector2 operator-(const Vector2& other) const {
        return Vector2(x - other.x, y - other.y);
    }
};

struct Matrix2x2 {
    float m[2][2];

    Matrix2x2(float angle = 0) {
        float c = cos(angle);
        float s = sin(angle);
        m[0][0] = c; m[0][1] = -s;
        m[1][0] = s; m[1][1] = c;
    }

    Vector2 operator*(const Vector2& v) const {
        return Vector2(
            m[0][0] * v.x + m[0][1] * v.y,
            m[1][0] * v.x + m[1][1] * v.y
        );
    }
};

// 碰撞体基类
class Collider {
public:
    virtual ~Collider() = default;

    virtual void OnCollisionEnter(Collider* other) {
        std::cout << "Collision Enter!\n";
    }

    virtual Vector2 GetPosition() const = 0;
    virtual Matrix2x2 GetRotationMatrix() const = 0;
    virtual Vector2 GetHalfExtents() const = 0;

    // 分离轴定理(SAT)检测
    static bool CheckObbObbCollision(const Collider* a, const Collider* b) {
        const Vector2 axes[] = {
            a->GetRotationMatrix() * Vector2(1, 0),
            a->GetRotationMatrix() * Vector2(0, 1),
            b->GetRotationMatrix() * Vector2(1, 0),
            b->GetRotationMatrix() * Vector2(0, 1)
        };

        Vector2 delta = b->GetPosition() - a->GetPosition();

        for (const auto& axis : axes) {
            float aProj = ProjectObbOnAxis(a, axis);
            float bProj = ProjectObbOnAxis(b, axis);
            float dot = std::abs(delta.x * axis.x + delta.y * axis.y);

            if (aProj + bProj <= dot) return false;
        }
        return true;
    }

private:
    static float ProjectObbOnAxis(const Collider* collider, const Vector2& axis) {
        Vector2 localX = collider->GetRotationMatrix() * Vector2(1, 0);
        Vector2 localY = collider->GetRotationMatrix() * Vector2(0, 1);

        float projX = collider->GetHalfExtents().x * std::abs(localX.x * axis.x + localX.y * axis.y);
        float projY = collider->GetHalfExtents().y * std::abs(localY.x * axis.x + localY.y * axis.y);

        return projX + projY;
    }
};

namespace std {
    template <>
    struct hash<std::pair<Collider*, Collider*>> {
        size_t operator()(const std::pair<Collider*, Collider*>& p) const {
            return hash<uintptr_t>()(
                    reinterpret_cast<uintptr_t>(p.first) ^
                    reinterpret_cast<uintptr_t>(p.second)
            );
        }
    };
}
// 支持旋转的OBB碰撞体
class BoxCollider : public Collider {
private:
    Vector2 position;
    float rotation; // 弧度
    Vector2 halfExtents;

public:
    BoxCollider(Vector2 pos, float rot, Vector2 size)
        : position(pos), rotation(rot), halfExtents(size.x/2, size.y/2) {}

    Vector2 GetPosition() const override { return position; }
    Matrix2x2 GetRotationMatrix() const override { return Matrix2x2(rotation); }
    Vector2 GetHalfExtents() const override { return halfExtents; }

    void SetPosition(Vector2 pos) { position = pos; }
    void SetRotation(float rot) { rotation = rot; }
};

// 物理系统
class PhysicsSystem {
private:
    std::vector<std::shared_ptr<Collider>> colliders;
    std::unordered_set<std::pair<Collider*, Collider*>> previousPairs;

public:
    void AddCollider(std::shared_ptr<Collider> col) {
        colliders.push_back(col);
    }

    void Update() {
        std::unordered_set<std::pair<Collider*, Collider*>> currentPairs;

        // 检测所有碰撞对
        for (size_t i = 0; i < colliders.size(); ++i) {
            for (size_t j = i + 1; j < colliders.size(); ++j) {
                auto& a = colliders[i];
                auto& b = colliders[j];

                if (Collider::CheckObbObbCollision(a.get(), b.get())) {
                    auto pair = std::make_pair(a.get(), b.get());
                    currentPairs.insert(pair);

                    if (!previousPairs.count(pair)) {
                        a->OnCollisionEnter(b.get());
                        b->OnCollisionEnter(a.get());
                    }
                }
            }
        }

        // 更新碰撞状态
        previousPairs = currentPairs;
    }
};

// 使用示例
int main() {
    PhysicsSystem physics;

    // 创建两个可旋转的碰撞体
    auto box1 = std::make_shared<BoxCollider>(
        Vector2(0, 0), 0.0f, Vector2(2, 2)  // 初始无旋转
    );

    const float M_PI=3.1415926f;
    auto box2 = std::make_shared<BoxCollider>(
        Vector2(3, 0), M_PI/4, Vector2(2, 2) // 旋转45度
    );

    physics.AddCollider(box1);
    physics.AddCollider(box2);

    // 第一次检测（无碰撞）
    physics.Update();

    // 移动并旋转第一个盒子
    box1->SetPosition(Vector2(2, 0));
    box1->SetRotation(M_PI/6); // 旋转30度

    // 第二次检测（发生碰撞）
    physics.Update();

    return 0;
}