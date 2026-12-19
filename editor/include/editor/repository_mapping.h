#pragma once

#include "editor/hierarchy_view_model.h"
#include "libgamerepo/repository/repository.h"

namespace repository_mapping {
hierarchy::HierarchyViewModel
repoToHierarchy(const libgamerepo::repository::GameRepository &repo);

libgamerepo::repository::GameRepository
hierarchyToRepo(const hierarchy::HierarchyViewModel &hier);
} // namespace repository_mapping
