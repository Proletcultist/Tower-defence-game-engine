
add_library(libgamerepo STATIC)
target_link_libraries(libgamerepo
    PUBLIC bsoncxx_static
)
target_sources(libgamerepo
    PRIVATE
        src/entity/entity.cpp
        src/entity/metadata.cpp
        src/entity/relationship.cpp
        src/entity/relationship_kind.cpp
        src/entity/type.cpp
        src/entity/index_entry.cpp
        src/entity/subtype/poisoning_effect.cpp
        src/entity/subtype/game_level.cpp
        src/repository/repository.cpp
    PUBLIC
        FILE_SET HEADERS
        BASE_DIRS include
        FILES include/libgamerepo/entity/deserialization_error.h
              include/libgamerepo/entity/deserialization_error_fwd.h
              include/libgamerepo/entity/entity.h
              include/libgamerepo/entity/index_entry.h
              include/libgamerepo/entity/metadata.h
              include/libgamerepo/entity/relationship.h
              include/libgamerepo/entity/relationship_kind.h
              include/libgamerepo/entity/subtypes.h
              include/libgamerepo/entity/type.h
              include/libgamerepo/entity/subtype/poisoning_effect.h
              include/libgamerepo/entity/subtype/game_level.h
              include/libgamerepo/repository/repository.h
              include/libgamerepo/repository/repository_error.h
              include/libgamerepo/bson_utils.h
)
