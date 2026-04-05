#include "pack.hpp"
#include <vector>
#include <fstream>
#include <filesystem>
#include <iostream>
#include <unordered_map>

#define STB_IMAGE_IMPLEMENTATION

#include "stb_image.h"
#include <zstd.h>

namespace fs = std::filesystem;

static std::string getFileType(const std::string &filePath) {
    std::filesystem::path path(filePath);
    std::string extension = path.extension().string(); // 获取文件扩展名，带点（例如 .png）

    // 使用一个 map 来映射扩展名到文件类型
    static const std::unordered_map<std::string, std::string> fileTypes = {
            {".png", "image"},
            {".jpg", "image"},
            {".jpeg", "image"},
            {".bmp", "image"},
            {".mp3", "audio"},
            {".wav", "audio"},
            {".ogg", "audio"},
            {".txt", "text"},
            {".mat", "material"},
            {".frameclip", "frameAnimationClip"}
            // 可以根据需要添加更多的扩展名和类型
    };

    // 查找扩展名对应的类型
    auto it = fileTypes.find(extension);
    if (it != fileTypes.end()) {
        return it->second;
    }
    return "Unknown"; // 未知类型
}

static std::vector<std::string> listFilesRecursively(const std::string &directory) {
    std::vector<std::string> result;

    try {
        // 遍历目录及其子目录
        for (const auto &entry: fs::recursive_directory_iterator(directory)) {
            // 只处理常规文件，不处理目录
            if (fs::is_regular_file(entry)) {
                // 获取相对于 `directory` 目录的相对路径
                std::string relativePath = fs::relative(entry.path(), directory).generic_string();
                result.push_back(relativePath);
            }
        }
    } catch (const std::exception &e) {
        std::cerr << "Error: " << e.what() << std::endl;
    }

    return result;
}

static void pushInt(std::vector<unsigned char> &data, int val) {
    data.push_back((val >> 24) & 0xFF); // 最高字节
    data.push_back((val >> 16) & 0xFF); // 最高字节
    data.push_back((val >> 8) & 0xFF); // 最高字节
    data.push_back(val & 0xFF); // 最高字节
}

static void compressData(const std::vector<unsigned char> &inputData, const std::string &path) {
    // 获取压缩后的最大大小
    size_t compressedSize = ZSTD_compressBound(inputData.size());

    // 为压缩数据分配空间
    std::vector<unsigned char> compressedData(compressedSize);

    // 执行压缩
    compressedSize = ZSTD_compress(compressedData.data(), compressedData.size(), inputData.data(), inputData.size(), 1);

    // 如果压缩失败，返回
    if (ZSTD_isError(compressedSize)) {
        std::cerr << "Compression error: " << ZSTD_getErrorName(compressedSize) << std::endl;
        return;
    }

    // 调整压缩后的大小
    compressedData.resize(compressedSize);

    // 打开输出文件
    std::ofstream outputFile(path, std::ios::binary);
    if (!outputFile.is_open()) {
        std::cerr << "Failed to open file: " << path << std::endl;
        return;
    }

    // 将压缩后的数据写入文件
    outputFile.write(reinterpret_cast<const char *>(compressedData.data()),
                     static_cast<std::streamsize>(compressedData.size()));

    // 关闭文件
    outputFile.close();

    std::cout << "Compressed data saved to: " << path << std::endl;
}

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

void pack(const std::string &resourcePath, const std::string &output) {
    auto resourceDirectory = listFilesRecursively(resourcePath);
    std::vector<unsigned char> data;
    std::vector<Resource> resourceList;
    // 内存对齐边界，8字节
    const size_t alignment = 8;
    for (auto &item: resourceDirectory) {
        std::cout << "compress " << item << std::endl;
        if (getFileType((fs::path(resourcePath) / item).string()) == "image") {
            int width, height, channels;
            unsigned char *img = stbi_load((fs::path(resourcePath) / item).string().c_str(), &width, &height,
                                           &channels, 0);
            uint64_t start = data.size();
            uint64_t size = width * height * channels;
            //先将文件信息储存起来
            if (channels <= 3) {
                resourceList.push_back(
                        {start, size + 3 * sizeof(int), ResourceType::IMAGE3});
            } else {
                resourceList.push_back(
                        {start, size + 3 * sizeof(int), ResourceType::IMAGE4});
            }
            pushInt(data, width);
            pushInt(data, height);
            pushInt(data, channels);
            data.insert(data.end(), img, img + size);
            stbi_image_free(img);
            uint64_t alignmentSize = alignment - ((size + 3 * sizeof(int)) % alignment);
            data.resize(data.size() + alignmentSize);
            auto a = data.size();
        } else if (getFileType((fs::path(resourcePath) / item).string()) == "material") {
            std::fstream file(fs::path(resourcePath) / item);
            if (!file.is_open()) {
                std::cerr << "无法打开文件!" << std::endl;
            }
            std::ostringstream oss;
            oss << file.rdbuf(); // 读取整个文件到ostringstream对象
            std::string content = oss.str();
            file.close();
            resourceList.push_back({data.size(), content.size(), ResourceType::MATERIAL});
            for (char c: content) {
                data.push_back(static_cast<unsigned char>(c));
            }
            uint64_t alignmentSize = alignment - (content.size() % alignment);
            data.resize(data.size() + alignmentSize);
        } else if (getFileType((fs::path(resourcePath) / item).string()) == "frameAnimationClip") {
            std::fstream file(fs::path(resourcePath) / item);
            if (!file.is_open()) {
                std::cerr << "无法打开文件!" << std::endl;
            }
            std::ostringstream oss;
            oss << file.rdbuf(); // 读取整个文件到ostringstream对象
            std::string content = oss.str();
            file.close();
            resourceList.push_back({data.size(), content.size(), ResourceType::FRAME_ANIMATION_CLIP});
            for (char c: content) {
                data.push_back(static_cast<unsigned char>(c));
            }
            uint64_t alignmentSize = alignment - (content.size() % alignment);
            data.resize(data.size() + alignmentSize);
        }
    }
    compressData(data, (fs::path(output) / "pkg").string());

    // 创建一个输出文件流对象，用于打开文件
    std::ofstream outFile(fs::path(output) / "pkg.index");

    if (!outFile.is_open()) {
        std::cerr << "Can not open file" << std::endl;
    }
    for (auto i = 0; i < resourceList.size(); i++) {
        outFile << resourceDirectory[i] << std::endl;  // 写入内容到文件
        outFile << resourceList[i].start << std::endl;
        outFile << resourceList[i].size << std::endl;
        outFile << static_cast<int>(resourceList[i].type) << std::endl;
    }
    outFile.close();  // 关闭文件
}