#include "star/tool/imgui/imgui.hpp"
// order
#include "data/scene_data.hpp"
#include "detail.hpp"
#include "star/tool/class_db.hpp"

void Detail::draw() {
    ImGui::Begin("Detail");
    switch (status) {
    case Status::UNKNOWN:
        break;
    case Status::ENTITY:
        drawEntity();
        break;
    default:
        break;
    }
    ImGui::End();
}

void Detail::drawEntity() {
    if (_entity) {
        _entity->name.copy(_entityNameInputBuffer,
                           _entity->name.size()); // 复制字符串内容
        _entityNameInputBuffer[_entity->name.size()] = '\0';
        if (ImGui::InputText("Entity name", _entityNameInputBuffer,
                             IM_ARRAYSIZE(_entityNameInputBuffer))) {
            _entity->name = _entityNameInputBuffer;
        }
        ImGui::Separator();
        auto removeElement = _entity->components.end();
        for (auto it = _entity->components.begin();
             it != _entity->components.end(); it++) {
            ImGuiTreeNodeFlags node_flags = ImGuiTreeNodeFlags_SpanAvailWidth;
            if (it->second.isOpen) {
                node_flags |= ImGuiTreeNodeFlags_DefaultOpen;
            }
            it->second.isOpen =
                ImGui::TreeNodeEx(it->first.c_str(), node_flags);
            if (ImGui::BeginPopupContextItem()) {
                if (ImGui::MenuItem("Remove Component")) {
                    removeElement = it;
                }
                ImGui::EndPopup();
            }
            if (it->second.isOpen) {
                star::ClassDB::componentEditorUI[it->first](
                    it->second.component);
                ImGui::TreePop();
            }
        }
        if (removeElement != _entity->components.end()) {
            star::ClassDB::removeComponent[removeElement->first](
                _entity->entity);
            _entity->components.erase(removeElement);
        }

        if (ImGui::Button("Add Component",
                          ImVec2(ImGui::GetContentRegionAvail().x, 0))) {
            _searchQuery[0] = '\0';
            _showAddComponentMenu = !_showAddComponentMenu;
        }
        // 如果菜单需要显示
        if (_showAddComponentMenu) {
            ImGui::BeginChild("Component List", ImVec2(0, 200), true);
            ImGui::InputText("Search", _searchQuery,
                             IM_ARRAYSIZE(_searchQuery));
            // 显示所有组件类型
            for (auto &[k, v] : star::ClassDB::addComponent) {
                // 如果当前项包含搜索词，则显示该项
                if (k.find(_searchQuery) != std::string::npos) {
                    if (ImGui::Selectable(k.c_str())) {
                        _entity->addComponent(k);
                        _showAddComponentMenu = false; // 隐藏菜单
                    }
                }
            }

            ImGui::EndChild();
        }
    }
}

void Detail::setStatus(EntityData *entity) {
    status = Status::ENTITY;
    _entity = entity;
}
