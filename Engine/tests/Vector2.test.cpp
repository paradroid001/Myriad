#include "CoreTypes.h"

#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

TEST_CASE("Vector2 constructors initialise coordinates", "[Vector2]")
{
    const Myriad::Vector2 default_vector;
    const Myriad::Vector2 vector(3.5f, -2.25f);

    REQUIRE(default_vector.x == 0.0f);
    REQUIRE(default_vector.y == 0.0f);
    REQUIRE(vector.x == 3.5f);
    REQUIRE(vector.y == -2.25f);
}

TEST_CASE("Vector2 supports vector arithmetic", "[Vector2]")
{
    const Myriad::Vector2 left(5.0f, -2.0f);
    const Myriad::Vector2 right(3.0f, 4.0f);

    SECTION("addition")
    {
        const auto result = left + right;

        REQUIRE(result.x == 8.0f);
        REQUIRE(result.y == 2.0f);
    }

    SECTION("subtraction")
    {
        const auto result = left - right;

        REQUIRE(result.x == 2.0f);
        REQUIRE(result.y == -6.0f);
    }

    SECTION("addition and subtraction do not modify operands")
    {
        const auto sum = left + right;
        const auto difference = left - right;

        REQUIRE(sum.x == 8.0f);
        REQUIRE(sum.y == 2.0f);
        REQUIRE(difference.x == 2.0f);
        REQUIRE(difference.y == -6.0f);
        REQUIRE(left.x == 5.0f);
        REQUIRE(left.y == -2.0f);
    }
}

TEST_CASE("Vector2 supports scalar arithmetic", "[Vector2]")
{
    const Myriad::Vector2 vector(2.5f, -4.0f);

    const auto product = vector * 2.0f;
    REQUIRE(product.x == 5.0f);
    REQUIRE(product.y == -8.0f);

    const auto quotient = vector / 2.0f;
    REQUIRE(quotient.x == Catch::Approx(1.25f));
    REQUIRE(quotient.y == -2.0f);

    REQUIRE(vector.x == 2.5f);
    REQUIRE(vector.y == -4.0f);
}

TEST_CASE("Vector2 supports compound and unary operators", "[Vector2]")
{
    Myriad::Vector2 vector(2.0f, 3.0f);
    vector += Myriad::Vector2(4.0f, -1.0f);
    REQUIRE(vector.x == 6.0f);
    REQUIRE(vector.y == 2.0f);

    vector -= Myriad::Vector2(1.0f, 5.0f);
    REQUIRE(vector.x == 5.0f);
    REQUIRE(vector.y == -3.0f);

    vector *= 2.0f;
    REQUIRE(vector.x == 10.0f);
    REQUIRE(vector.y == -6.0f);

    vector /= 4.0f;
    REQUIRE(vector.x == 2.5f);
    REQUIRE(vector.y == -1.5f);

    const auto negative = -vector;
    REQUIRE(negative.x == -2.5f);
    REQUIRE(negative.y == 1.5f);
}

TEST_CASE("Vector2 calculates magnitude and distance", "[Vector2]")
{
    const Myriad::Vector2 vector(3.0f, 4.0f);
    const Myriad::Vector2 start(-1.0f, 2.0f);
    const Myriad::Vector2 end(2.0f, 6.0f);

    REQUIRE(vector.Magnitude() == Catch::Approx(5.0f));
    REQUIRE(Myriad::Vector2().Magnitude() == 0.0f);
    REQUIRE(Myriad::Vector2::Distance(start, end) == Catch::Approx(5.0f));
    REQUIRE(Myriad::Vector2::Distance(end, start) == Catch::Approx(5.0f));
    REQUIRE(Myriad::Vector2::Distance(start, start) == 0.0f);
}

TEST_CASE("Vector2 exposes its type name", "[Vector2]")
{
    REQUIRE(Myriad::Vector2::TypeName() == "Vector2");
}
