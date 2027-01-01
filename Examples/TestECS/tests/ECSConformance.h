#ifndef _MYRIAD_ECS_CONFORMANCE_H_
#define _MYRIAD_ECS_CONFORMANCE_H_

#include "ECS.h"
#include "ECS2.h"

#include <tuple>

template <typename Implementation, typename ArchetypeType, typename QueryType>
struct ECSConformanceDescriptor
{
    using ecs_type = Implementation;
    using archetype_type = ArchetypeType;
    using query_type = QueryType;
    using base_type = ECSTech::ECSBase<Implementation, ArchetypeType>;

    static base_type &Base(Implementation &ecs) { return ecs; }
    static query_type Query(Implementation &ecs) { return query_type(&ecs); }
};

using ECSConformanceImplementations =
    // Append another descriptor here to run the full suite for that ECS.
    std::tuple<ECSConformanceDescriptor<ECS2::ECS2, ECS2::Archetype,
                                        ECS2::Query>>;

#endif
