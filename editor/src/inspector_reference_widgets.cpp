#include "editor/inspector_reference_widgets.h"

#include "imgui.h"

#include <cfloat>

namespace inspector::widgets {
namespace {
const char *FindEntityName(const hierarchy::HierarchyViewModel &viewModel,
                           entity::EntityType type, entity::EntityId id) {
  const auto *items = viewModel.FindProjectItems(type);

  if (items != nullptr) {
    for (const hierarchy::HierarchyItem &item : *items) {
      if (item.id == id) {
        return item.name.c_str();
      }
    }
  }

  return "Missing entity";
}
} // namespace

void DrawUnsigned(const char *label, unsigned int &value) {
  ImGui::TextWrapped("%s", label);
  ImGui::SetNextItemWidth(-FLT_MIN);
  ImGui::PushID(label);
  ImGui::InputScalar("##value", ImGuiDataType_U32, &value);
  ImGui::PopID();
}

void DrawDouble(const char *label, double &value) {
  ImGui::TextWrapped("%s", label);
  ImGui::SetNextItemWidth(-FLT_MIN);
  ImGui::PushID(label);
  ImGui::InputDouble("##value", &value);
  ImGui::PopID();
}

void DrawInt(const char *label, int &value) {
  ImGui::TextWrapped("%s", label);
  ImGui::SetNextItemWidth(-FLT_MIN);
  ImGui::PushID(label);
  ImGui::InputInt("##value", &value);
  ImGui::PopID();
}

void DrawTextInput(const char *label, std::string &value) {
  ImGui::TextWrapped("%s", label);

  char buffer[512]{};
  const int written =
      std::snprintf(buffer, sizeof(buffer), "%s", value.c_str());

  if (written < 0) {
    return;
  }

  ImGui::SetNextItemWidth(-FLT_MIN);
  ImGui::PushID(label);

  if (ImGui::InputText("##value", buffer, sizeof(buffer))) {
    value = buffer;
  }

  ImGui::PopID();
}

void DrawCombo(const char *label, int &selectedIndex, const char *const items[],
               int itemCount) {
  ImGui::TextWrapped("%s", label);

  const char *preview = selectedIndex >= 0 && selectedIndex < itemCount
                            ? items[selectedIndex]
                            : "Unknown";

  ImGui::SetNextItemWidth(-FLT_MIN);
  ImGui::PushID(label);

  if (ImGui::BeginCombo("##value", preview)) {
    for (int i = 0; i < itemCount; ++i) {
      const bool selected = selectedIndex == i;

      if (ImGui::Selectable(items[i], selected)) {
        selectedIndex = i;
      }

      if (selected) {
        ImGui::SetItemDefaultFocus();
      }
    }

    ImGui::EndCombo();
  }

  ImGui::PopID();
}

bool DrawEntityReference(const char *label,
                         std::optional<entity::EntityId> &selectedId,
                         entity::EntityType targetType,
                         const hierarchy::HierarchyViewModel &viewModel,
                         bool allowNone) {
  const auto *items = viewModel.FindProjectItems(targetType);

  const char *preview = selectedId
                            ? FindEntityName(viewModel, targetType, *selectedId)
                            : (allowNone ? "None" : "Select entity");

  ImGui::TextWrapped("%s", label);
  ImGui::SetNextItemWidth(-FLT_MIN);
  ImGui::PushID(label);

  if (!ImGui::BeginCombo("##entity", preview)) {
    ImGui::PopID();
    return false;
  }

  bool changed = false;

  if (allowNone) {
    const bool isNoneSelected = !selectedId;

    if (ImGui::Selectable("None", isNoneSelected) && selectedId) {
      selectedId.reset();
      changed = true;
    }

    if (isNoneSelected) {
      ImGui::SetItemDefaultFocus();
    }
  }

  if (items != nullptr) {
    for (const hierarchy::HierarchyItem &item : *items) {
      ImGui::PushID(static_cast<int>(item.id));

      const bool selected = selectedId && *selectedId == item.id;

      if (ImGui::Selectable(item.name.c_str(), selected)) {
        if (!selectedId || *selectedId != item.id) {
          selectedId = item.id;
          changed = true;
        }
      }

      if (selected) {
        ImGui::SetItemDefaultFocus();
      }

      ImGui::PopID();
    }
  }

  ImGui::EndCombo();
  ImGui::PopID();

  return changed;
}

void DrawEntityReferenceList(const char *label,
                             std::vector<entity::EntityId> &ids,
                             entity::EntityType targetType,
                             const hierarchy::HierarchyViewModel &viewModel) {
  ImGui::PushID(label);
  ImGui::TextWrapped("%s", label);

  if (!ImGui::TreeNode("##items")) {
    ImGui::PopID();
    return;
  }

  int indexToRemove = -1;

  for (std::size_t index = 0; index < ids.size(); ++index) {
    ImGui::PushID(static_cast<int>(index));

    std::optional<entity::EntityId> selectedId = ids[index];

    DrawEntityReference("Entity", selectedId, targetType, viewModel);

    if (selectedId) {
      ids[index] = *selectedId;
    }

    if (ImGui::Button("Remove")) {
      indexToRemove = static_cast<int>(index);
    }

    ImGui::Separator();
    ImGui::PopID();
  }

  if (indexToRemove >= 0) {
    ids.erase(ids.begin() + indexToRemove);
  }

  std::optional<entity::EntityId> newId;

  if (DrawEntityReference("Add entity", newId, targetType, viewModel, false) &&
      newId) {
    ids.push_back(*newId);
  }

  ImGui::TreePop();
  ImGui::PopID();
}

void DrawEntityReferencePairs(
    const char *label,
    std::vector<std::pair<unsigned int, entity::EntityId>> &values,
    const char *numberLabel, entity::EntityType targetType,
    const hierarchy::HierarchyViewModel &viewModel) {
  ImGui::PushID(label);
  ImGui::TextWrapped("%s", label);

  if (!ImGui::TreeNode("##items")) {
    ImGui::PopID();
    return;
  }

  int indexToRemove = -1;

  for (std::size_t index = 0; index < values.size(); ++index) {
    ImGui::PushID(static_cast<int>(index));

    DrawUnsigned(numberLabel, values[index].first);

    std::optional<entity::EntityId> selectedId = values[index].second;

    DrawEntityReference("Entity", selectedId, targetType, viewModel, false);

    if (selectedId) {
      values[index].second = *selectedId;
    }

    if (ImGui::Button("Remove")) {
      indexToRemove = static_cast<int>(index);
    }

    ImGui::Separator();
    ImGui::PopID();
  }

  if (indexToRemove >= 0) {
    values.erase(values.begin() + indexToRemove);
  }

  unsigned int newNumber = 0;
  DrawUnsigned(numberLabel, newNumber);

  std::optional<entity::EntityId> newId;

  if (DrawEntityReference("Add entity", newId, targetType, viewModel, false) &&
      newId) {
    values.emplace_back(newNumber, *newId);
  }

  ImGui::TreePop();
  ImGui::PopID();
}

void DrawEffectMultipliers(std::map<entity::EntityId, double> &multipliers,
                           const hierarchy::HierarchyViewModel &viewModel) {
  ImGui::TextWrapped("Effect multipliers");

  if (!ImGui::TreeNode("##effectMultipliers")) {
    return;
  }

  std::optional<entity::EntityId> idToRemove;

  for (auto &[effectId, multiplier] : multipliers) {
    ImGui::PushID(static_cast<int>(effectId));

    ImGui::TextWrapped(
        "Effect: %s",
        FindEntityName(viewModel, entity::EntityType::Effect, effectId));
    DrawDouble("Multiplier", multiplier);

    if (ImGui::Button("Remove")) {
      idToRemove = effectId;
    }

    ImGui::Separator();
    ImGui::PopID();
  }

  if (idToRemove) {
    multipliers.erase(*idToRemove);
  }

  std::optional<entity::EntityId> newEffectId;

  if (DrawEntityReference("Add effect", newEffectId, entity::EntityType::Effect,
                          viewModel, false) &&
      newEffectId) {
    multipliers.emplace(*newEffectId, 1.0);
  }

  ImGui::TreePop();
}

void DrawWaypoints(std::vector<std::pair<double, double>> &waypoints) {
  ImGui::TextWrapped("Waypoints");

  if (!ImGui::TreeNode("##waypoints")) {
    return;
  }

  int indexToRemove = -1;

  for (std::size_t index = 0; index < waypoints.size(); ++index) {
    ImGui::PushID(static_cast<int>(index));

    ImGui::TextWrapped("Waypoint %d", static_cast<int>(index + 1));
    DrawDouble("X", waypoints[index].first);
    DrawDouble("Y", waypoints[index].second);

    if (ImGui::Button("Remove waypoint")) {
      indexToRemove = static_cast<int>(index);
    }

    ImGui::Separator();
    ImGui::PopID();
  }

  if (indexToRemove >= 0) {
    waypoints.erase(waypoints.begin() + indexToRemove);
  }

  if (ImGui::Button("Add waypoint")) {
    waypoints.emplace_back(0.0, 0.0);
  }

  ImGui::TreePop();
}
} // namespace inspector::widgets