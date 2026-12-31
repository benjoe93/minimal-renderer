#pragma once
#include <glm/gtc/type_ptr.hpp>

class Inspector {
public:
    static bool AddInt(const char* label, int& value);

    static bool AddFloat(const char* label, float& value);

    static bool AddDrag(const char* label, int& value, int min = 0, int max = 1);

    static bool AddDrag(const char* label, float& value, float min = 0.0f, float max = 1.0f, float speed = 0.01f);

    static bool AddDrag(const char* label, glm::vec2& value, float min = 0.0f, float max = 1.0f, float speed = 0.01f);

    static bool AddDrag(const char* label, glm::vec3& value, float min = 0.0f, float max = 1.0f, float speed = 0.01f);

    static bool AddColor(const char* label, glm::vec3& value);

    static bool AddColor(const char* label, glm::vec4& value);

    static bool AddCombo(const char* label, int& current, const char* const* items, int count);

    template <typename F>
    static void Group(const char* label, F&& contents) {
        if (BeginGroup(label)) {
            contents();
            EndGroup();
        }
    }

private:
    static bool BeginGroup(const char* label);

    static void EndGroup();
};
