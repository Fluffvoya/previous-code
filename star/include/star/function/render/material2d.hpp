#ifndef STAR_MATERIAL2D_HPP
#define STAR_MATERIAL2D_HPP

#include "star/function/render/color.hpp"
#include "star/function/render/gl_texture2d.hpp"
#include "star/function/render/shader.hpp"
#include "star/resource/resource.hpp"
#include <yaml-cpp/yaml.h>

namespace star {
struct STAR_API Material2D : public Resource {
    Material2D();
    Material2D(const Ref<GLTexture2D> &texture, Shader *shader);
    ~Material2D() override;
    Ref<GLTexture2D> texture{};
    Shader *shader{};
    void use(const mat4 &MVPMatrix, Color &color) const;
    void unuse() const;

    static void starBindFunc();
    static bool checkNode(const YAML::Node &node,
                          const String &obj = "Material2D");
    static Ref<Material2D> createFromFile(StringView path);
};
} // namespace star

#endif // STAR_MATERIAL2D_HPP
