#include "resource_loader.hpp"
#include "src/error/printer.hpp"
#include <zstd.h>
#include <fstream>
#include <iostream>
#include <sstream>
#include <algorithm>
#include <glm/glm.hpp>
#include <regex>

std::unordered_map<std::string, Resource> ResourceLoader::_resourceList;
std::unordered_map<std::string, Texture2D> ResourceLoader::_textureList;
std::unordered_map<std::string, Material> ResourceLoader::_materialList;
std::unordered_map<std::string, FrameAnimationClip> ResourceLoader::_frameAnimationClipList;

void *ResourceLoader::_data{};

struct MaterialData {
    std::string texture{};
    std::string shader{};
    glm::vec4 color{};
};

struct FrameAnimationClipData {
    uint32_t FPS{};
    std::vector<std::string> frameList{};
};

static MaterialData parseMaterial(const std::string &input) {
    MaterialData material;
    std::regex textureRegex("texture\\s*=\\s*\"([^\"]+)\"");
    std::regex shaderRegex("shader\\s*=\\s*\"([^\"]+)\"");
    std::regex colorRegex(R"(color\s*=\s*\{([^}]+)\})");
    std::smatch match;

    if (std::regex_search(input, match, textureRegex)) {
        material.texture = match[1];
    }
    if (std::regex_search(input, match, shaderRegex)) {
        material.shader = match[1];
    }
    if (std::regex_search(input, match, colorRegex)) {
        std::stringstream ss(match[1]);
        float r, g, b, a;
        char comma;
        ss >> r >> comma >> g >> comma >> b >> comma >> a;
        material.color = glm::vec4(r, g, b, a);
    }
    return material;
}

static FrameAnimationClipData parseFrameAnimationClip(const std::string& input) {
    FrameAnimationClipData result;

    // 解析FPS
    std::regex fps_pattern(R"(FPS=(\d+))");
    std::smatch fps_match;
    if (std::regex_search(input, fps_match, fps_pattern) && fps_match.size() > 1) {
        result.FPS = static_cast<uint32_t>(std::stoi(fps_match[1]));
    } else {
        throw std::runtime_error("Invalid FPS format");
    }

    // 解析frame_list
    std::regex list_pattern(R"(frame_list\s*=\s*\[([\s\S]*?)\])");
    std::smatch list_match;
    if (std::regex_search(input, list_match, list_pattern) && list_match.size() > 1) {
        std::string content = list_match[1];
        std::regex path_pattern(R"(\"((?:[^\"\\]|\\.)*)\")");

        auto begin = std::sregex_iterator(content.begin(), content.end(), path_pattern);
        auto end = std::sregex_iterator();
        for (; begin != end; ++begin) {
            result.frameList.push_back((*begin)[1]);
        }
    } else {
        throw std::runtime_error("Invalid frame_list format");
    }

    return result;
}

static void *decompress(const std::string &path) {
    // 读取压缩文件
    std::ifstream inputFile(path, std::ios::binary);
    if (!inputFile.is_open()) {
        eprint("Error: Failed to open file ", path);
        return nullptr;
    }

    // 获取文件大小
    inputFile.seekg(0, std::ios::end);
    size_t compressedSize = inputFile.tellg();
    inputFile.seekg(0, std::ios::beg);
    // 读取压缩数据到内存中
    auto *compressedData = new unsigned char[compressedSize];
    inputFile.read(reinterpret_cast<char *>(compressedData), static_cast<std::streamsize>(compressedSize));
    inputFile.close();

    // 获取解压后的数据大小
    size_t decompressedSize = ZSTD_getFrameContentSize(compressedData, compressedSize);

    if (decompressedSize == ZSTD_CONTENTSIZE_ERROR) {
        eprint("Error: Invalid compressed data format.");
        delete[] compressedData;
        return nullptr;
    } else if (decompressedSize == ZSTD_CONTENTSIZE_UNKNOWN) {
        eprint("Error: Could not determine decompressed size.");
        delete[] compressedData;
        return nullptr;
    }

    // 分配内存以存储解压后的数据
    void *decompressedData = malloc(decompressedSize);
    if (decompressedData == nullptr) {
        eprint("Error: Memory allocation failed for decompressed data!");
        delete[] compressedData;
        return nullptr;
    }

    // 解压数据
    size_t result = ZSTD_decompress(decompressedData, decompressedSize, compressedData, compressedSize);

    if (ZSTD_isError(result)) {
        eprint("Error: Decompression failed: ", ZSTD_getErrorName(result));
        free(decompressedData);
        decompressedData = nullptr;
    }

    // 清理并返回解压后的数据
    delete[] compressedData;
    return decompressedData;
}

