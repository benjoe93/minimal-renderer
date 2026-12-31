#include "Inspector.h"
#include "vendor/imgui/imgui.h"

bool Inspector::AddInt(const char* label, int& value) {
    return ImGui::InputInt(label, &value);
}

bool Inspector::AddFloat(const char* label, float& value) {
    return ImGui::InputFloat(label, &value);
}

bool Inspector::AddDrag(const char* label, int& value, const int min, const int max) {
    return ImGui::DragInt(label, &value, 1.0f, min, max);
}

bool Inspector::AddDrag(const char* label, float& value, const float min, const float max, const float speed) {
    return ImGui::DragFloat(label, &value, speed, min, max);
}

bool Inspector::AddDrag(const char* label, glm::vec2& value, const float min, const float max, const float speed) {
    return ImGui::DragFloat2(label, glm::value_ptr(value), speed, min, max);
}

bool Inspector::AddDrag(const char* label, glm::vec3& value, const float min, const float max, const float speed) {
    return ImGui::DragFloat3(label, glm::value_ptr(value), speed, min, max);
}

bool Inspector::AddColor(const char* label, glm::vec3& value) {
    return ImGui::ColorEdit3(label, glm::value_ptr(value));
}

bool Inspector::AddColor(const char* label, glm::vec4& value) {
    return ImGui::ColorEdit4(label, glm::value_ptr(value));
}

bool Inspector::AddCombo(const char* label, int& current, const char* const* items, const int count) {
    return ImGui::Combo(label, &current, items, count);
}

bool Inspector::BeginGroup(const char* label) {
    return ImGui::TreeNodeEx(label, ImGuiTreeNodeFlags_DefaultOpen);
}

void Inspector::EndGroup() {
    ImGui::TreePop();
}
