#include "s8.h"

#include <catch2/catch_test_macros.hpp>

#include <memory>
#include <string>
#include <vector>

namespace
{
struct TestPoint
{
    int x = 0;
    int y = 0;

    static std::string TypeName() { return "TestPoint"; }

    static bool Serialise(const TestPoint &point, s8::Serialiser &serialiser,
                          s8::Serialiser::NodeID_t id)
    {
        return serialiser.Value(serialiser.ScalarField(id, "x"), point.x) &&
               serialiser.Value(serialiser.ScalarField(id, "y"), point.y);
    }

    static bool Deserialise(TestPoint &point, s8::Serialiser &serialiser,
                            s8::Serialiser::NodeID_t id)
    {
        return serialiser.ReadScalar(serialiser.GetFieldID(id, "x"), point.x) &&
               serialiser.ReadScalar(serialiser.GetFieldID(id, "y"), point.y);
    }
};

struct TestDocument
{
    std::string name;
    TestPoint position;
    std::vector<int> values;

    static std::string TypeName() { return "TestDocument"; }

    static bool Serialise(const TestDocument &document,
                          s8::Serialiser &serialiser,
                          s8::Serialiser::NodeID_t id)
    {
        if (!serialiser.Value(serialiser.ScalarField(id, "name"),
                              document.name) ||
            !serialiser.WriteObject(serialiser.ObjectField(id, "position"),
                                    document.position))
        {
            return false;
        }

        const auto values_id = serialiser.SequenceField(id, "values");
        if (values_id == s8::Serialiser::INVALID_ID)
        {
            return false;
        }
        for (int value : document.values)
        {
            if (!serialiser.Value(serialiser.ScalarElement(values_id), value))
            {
                return false;
            }
        }
        return true;
    }

    static bool Deserialise(TestDocument &document,
                            s8::Serialiser &serialiser,
                            s8::Serialiser::NodeID_t id)
    {
        if (!serialiser.ReadScalar(serialiser.GetFieldID(id, "name"),
                                   document.name) ||
            !serialiser.ReadObject(
                serialiser.GetFieldID(id, "position"), document.position))
        {
            return false;
        }

        const auto values_id = serialiser.GetFieldID(id, "values");
        if (values_id == s8::Serialiser::INVALID_ID ||
            serialiser.GetNode(values_id)->GetType() != s8::Type::SEQUENCE)
        {
            return false;
        }
        document.values.clear();
        for (size_t index = 0;
             index < serialiser.GetSequenceSize(values_id); ++index)
        {
            int value = 0;
            if (!serialiser.ReadScalar(
                    serialiser.GetElementID(values_id, index), value))
            {
                return false;
            }
            document.values.push_back(value);
        }
        return true;
    }
};

struct TestActor
{
    std::string name;
    std::shared_ptr<TestActor> target;

    static std::string TypeName() { return "TestActor"; }

    static bool Serialise(const TestActor &actor, s8::Serialiser &serialiser,
                          s8::Serialiser::NodeID_t id)
    {
        if (!serialiser.Value(serialiser.ScalarField(id, "name"), actor.name))
        {
            return false;
        }
        return actor.target == nullptr ||
               serialiser.WriteSharedObject(
                   serialiser.ObjectField(id, "target"), actor.target);
    }

    static bool Deserialise(TestActor &actor, s8::Serialiser &serialiser,
                            s8::Serialiser::NodeID_t id)
    {
        if (!serialiser.ReadScalar(serialiser.GetFieldID(id, "name"),
                                   actor.name))
        {
            return false;
        }
        const auto target_id = serialiser.GetFieldID(id, "target");
        if (target_id == s8::Serialiser::INVALID_ID)
        {
            actor.target.reset();
            serialiser.ClearResult();
            return true;
        }
        return serialiser.ReadSharedObject(target_id, actor.target);
    }
};

struct TestScene
{
    std::shared_ptr<TestActor> primary;
    std::shared_ptr<TestActor> selected;

    static std::string TypeName() { return "TestScene"; }

    static bool Serialise(const TestScene &scene, s8::Serialiser &serialiser,
                          s8::Serialiser::NodeID_t id)
    {
        return serialiser.WriteSharedObject(
                   serialiser.ObjectField(id, "primary"), scene.primary) &&
               serialiser.WriteSharedObject(
                   serialiser.ObjectField(id, "selected"), scene.selected);
    }

    static bool Deserialise(TestScene &scene, s8::Serialiser &serialiser,
                            s8::Serialiser::NodeID_t id)
    {
        return serialiser.ReadSharedObject(
                   serialiser.GetFieldID(id, "primary"), scene.primary) &&
               serialiser.ReadSharedObject(
                   serialiser.GetFieldID(id, "selected"), scene.selected);
    }
};

template <typename T>
std::string RoundTrip(const T &object)
{
    s8::Serialiser writer;
    REQUIRE(writer.WriteObject(writer.GetRootID(), object));
    std::string text;
    REQUIRE(writer.Serialise(s8::PlaintextCodec(), text).Ok());
    return text;
}
} // namespace

