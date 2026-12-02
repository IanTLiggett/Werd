/**
 * Unit Tests for the class
**/

#include <gtest/gtest.h>
#include "Werd.h"

class WerdTest : public ::testing::Test
{
	protected:
		WerdTest(){} //constructor runs before each test
		virtual ~WerdTest(){} //destructor cleans up after tests
		virtual void SetUp(){} //sets up before each test (after constructor)
		virtual void TearDown(){} //clean up after each test, (before destructor)
};

TEST(WerdTest, smoke_test) {
  Werd game("Secret");
  ASSERT_EQ( true, game.guess("Secret") );
}
TEST(WerdTest, case_sensitive_guess) {
	Werd game("Secret");
	ASSERT_EQ( false, game.guess("secret"));
}
TEST(WerdTest, missing_chars) {
	Werd game("Secret");
	ASSERT_EQ( false, game.guess("Secre"));
}
TEST(WerdTest, empty_guess) {
	Werd game("Secret");
	ASSERT_EQ( false, game.guess(""));
}

TEST(WerdTest, empty_distance) {
	Werd game("Secret");
	ASSERT_EQ( 6, game.distance(""));
}
TEST(WerdTest, distance_accurate) {
	Werd game("Secret");
	ASSERT_EQ( 1, game.distance("Tecret"));
}
TEST(WerdTest, case_sensitive_distance) {
	Werd game("Secret");
	ASSERT_EQ( 1, game.distance("secret"));
}
TEST(WerdTest, max_distance) {
	Werd game("Secret");
	ASSERT_EQ( 6, game.distance("Secre"));
}

TEST(WerdTest, no_guesses) {
	Werd game("Secret");
	ASSERT_EQ( 0, game.guesses());
}
TEST(WerdTest, some_guesses_uncounted) {
	Werd game("Secret");
	game.guess("hello");
	game.guess("Hi");
	ASSERT_EQ( 0, game.guesses());
}
TEST(WerdTest, some_guesses_counted) {
	Werd game("Secret");
	game.guess("Secret");
	game.guess("secret");
	ASSERT_EQ( 2, game.guesses());
}
TEST(WerdTest, exceeded_guess_count) {
	Werd game("Secret");
	game.guess("secret");
	game.guess("secret");
	game.guess("secret");
	game.guess("secret");
	game.guess("secret");
	game.guess("secret");
	game.guess("secret");
	ASSERT_EQ( 6, game.guesses());
}

TEST(WerdTest, success_after_exceeding) {
	Werd game("Secret");
	game.guess("secret");
	game.guess("secret");
	game.guess("secret");
	game.guess("secret");
	game.guess("secret");
	game.guess("secret");
	game.guess("secret");
	ASSERT_EQ( true, game.guess("Secret"));
}
TEST(WerdTest, guess_count_success_after_exceeding) {
	Werd game("Secret");
	game.guess("secret");
	game.guess("secret");
	game.guess("secret");
	game.guess("secret");
	game.guess("secret");
	game.guess("secret");
	game.guess("Secret");
	ASSERT_EQ( 6, game.guesses());
}
// hi
