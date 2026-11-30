#include "libgamerepo/entity/entity.h"
#include "bsoncxx/builder/basic/array.hpp"
#include "bsoncxx/builder/basic/document.hpp"
#include "bsoncxx/document/value.hpp"
#include "libgamerepo/entity/deserialization_error.h"
#include "libgamerepo/entity/relationship.h"

using namespace libgamerepo;

bsoncxx::document::value entity::Entity::toBson() const {
    using bsoncxx::builder::basic::kvp;

    bsoncxx::document::value metadata = getMetadata().toBson();

    bsoncxx::builder::basic::array relationships_builder;
    for (const entity::EntityRelatioship &rel : getRelationships()) {
        relationships_builder.append(rel.toBson());
    }
    bsoncxx::array::value relationships = relationships_builder.extract();

    return bsoncxx::builder::basic::make_document(
        kvp("metadata", metadata), kvp("relationships", relationships));
}