TEST_CASE("s8 builds object and sequence trees with stable paths", "[s8]")
{
    s8::Serialiser serialiser;
    const auto root = serialiser.GetRootID();
    const auto inventory = serialiser.SequenceField(root, "inventory");
    const auto item = serialiser.ObjectElement(inventory);
    const auto name = serialiser.ScalarField(item, "name");

    REQUIRE(serialiser.Value(name, std::string("potion")));
    REQUIRE(serialiser.GetNode(root)->GetPath() == "$");
    REQUIRE(serialiser.GetNode(inventory)->GetPath() == "$.inventory");
    REQUIRE(serialiser.GetNode(item)->GetPath() == "$.inventory[0]");
    REQUIRE(serialiser.GetNode(name)->GetPath() == "$.inventory[0].name");
    REQUIRE(serialiser.GetNode(name)->GetParent() == serialiser.GetNode(item));
    REQUIRE(serialiser.GetSequenceSize(inventory) == 1);
}

TEST_CASE("s8 round trips typed nested documents", "[s8]")
{
    const TestDocument source{
        "mission \"alpha\"", {12, -4}, {3, 5, 8, 13}};
    s8::PlaintextCodec codec;
    codec.SetOptions({true, 4});
    s8::Serialiser writer;
    std::string text;

    REQUIRE(writer.WriteObject(writer.GetRootID(), source));
    REQUIRE(writer.Serialise(codec, text).Ok());
    REQUIRE(text.find('\n') != std::string::npos);
    REQUIRE(text.find("\\\"alpha\\\"") != std::string::npos);

    s8::Serialiser reader;
    TestDocument restored;
    REQUIRE(reader.Deserialise(text, codec).Ok());
    REQUIRE(reader.ReadObject(reader.GetRootID(), restored));
    REQUIRE(restored.name == source.name);
    REQUIRE(restored.position.x == source.position.x);
    REQUIRE(restored.position.y == source.position.y);
    REQUIRE(restored.values == source.values);
}

TEST_CASE("s8 reports scalar and object read failures", "[s8]")
{
    s8::PlaintextCodec codec;
    s8::Serialiser scalar_reader;
    REQUIRE(scalar_reader
                .Deserialise(R"({"$type":"TestPoint","x":"bad","y":"2"})",
                             codec)
                .Ok());

    TestPoint point;
    REQUIRE_FALSE(scalar_reader.ReadObject(scalar_reader.GetRootID(), point));
    REQUIRE(scalar_reader.GetLastResult().status ==
            s8::SerialiserError::SCALAR_PARSE_FAILED);
    REQUIRE(scalar_reader.GetLastResult().node_path == "$.x");

    s8::Serialiser type_reader;
    REQUIRE(type_reader
                .Deserialise(R"({"$type":"OtherPoint","x":"1","y":"2"})",
                             codec)
                .Ok());
    REQUIRE_FALSE(type_reader.ReadObject(type_reader.GetRootID(), point));
    REQUIRE(type_reader.GetLastResult().status ==
            s8::SerialiserError::OBJECT_TYPE_MISMATCH);
}

TEST_CASE("s8 preserves shared references and cycles", "[s8]")
{
    auto actor = std::make_shared<TestActor>();
    actor->name = "Ada";
    actor->target = actor;
    const TestScene source{actor, actor};

    const std::string text = RoundTrip(source);
    REQUIRE(text.find("\"$ref\"") != std::string::npos);

    s8::Serialiser reader;
    TestScene restored;
    REQUIRE(reader.Deserialise(text, s8::PlaintextCodec()).Ok());
    REQUIRE(reader.ReadObject(reader.GetRootID(), restored));
    REQUIRE(reader.SharedObjectsResolved());
    REQUIRE(restored.primary != nullptr);
    REQUIRE(restored.primary == restored.selected);
    REQUIRE(restored.primary->target == restored.primary);
    REQUIRE(restored.primary->name == "Ada");
}

TEST_CASE("s8 rejects dangling and duplicate object references", "[s8]")
{
    s8::PlaintextCodec codec;

    SECTION("dangling reference")
    {
        s8::Serialiser serialiser;
        const auto result =
            serialiser.Deserialise(R"({"item":{"$ref":"7"}})", codec);

        REQUIRE_FALSE(result.Ok());
        REQUIRE(result.status == s8::CodecError::MALFORMED_INPUT);
    }

    SECTION("duplicate identity")
    {
        s8::Serialiser serialiser;
        const auto result = serialiser.Deserialise(
            R"({"first":{"$id":"1"},"second":{"$id":"1"}})", codec);

        REQUIRE_FALSE(result.Ok());
        REQUIRE(result.status == s8::CodecError::MALFORMED_INPUT);
    }
}

TEST_CASE("s8 registry creates registered concrete types", "[s8]")
{
    s8::ObjectRegistry registry;
    REQUIRE(registry.Register<TestPoint>());
    REQUIRE_FALSE(registry.Register<TestPoint>());

    const std::string text = RoundTrip(TestPoint{7, 11});
    s8::Serialiser reader;
    REQUIRE(reader.Deserialise(text, s8::PlaintextCodec()).Ok());
    const auto object = registry.Create(reader, reader.GetRootID());

    REQUIRE(object.IsValid());
    REQUIRE(object.GetTypeName() == TestPoint::TypeName());
    const TestPoint *point = object.As<TestPoint>();
    REQUIRE(point != nullptr);
    REQUIRE(point->x == 7);
    REQUIRE(point->y == 11);
    REQUIRE(object.As<TestDocument>() == nullptr);
}
