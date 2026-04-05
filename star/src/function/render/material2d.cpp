#include "star/function/render/material2d.hpp"
#include "star/def.hpp"
#include "star/function/filesystem/path.hpp"
#include "star/tool/class_db.hpp"

namespace star {
Material2D::Material2D() = default;

Material2D::Material2D(const Ref<GLTexture2D> &texture, Shader *shader)
    : texture(texture), shader(shader) {}

Material2D::~Material2D() = default;

void Material2D::use(const mat4 &MVPMatrix, Color &color) const {
    shader->use();
    texture->bind();
    shader->setUniformMatrix4fv("MVPMatrix", MVPMatrix);
    shader->setUniform4f("spriteColor", color[0], color[1], color[2], color[3]);
}

void Material2D::unuse() const {
    shader->unuse();
    texture->unbind();
}

void Material2D::starBindFunc() {
    star::ClassDB::structSerialize["star::Ref<Material2D>"].pushBack(
        [](void *ref, YAML::Node &node) {
            auto &refPtr = *static_cast<Ref<Material2D> *>(ref);
            node["name"] = refPtr.getName();
        });
    star::ClassDB::structDeserialize["star::Ref<Material2D>"].pushBack(
        [](void *ref, const YAML::Node &node) {
            auto &refPtr = *static_cast<Ref<Material2D> *>(ref);
            refPtr = Material2D::createFromFile(node["name"].as<String>());
        });
    star::ClassDB::structEditorUI["star::Ref<Material2D>"].pushBack(
        [](const char *name, void *ref) {
            auto &refPtr = *static_cast<Ref<Material2D> *>(ref);
            char buffer[256]{};
            ImGui::InputText("name", buffer, IM_ARRAYSIZE(buffer));
        });
}

bool Material2D::checkNode(const YAML::Node &node, const String &obj) {
    STAR_CHECK_NODE(node, obj, "name");
    STAR_CHECK_NODE(node, obj, "glTexture");
    STAR_CHECK_NODE(node, obj, "shader");
    auto &glTextureNode = node["glTexture"];
    auto &shaderNode = node["shader"];
    GLTexture2D::checkNode(glTextureNode, obj + ".GLTexture2D");
    Shader::checkNode(shaderNode, obj + ".Shader");
    return true;
}

Ref<Material2D> Material2D::createFromFile(StringView path) {
    const auto &path_ = Path::pathConvert(path);
    if (ResourceManager::hasResource(path_)) {
        return ResourceManager::getResource<Material2D>(path_);
    }
    auto node = YAML::LoadFile(path_);
    if (!checkNode(node)) {
        return {};
    }
    YAML::Node glTextureNode = node["glTexture"];
    YAML::Node shaderNode = node["shader"];
    return ResourceManager::emplaceLoadResource<Material2D>(
        path_, GLTexture2D::createFromNode(glTextureNode),
        Shader::createFromNode(shaderNode));
}

} // namespace star