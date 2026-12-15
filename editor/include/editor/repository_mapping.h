#pragma once

#include "editor/hierarchy_view_model.h"
#include "libgamerepo/repository/repository.h"

namespace repository_mapping {
    hierarchy::HierarchyViewModel repoToHierarchy(libgamerepo::repository::GameRepository repo);

    libgamerepo::repository::GameRepository hierarchyToRepo(hierarchy::HierarchyViewModel hier);
}
