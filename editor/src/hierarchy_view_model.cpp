#include "editor/hierarchy_view_model.h"

#include "editor/hierarchy_relationships.h"

#include <algorithm>
#include <stdexcept>
#include <unordered_set>
#include <utility>
#include <variant>

namespace entity {
entity::EntityProperties MakeDefaultProperties(entity::EntityType type) {
    switch (type) {
    case entity::EntityType::None:
        return std::monostate{};
    case entity::EntityType::Level:
        return entity::LevelProperties{};
    case entity::EntityType::GameMapBackground:
        return entity::GameMapBackgroundProperties{};
    case entity::EntityType::GameMap:
        return entity::GameMapProperties{};
    case entity::EntityType::Texture:
        return entity::TextureProperties{};
    case entity::EntityType::EnemyType:
        return entity::EnemyTypeProperties{};
    case entity::EntityType::EnemyWave:
        return entity::EnemyWaveProperties{};
    case entity::EntityType::EnemyWaveOnPath:
        return entity::EnemyWaveOnPathProperties{};
    case entity::EntityType::EnemyPath:
        return entity::EnemyPathProperties{};
    case entity::EntityType::TowerType:
        return entity::TowerTypeProperties{};
    case entity::EntityType::TowerSpot:
        return entity::TowerSpotProperties{};
    case entity::EntityType::DamageType:
        return entity::DamageTypeProperties{};
    case entity::EntityType::Ability:
        return entity::AbilityProperties{};
    case entity::EntityType::Effect:
        return entity::EffectProperties{entity::PoisoningEffectProperties{}};
    }

    return std::monostate{};
}
} // namespace entity

