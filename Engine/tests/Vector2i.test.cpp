#include "CoreTypes.h"

#include <catch2/catch_test_macros.hpp>

TEST_CASE("Vector2i constructors initialise coordinates", "[Vector2i]")
{
    const Myriad::Vector2i default_vector;
    const Myriad::Vector2i vector(3, -2);

    REQUIRE(default_vector.x == 0);
    REQUIRE(default_vector.y == 0);
    REQUIRE(vector.x == 3);
    REQUIRE(vector.y == -2);
}

TEST_CASE("Vector2i supports vector arithmetic", "[Vector2i]")
{
    const Myriad::Vector2i left(5, -2);
    const Myriad::Vector2i right(3, 4);

    SECTION("addition")
    {
        const auto result = left + right;

        REQUIRE(result.x == 8);
        REQUIRE(result.y == 2);
    }

    SECTION("subtraction")
    {
        const auto result = left - right;

        REQUIRE(result.x == 2);
        REQUIRE(result.y == -6);
    }

    SECTION("addition and subtraction do not modify operands")
    {
        const auto sum = left + right;
        const auto difference = left - right;

        REQUIRE(sum.x == 8);
        REQUIRE(sum.y == 2);
        REQUIRE(difference.x == 2);
        REQUIRE(difference.y == -6);
        REQUIRE(left.x == 5);
        REQUIRE(left.y == -2);
    }
}

TEST_CASE("Vector2i supports scalar arithmetic with integer division",
          "[Vector2i]")
{
    const Myriad::Vector2i vector(5, -8);

    const auto product = vector * 3;
    REQUIRE(product.x == 15);
    REQUIRE(product.y == -24);

    const auto quotient = vector / 2;
    REQUIRE(quotient.x == 2);
    REQUIRE(quotient.y == -4);

    REQUIRE(vector.x == 5);
    REQUIRE(vector.y == -8);
}

TEST_CASE("Vector2i supports compound and unary operators", "[Vector2i]")
{
    Myriad::Vector2i vector(2, 3);
    vector += Myriad::Vector2i(4, -1);
    REQUIRE(vector.x == 6);
    REQUIRE(vector.y == 2);

    vector -= Myriad::Vector2i(1, 5);
    REQUIRE(vector.x == 5);
    REQUIRE(vector.y == -3);

    vector *= 3;
    REQUIRE(vector.x == 15);
    REQUIRE(vector.y == -9);

    vector /= 2;
    REQUIRE(vector.x == 7);
    REQUIRE(vector.y == -4);

    const auto negative = -vector;
    REQUIRE(negative.x == -7);
    REQUIRE(negative.y == 4);
}

TEST_CASE("Vector2i calculates integer magnitude and distance", "[Vector2i]")
{
    const Myriad::Vector2i vector(3, 4);
    const Myriad::Vector2i start(-1, 2);
    const Myriad::Vector2i end(2, 6);

    REQUIRE(vector.Magnitude() == 5);
    REQUIRE(Myriad::Vector2i(1, 1).Magnitude() == 1);
    REQUIRE(Myriad::Vector2i().Magnitude() == 0);
    REQUIRE(Myriad::Vector2i::Distance(start, end) == 5);
    REQUIRE(Myriad::Vector2i::Distance(end, start) == 5);
    REQUIRE(Myriad::Vector2i::Distance(start, start) == 0);
}

TEST_CASE("Vector2i exposes its type name", "[Vector2i]")
{
    REQUIRE(Myriad::Vector2i::TypeName() == "Vector2i");
}