static int byteToInt(const uint8_t *data) {
    // 按大端序将字节合并为 int
    uint32_t num = 0;
    num |= static_cast<uint32_t>(data[0]) << 24; // 最高字节（大端第一个字节）
    num |= static_cast<uint32_t>(data[1]) << 16;
    num |= static_cast<uint32_t>(data[2]) << 8;
    num |= static_cast<uint32_t>(data[3]);        // 最低字节（大端最后一个字节）
    // 转换为有符号 int（假设原数据是 int）
    int recoveredNum = static_cast<int>(num);
    return recoveredNum;
}

void ResourceLoader::load() {
    //读取索引文件
    std::ifstream file("pkg.index");
    if (!file) {
        eprint("文件打开失败！");
        return;
    }
    std::string line;
    std::string name;
    while (std::getline(file, line)) {
        //若为空字符
        if (std::all_of(line.begin(), line.end(), [](unsigned char c) { return std::isspace(c); })) {
            break;
        }
        Resource resource;
        name = line;
        // 第二行：start
        if (!std::getline(file, line)) break;
        std::istringstream(line) >> resource.start;
        // 第三行：size
        if (!std::getline(file, line)) break;
        std::istringstream(line) >> resource.size;
        // 第四行：type
        if (!std::getline(file, line)) break;
        int typeInt;
        std::istringstream(line) >> typeInt;
        resource.type = static_cast<ResourceType>(typeInt);
        // 将读取到的 Resource 添加到数组中
        _resourceList[name] = resource;
    }
    file.close();
    //读取数据文件
    _data = decompress("pkg");
}

void ResourceLoader::unload() {
    free(_data);
}

Texture2D *ResourceLoader::loadTexture2D(const std::string &name, bool isLinear, bool mipmap) {
    auto texIter = _textureList.find(name);
    if (texIter != _textureList.end()) {
        return &texIter->second;
    }
    auto resIter = _resourceList.find(name);
    if (resIter == _resourceList.end()) {
        eprint("Can not find texture2d:", name);
        return nullptr;
    }
    auto ptr = static_cast<uint8_t *>(_data) + resIter->second.start;
    auto &result = _textureList[name];
    result.width = byteToInt(ptr);
    result.height = byteToInt(ptr + sizeof(int));
    result.channels = byteToInt(ptr + 2 * sizeof(int));
    result._data = ptr + 3 * sizeof(int);
    if (result._data) {
        result.size = result.width * result.height * result.channels;
    } else {
        eprint("Failed to load Texture2D: {}", name);
    }

    glGenTextures(1, &result._textureID);
    glBindTexture(GL_TEXTURE_2D, result._textureID);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    if (mipmap && isLinear) {
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER,
                        GL_LINEAR_MIPMAP_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    } else if (mipmap) {
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER,
                        GL_NEAREST_MIPMAP_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    } else if (isLinear) {
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    } else {
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    }
    if (result.channels == 4) {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, result.width, result.height,
                     0, GL_RGBA, GL_UNSIGNED_BYTE, result._data);
    } else if (result.channels == 3) {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, result.width, result.height, 0,
                     GL_RGB, GL_UNSIGNED_BYTE, result._data);
    }
    if (mipmap) {
        glGenerateMipmap(GL_TEXTURE_2D);
    }
    return &result;
}

Material *ResourceLoader::loadMaterial(const std::string &name) {
    auto matIter = _materialList.find(name);
    if (matIter != _materialList.end()) {
        return &matIter->second;
    }
    auto resIter = _resourceList.find(name);
    if (resIter == _resourceList.end()) {
        eprint("Can not find material:", name);
        return nullptr;
    }
    auto &result = _materialList[name];

    int8_t *ptr = static_cast<int8_t *>(_data) + resIter->second.start;
    std::string str(reinterpret_cast<const char *>(ptr), resIter->second.size);
    auto ret = parseMaterial(str);
    result.shader = &ShaderLibrary::defaultShader();
    result.texture = loadTexture2D(ret.texture, false);
    result.color = ret.color;
    return &result;
}

FrameAnimationClip *ResourceLoader::loadFrameAnimationClip(const std::string &name) {
    auto facIter = _frameAnimationClipList.find(name);
    if (facIter != _frameAnimationClipList.end()) {
        return &facIter->second;
    }
    auto resIter = _resourceList.find(name);
    if (resIter == _resourceList.end()) {
        eprint("Can not find frame animation clip:", name);
        return nullptr;
    }
    auto &result = _frameAnimationClipList[name];

    int8_t *ptr = static_cast<int8_t *>(_data) + resIter->second.start;
    std::string str(reinterpret_cast<const char *>(ptr), resIter->second.size);
    auto ret = parseFrameAnimationClip(str);
    result.FPS = ret.FPS;
    for (auto &item: ret.frameList) {
        auto material = loadMaterial(item);
        if (material) {
            result.frameList.push_back(material);
        }
    }
    return &result;
}