namespace hierarchy {
namespace {
LevelNode *FindNodeByEntity(std::vector<LevelNode> &nodes, EntityId entityId) {
    for (LevelNode &node : nodes) {
        if (node.entityId == entityId) {
            return &node;
        }

        if (LevelNode *found = FindNodeByEntity(node.children, entityId)) {
            return found;
        }
    }

    return nullptr;
}

const LevelNode *FindNodeByEntity(const std::vector<LevelNode> &nodes,
                                  EntityId entityId) {
    for (const LevelNode &node : nodes) {
        if (node.entityId == entityId) {
            return &node;
        }

        if (const LevelNode *found =
                FindNodeByEntity(node.children, entityId)) {
            return found;
        }
    }

    return nullptr;
}

bool ContainsNodeId(const LevelNode &node, LevelNodeId nodeId) {
    if (node.id == nodeId) {
        return true;
    }

    for (const LevelNode &child : node.children) {
        if (ContainsNodeId(child, nodeId)) {
            return true;
        }
    }

    return false;
}

const LevelNode *FindParentNode(const std::vector<LevelNode> &nodes,
                                LevelNodeId childNodeId) {
    for (const LevelNode &node : nodes) {
        for (const LevelNode &child : node.children) {
            if (child.id == childNodeId) {
                return &node;
            }
        }

        if (const LevelNode *found =
                FindParentNode(node.children, childNodeId)) {
            return found;
        }
    }

    return nullptr;
}
} // namespace

HierarchyViewModel::HierarchyViewModel(std::vector<HierarchyItem> entities,
                                       EntityId nextEntityId) {
    nextEntityId_ = nextEntityId;

    for (const HierarchyItem &item : entities) {
        if (item.type == entity::EntityType::None) {
            throw std::invalid_argument(
                "Cannot create an entity with type None");
        }

        if (item.type == entity::EntityType::Level) {
            const auto levels =
                projectEntities_.find(entity::EntityType::Level);

            if (levels != projectEntities_.end() && !levels->second.empty()) {
                throw std::invalid_argument(
                    "A project can only have one Level for now");
            }
        }

        projectEntities_[item.type].push_back(item);
    }

    RebuildLevelTree(true);
}

void HierarchyViewModel::RebuildLevelTree(bool openFirstLevel) {
    std::optional<EntityId> previouslyOpenedLevelId;

    if (openedLevelNodeId_) {
        const LevelNode *openedRoot =
            FindLevelNode(levelRoots_, *openedLevelNodeId_);

        if (openedRoot != nullptr) {
            previouslyOpenedLevelId = openedRoot->entityId;
        }
    }

    const std::optional<HierarchySelection> previousSelection = selected_;

    levelRoots_.clear();
    nextLevelNodeId_ = 1;
    openedLevelNodeId_.reset();

    const auto levels = projectEntities_.find(entity::EntityType::Level);

    if (levels != projectEntities_.end()) {
        for (const HierarchyItem &level : levels->second) {
            levelRoots_.push_back({nextLevelNodeId_++, level.id, {}});
        }
    }

    std::unordered_set<EntityId> visited;

    const auto buildChildren = [this, &visited](auto &&self,
                                                LevelNode &parent) -> void {
        const HierarchyItem *parentEntity = FindEntity(parent.entityId);

        if (parentEntity == nullptr) {
            return;
        }

        const std::vector<EntityId> childIds =
            relationships::GetIncludedEntityIds(parentEntity->properties);

        for (const EntityId childId : childIds) {
            if (FindEntity(childId) == nullptr ||
                !visited.insert(childId).second) {
                continue;
            }

            parent.children.push_back({nextLevelNodeId_++, childId, {}});
            self(self, parent.children.back());
        }
    };

    for (LevelNode &root : levelRoots_) {
        visited.insert(root.entityId);
        buildChildren(buildChildren, root);
    }

    if (previouslyOpenedLevelId) {
        for (const LevelNode &root : levelRoots_) {
            if (root.entityId == *previouslyOpenedLevelId) {
                openedLevelNodeId_ = root.id;
                break;
            }
        }
    } else if (openFirstLevel && !levelRoots_.empty()) {
        openedLevelNodeId_ = levelRoots_.front().id;
    }

    if (!previousSelection) {
        selected_.reset();
        return;
    }

    if (previousSelection->source == SelectionSource::Project) {
        if (FindEntity(previousSelection->entityId) != nullptr) {
            selected_ = previousSelection;
        } else {
            selected_.reset();
        }

        return;
    }

    const LevelNode *selectedNode =
        FindNodeByEntity(levelRoots_, previousSelection->entityId);

    if (selectedNode == nullptr) {
        selected_.reset();
        return;
    }

    selected_ = HierarchySelection{selectedNode->entityId, selectedNode->id,
                                   SelectionSource::Level};
}

void HierarchyViewModel::SyncGameMapBackgroundTileTexture(
    EntityId backgroundId, std::optional<EntityId> previousTextureId,
    std::optional<EntityId> currentTextureId) {
    if (previousTextureId == currentTextureId) {
        return;
    }

    LevelNode *backgroundNode = FindNodeByEntity(levelRoots_, backgroundId);
    HierarchyItem *background = FindEntity(backgroundId);

    if (backgroundNode == nullptr || background == nullptr ||
        background->type != entity::EntityType::GameMapBackground) {
        return;
    }

    auto *properties = std::get_if<entity::GameMapBackgroundProperties>(
        &background->properties);

    if (properties == nullptr) {
        return;
    }

    if (previousTextureId) {
        bool stillUsed = false;

        for (const auto &row : properties->tiles) {
            for (const auto &tile : row) {
                if (tile == previousTextureId) {
                    stillUsed = true;
                    break;
                }
            }

            if (stillUsed) {
                break;
            }
        }

        if (!stillUsed) {
            for (auto child = backgroundNode->children.begin();
                 child != backgroundNode->children.end(); ++child) {
                if (child->entityId != *previousTextureId) {
                    continue;
                }

                if (selected_ && selected_->source == SelectionSource::Level &&
                    ContainsNodeId(*child, selected_->levelNodeId)) {
                    selected_.reset();
                }

                backgroundNode->children.erase(child);
                break;
            }
        }
    }

    if (!currentTextureId) {
        return;
    }

    const HierarchyItem *texture = FindEntity(*currentTextureId);

    if (texture == nullptr || texture->type != entity::EntityType::Texture) {
        return;
    }

    for (const LevelNode &child : backgroundNode->children) {
        if (child.entityId == *currentTextureId) {
            return;
        }
    }

    backgroundNode->children.push_back(
        {nextLevelNodeId_++, *currentTextureId, {}});
}

EntityId HierarchyViewModel::Add(entity::EntityType type) {
    if (type == entity::EntityType::None) {
        throw std::invalid_argument("Cannot create an entity with type None");
    }

    if (type == entity::EntityType::Level) {
        const auto levels = projectEntities_.find(entity::EntityType::Level);

        if (levels != projectEntities_.end() && !levels->second.empty()) {
            throw std::invalid_argument(
                "A project can only have one Level for now");
        }
    }

    const std::string name = GetDefaultName(type);
    const EntityId entityId = nextEntityId_++;

    projectEntities_[type].push_back(
        {entityId, type, name, entity::MakeDefaultProperties(type)});

    if (type == entity::EntityType::Level) {
        RebuildLevelTree(true);
    }

    return entityId;
}

bool HierarchyViewModel::AddToLevel(EntityId entityId,
                                    LevelNodeId parentNodeId) {
    HierarchyItem *child = FindEntity(entityId);
    LevelNode *parentNode = FindLevelNode(levelRoots_, parentNodeId);

    if (child == nullptr || parentNode == nullptr || IsInLevel(entityId)) {
        return false;
    }

    HierarchyItem *parent = FindEntity(parentNode->entityId);

    if (parent == nullptr ||
        !relationships::AddIncludedReference(*parent, *child)) {
        return false;
    }

    RebuildLevelTree();
    return IsInLevel(entityId);
}

bool HierarchyViewModel::IsInLevel(EntityId entityId) const {
    return ContainsEntity(levelRoots_, entityId);
}

bool HierarchyViewModel::OpenLevel(EntityId entityId) {
    const HierarchyItem *item = FindEntity(entityId);

    if (item == nullptr || item->type != entity::EntityType::Level) {
        return false;
    }

    const auto root = std::find_if(levelRoots_.begin(), levelRoots_.end(),
                                   [entityId](const LevelNode &candidate) {
                                       return candidate.entityId == entityId;
                                   });

    if (root == levelRoots_.end()) {
        return false;
    }

    openedLevelNodeId_ = root->id;
    return true;
}

bool HierarchyViewModel::CloseLevel(EntityId entityId) {
    if (!IsLevelOpen(entityId)) {
        return false;
    }

    openedLevelNodeId_.reset();

    if (selected_ && selected_->source == SelectionSource::Level) {
        selected_.reset();
    }

    return true;
}

bool HierarchyViewModel::IsLevelOpen(EntityId entityId) const {
    if (!openedLevelNodeId_) {
        return false;
    }

    const LevelNode *root = FindLevelNode(levelRoots_, *openedLevelNodeId_);

    return root != nullptr && root->entityId == entityId;
}

bool HierarchyViewModel::Remove(EntityId entityId) {
    for (auto category = projectEntities_.begin();
         category != projectEntities_.end(); ++category) {
        auto &items = category->second;

        const auto item =
            std::find_if(items.begin(), items.end(),
                         [entityId](const HierarchyItem &candidate) {
                             return candidate.id == entityId;
                         });

        if (item == items.end()) {
            continue;
        }

        if (item->type == entity::EntityType::Level) {
            return false;
        }

        items.erase(item);

        if (items.empty()) {
            projectEntities_.erase(category);
        }

        if (selected_ && selected_->entityId == entityId) {
            selected_.reset();
        }

        RebuildLevelTree();
        return true;
    }

    return false;
}

bool HierarchyViewModel::RemoveFromLevel(LevelNodeId nodeId) {
    const LevelNode *node = FindLevelNode(levelRoots_, nodeId);

    if (node == nullptr) {
        return false;
    }

    const HierarchyItem *child = FindEntity(node->entityId);

    if (child != nullptr && child->type == entity::EntityType::Level) {
        return CloseLevel(child->id);
    }

    const LevelNode *parentNode = FindParentNode(levelRoots_, nodeId);

    if (parentNode == nullptr || child == nullptr) {
        return false;
    }

    HierarchyItem *parent = FindEntity(parentNode->entityId);

    if (parent == nullptr ||
        !relationships::RemoveIncludedReference(*parent, *child)) {
        return false;
    }

    RebuildLevelTree();
    return true;
}

void HierarchyViewModel::SelectProjectEntity(EntityId entityId) {
    if (FindEntity(entityId) != nullptr) {
        selected_ = {entityId, 0, SelectionSource::Project};
    }
}

void HierarchyViewModel::SelectLevelNode(LevelNodeId nodeId) {
    const LevelNode *node = FindLevelNode(levelRoots_, nodeId);

    if (node != nullptr) {
        selected_ = {node->entityId, nodeId, SelectionSource::Level};
    }
}

const std::optional<HierarchySelection> &
HierarchyViewModel::GetSelected() const {
    return selected_;
}

const std::vector<HierarchyItem> *
HierarchyViewModel::FindProjectItems(entity::EntityType type) const {
    const auto category = projectEntities_.find(type);

    if (category == projectEntities_.end()) {
        return nullptr;
    }

    return &category->second;
}

HierarchyItem *HierarchyViewModel::FindEntity(EntityId entityId) {
    for (auto &[type, items] : projectEntities_) {
        (void)type;

        const auto item =
            std::find_if(items.begin(), items.end(),
                         [entityId](const HierarchyItem &candidate) {
                             return candidate.id == entityId;
                         });

        if (item != items.end()) {
            return &*item;
        }
    }

    return nullptr;
}

const HierarchyItem *HierarchyViewModel::FindEntity(EntityId entityId) const {
    for (const auto &[type, items] : projectEntities_) {
        (void)type;

        const auto item =
            std::find_if(items.begin(), items.end(),
                         [entityId](const HierarchyItem &candidate) {
                             return candidate.id == entityId;
                         });

        if (item != items.end()) {
            return &*item;
        }
    }

    return nullptr;
}

const LevelNode *HierarchyViewModel::GetOpenLevelRoot() const {
    if (!openedLevelNodeId_) {
        return nullptr;
    }

    return FindLevelNode(levelRoots_, *openedLevelNodeId_);
}

LevelNode *HierarchyViewModel::FindLevelNode(std::vector<LevelNode> &nodes,
                                             LevelNodeId nodeId) {
    for (LevelNode &node : nodes) {
        if (node.id == nodeId) {
            return &node;
        }

        if (LevelNode *found = FindLevelNode(node.children, nodeId)) {
            return found;
        }
    }

    return nullptr;
}

const LevelNode *
HierarchyViewModel::FindLevelNode(const std::vector<LevelNode> &nodes,
                                  LevelNodeId nodeId) {
    for (const LevelNode &node : nodes) {
        if (node.id == nodeId) {
            return &node;
        }

        if (const LevelNode *found = FindLevelNode(node.children, nodeId)) {
            return found;
        }
    }

    return nullptr;
}

bool HierarchyViewModel::ContainsEntity(const std::vector<LevelNode> &nodes,
                                        EntityId entityId) {
    for (const LevelNode &node : nodes) {
        if (node.entityId == entityId ||
            ContainsEntity(node.children, entityId)) {
            return true;
        }
    }

    return false;
}

std::string HierarchyViewModel::GetDefaultName(entity::EntityType type) {
    switch (type) {
    case entity::EntityType::None:
        return {};
    case entity::EntityType::Level:
        return "Leveldefault";
    case entity::EntityType::GameMapBackground:
        return "GameMapBackgrounddefault";
    case entity::EntityType::GameMap:
        return "GameMapdefault";
    case entity::EntityType::Texture:
        return "Texturedefault";
    case entity::EntityType::EnemyType:
        return "EnemyTypedefault";
    case entity::EntityType::EnemyWave:
        return "EnemyWavedefault";
    case entity::EntityType::EnemyWaveOnPath:
        return "EnemyWaveOnPathdefault";
    case entity::EntityType::EnemyPath:
        return "EnemyPathdefault";
    case entity::EntityType::TowerType:
        return "TowerTypedefault";
    case entity::EntityType::TowerSpot:
        return "TowerSpotdefault";
    case entity::EntityType::DamageType:
        return "DamageTypedefault";
    case entity::EntityType::Ability:
        return "Abilitydefault";
    case entity::EntityType::Effect:
        return "Effectdefault";
    }

    return {};
}
} // namespace hierarchy