#include "libgamerepo/entity/entity.h"
#include "bsoncxx/builder/basic/array.hpp"
#include "bsoncxx/builder/basic/document.hpp"
#include "bsoncxx/document/value.hpp"
#include "libgamerepo/entity/relationship.h"

using namespace libgamerepo;

bsoncxx::document::value entity::Entity::toBson() const {
    using bsoncxx::builder::basic::kvp;

    bsoncxx::document::value metadata = getMetadata().toBson();
    bsoncxx::document::value properties = getPropertiesAsBson();

    bsoncxx::builder::basic::array f_relationships_builder;
    for (const EntityRelatioship &entity : getForwardRelationships()) {
        f_relationships_builder.append(entity.toBson());
    }
    bsoncxx::array::value forward_relationships =
        f_relationships_builder.extract();

    return bsoncxx::builder::basic::make_document(
        kvp("metadata", metadata), kvp("properties", properties),
        kvp("forward_relationships", forward_relationships));
}
