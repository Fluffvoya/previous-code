#ifndef ADGAME_RESOURCE_LOADER_HPP
#define ADGAME_RESOURCE_LOADER_HPP

#include <unordered_map>
#include <string>
#include "src/graphics/texture2d.hpp"
#include "src/graphics/material.hpp"
#include "src/animation/frame_animation_clip.hpp"

enum class ResourceType {
    UNKNOWN = 0,
    IMAGE3,
    IMAGE4,
    AUDIO,
    MATERIAL,
    FRAME_ANIMATION_CLIP,
};

struct Resource {
    uint64_t start{};
    uint64_t size{};
    ResourceType type{ResourceType::UNKNOWN};
};

class ResourceLoader {
public:
    static void load();

    static void unload();

    static Texture2D *loadTexture2D(const std::string &name, bool isLinear = true, bool mipmap = true);

    static Material *loadMaterial(const std::string &name);

    static FrameAnimationClip *loadFrameAnimationClip(const std::string &name);

private:
    static std::unordered_map<std::string, Resource> _resourceList;
    static void *_data;
    static std::unordered_map<std::string, Texture2D> _textureList;
    static std::unordered_map<std::string, Material> _materialList;
    static std::unordered_map<std::string, FrameAnimationClip> _frameAnimationClipList;
};

#endif //ADGAME_RESOURCE_LOADER_HPP
