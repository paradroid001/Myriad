#include "ECSConformance.h"

#include <catch2/catch_template_test_macros.hpp>
#include <catch2/catch_test_macros.hpp>

#include <cstdint>
#include <set>

struct PositionComponent
{
    float x;
    float y;
};

struct VelocityComponent
{
    float x;
    float y;
};

struct HealthComponent
{
    std::int32_t value;
};

TEMPLATE_LIST_TEST_CASE("ECS creates and removes entities through the base API",
                        "[ECS][conformance]", ECSConformanceImplementations)
{
    typename TestType::ecs_type implementation(4);
    auto &ecs = TestType::Base(implementation);

    const ECSTech::entity_id_t first = ecs.CreateEntity();
    const ECSTech::entity_id_t second = ecs.CreateEntity();

    REQUIRE(ecs.IsValidID(first));
    REQUIRE(ecs.Exists(first));
    REQUIRE(ecs.Exists(second));
    REQUIRE(ecs.Count() == 2);
    REQUIRE(first != second);

    REQUIRE(ecs.RemoveEntity(first) == 1);
    REQUIRE_FALSE(ecs.Exists(first));
    REQUIRE(ecs.Exists(second));
    REQUIRE(ecs.Count() == 1);

    REQUIRE(ecs.RemoveEntity(first) == 1);
    const ECSTech::entity_id_t recycled = ecs.CreateEntity();
    REQUIRE(recycled == first);
    REQUIRE(ecs.Exists(recycled));
    REQUIRE(ecs.Count() == 2);
}

TEMPLATE_LIST_TEST_CASE("ECS assigns stable component metadata",
                        "[ECS][conformance]", ECSConformanceImplementations)
{
    typename TestType::ecs_type implementation;
    auto &ecs = TestType::Base(implementation);

    const auto position_id = ecs.template GetComponentType<PositionComponent>();
    const auto velocity_id = ecs.template GetComponentType<VelocityComponent>();

    REQUIRE(position_id == ecs.template GetComponentType<PositionComponent>());
    REQUIRE(velocity_id == ecs.template GetComponentType<VelocityComponent>());
    REQUIRE(position_id != velocity_id);
    REQUIRE(ecs.template GetComponentMeta<PositionComponent>().ID() ==
            position_id);
    REQUIRE(ecs.template GetComponentMeta<PositionComponent>().DataSize() ==
            sizeof(PositionComponent));
}

TEMPLATE_LIST_TEST_CASE("ECS stores components across archetype migrations",
                        "[ECS][conformance]", ECSConformanceImplementations)
{
    typename TestType::ecs_type implementation;
    auto &ecs = TestType::Base(implementation);
    const auto entity = ecs.CreateEntity();
    PositionComponent position{3.5f, -2.0f};
    VelocityComponent velocity{1.25f, 4.0f};

    REQUIRE_FALSE(ecs.template HasComponent<PositionComponent>(entity));
    REQUIRE(ecs.template AddComponent(entity, position) != 0);
    REQUIRE(ecs.template HasComponent<PositionComponent>(entity));

    auto *stored_position = ecs.template GetComponent<PositionComponent>(entity);
    REQUIRE(stored_position != nullptr);
    REQUIRE(stored_position->x == 3.5f);
    REQUIRE(stored_position->y == -2.0f);

    ecs.template AddComponent(entity, velocity);
    REQUIRE(ecs.template HasComponent<VelocityComponent>(entity));
    REQUIRE(ecs.template GetComponent<PositionComponent>(entity)->x == 3.5f);
    REQUIRE(ecs.template GetComponent<VelocityComponent>(entity)->y == 4.0f);

    stored_position = ecs.template GetComponent<PositionComponent>(entity);
    stored_position->y = 11.0f;
    REQUIRE(ecs.template GetComponent<PositionComponent>(entity)->y == 11.0f);
}

TEMPLATE_LIST_TEST_CASE("ECS removes components without losing other data",
                        "[ECS][conformance]", ECSConformanceImplementations)
{
    typename TestType::ecs_type implementation;
    auto &ecs = TestType::Base(implementation);
    const auto entity = ecs.CreateEntity();
    PositionComponent position{8.0f, 9.0f};
    VelocityComponent velocity{2.0f, -3.0f};

    ecs.template AddComponent(entity, position);
    ecs.template AddComponent(entity, velocity);
    ecs.template RemoveComponent(entity, velocity);

    REQUIRE(ecs.template HasComponent<PositionComponent>(entity));
    REQUIRE_FALSE(ecs.template HasComponent<VelocityComponent>(entity));
    REQUIRE(ecs.template GetComponent<VelocityComponent>(entity) == nullptr);
    REQUIRE(ecs.template GetComponent<PositionComponent>(entity)->x == 8.0f);
    REQUIRE(ecs.template GetComponent<PositionComponent>(entity)->y == 9.0f);

    ecs.template RemoveComponent(entity, position);
    REQUIRE_FALSE(ecs.template HasComponent<PositionComponent>(entity));
    REQUIRE(ecs.template GetComponent<PositionComponent>(entity) == nullptr);
}

TEMPLATE_LIST_TEST_CASE("ECS queries all matching archetypes",
                        "[ECS][conformance]", ECSConformanceImplementations)
{
    typename TestType::ecs_type implementation;
    auto &ecs = TestType::Base(implementation);
    const auto position_only = ecs.CreateEntity();
    const auto moving = ecs.CreateEntity();
    const auto unrelated = ecs.CreateEntity();
    PositionComponent position{0.0f, 0.0f};
    VelocityComponent velocity{1.0f, 1.0f};
    HealthComponent health{100};

    ecs.template AddComponent(position_only, position);
    ecs.template AddComponent(moving, position);
    ecs.template AddComponent(moving, velocity);
    ecs.template AddComponent(unrelated, health);

    auto query = TestType::Query(implementation);
    query.template With<PositionComponent>();

    std::set<ECSTech::entity_id_t> matches;
    auto it = query.begin();
    std::size_t iterations = 0;
    while (it != query.end() && iterations < 4)
    {
        matches.insert(*it);
        ++it;
        ++iterations;
    }
    REQUIRE(it == query.end());
    REQUIRE(matches == std::set<ECSTech::entity_id_t>{position_only, moving});

    query.template With<VelocityComponent>();
    matches.clear();
    it = query.begin();
    iterations = 0;
    while (it != query.end() && iterations < 4)
    {
        matches.insert(*it);
        ++it;
        ++iterations;
    }
    REQUIRE(it == query.end());
    REQUIRE(matches == std::set<ECSTech::entity_id_t>{moving});
}
