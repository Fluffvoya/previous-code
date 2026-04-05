#include "star/tool/imgui/imgui.hpp"
// order
#include "../data/scene_data.hpp"
#include "hierarchy.hpp"

Hierarchy::Hierarchy(Detail *detail) : _bindDetail(detail) {}

void Hierarchy::draw(SceneData *scene) {
    ImGui::Begin("Hierarchy");
    if (scene) {
        auto removeIt = scene->getFolders().end();
        for (auto it = scene->getFolders().begin();
             it != scene->getFolders().end(); it++) {
            auto &k = it->first;
            auto &v = it->second;
            ImGuiTreeNodeFlags node_flags = ImGuiTreeNodeFlags_SpanAvailWidth;
            if (v.isOpen) {
                node_flags |= ImGuiTreeNodeFlags_DefaultOpen;
            }
            v.isOpen = ImGui::TreeNodeEx(k.c_str(), node_flags);
            if (ImGui::BeginPopupContextItem()) {
                if (ImGui::MenuItem("New Entity")) {
                    scene->addEntity(k, "NewEntity");
                }
                if (ImGui::MenuItem("Remove Folder")) {
                    for (auto &item : v.entities) {
                        scene->_scene.removeEntity(item.name);
                    }
                    removeIt = it;
                }
                ImGui::EndPopup();
            }
            if (v.isOpen) {
                for (int i = 0; i < v.entities.size(); i++) {
                    if (ImGui::Selectable(v.entities[i].name.c_str())) {
                        _index = i;
                        _folder = &v;
                        if (_bindDetail) {
                            _bindDetail->setStatus(getFocusEntity());
                        }
                    }
                    if (ImGui::BeginPopupContextItem("entities")) {
                        if (ImGui::MenuItem("Remove Entity")) {
                            if (i == _index) {
                                _index = -1;
                                _folder = nullptr;
                            } else if (i < _index) {
                                _index -= 1;
                            }
                            scene->removeEntity(k, i);
                        }
                        ImGui::EndPopup();
                    }
                }
                ImGui::TreePop();
            }
        }
        if (removeIt != scene->getFolders().end()) {
            scene->getFolders().erase(removeIt);
        }
        if (ImGui::Button("Add Folder",
                          ImVec2(ImGui::GetContentRegionAvail().x, 0))) {
            _searchQuery[0] = '\0';
            _showAddFolderMenu = !_showAddFolderMenu;
        }
        // 如果菜单需要显示
        if (_showAddFolderMenu) {
            ImGui::InputText("##", _searchQuery, IM_ARRAYSIZE(_searchQuery));
            ImGui::SameLine();
            if (ImGui::Button("Add")) {
                scene->addFolder(_searchQuery);
                _showAddFolderMenu = false;
            }
        }
    }
    ImGui::End();
}

EntityData *Hierarchy::getFocusEntity() {
    if (_index >= 0 && _index < _folder->entities.size()) {
        return &_folder->entities[_index];
    }
    return nullptr;
}
