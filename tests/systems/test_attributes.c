/**
 * @file test_attributes.c
 * @brief Tests the character attributes system.
 *
 * Validates attribute and bonus creation, destruction, bonus application
 * and minimum/maximum value constraints.
 */

#include <assert.h>
#include <stdio.h>

#include <tla/configs/attributes.h>
#include <tla/systems/attributes.h>

/**
 * @brief Tests whether attributes are created with default values.
 */
static void test_attributes_create(void)
{
       struct tla_attributes *attributes = tla_attributes_create();

       assert(attributes != NULL);

       assert(tla_attributes_get_strength(attributes) == TLA_DEFAULT_ATTRIBUTE_VALUE);

       assert(tla_attributes_get_agility(attributes) == TLA_DEFAULT_ATTRIBUTE_VALUE);

       assert(tla_attributes_get_endurance(attributes) == TLA_DEFAULT_ATTRIBUTE_VALUE);

       assert(tla_attributes_get_mind(attributes) == TLA_DEFAULT_ATTRIBUTE_VALUE);

       tla_attributes_destroy(attributes);
}

/**
 * @brief Tests whether an attribute bonus is created successfully.
 */
static void test_attribute_bonus_create(void)
{
       struct tla_attribute_bonus *bonus = tla_attribute_bonus_create();

       assert(bonus != NULL);

       tla_attribute_bonus_destroy(bonus);
}

/**
 * @brief Tests whether bonus values are correctly applied to attributes.
 */
static void test_attributes_add(void)
{
       struct tla_attributes *attributes = tla_attributes_create();
       struct tla_attribute_bonus *bonus = tla_attribute_bonus_create();

       assert(attributes != NULL);
       assert(bonus != NULL);

       tla_attribute_bonus_set(bonus, 5, 2, -1, 3);
       tla_attributes_add(attributes, bonus);

       assert(tla_attributes_get_strength(attributes) == 6);
       assert(tla_attributes_get_agility(attributes) == 3);
       assert(tla_attributes_get_endurance(attributes) == 0);
       assert(tla_attributes_get_mind(attributes) == 4);

       tla_attribute_bonus_destroy(bonus);
       tla_attributes_destroy(attributes);
}

/**
 * @brief Tests whether temporary bonuses stay separate from the base values.
 */
static void test_attributes_bonus_is_separate_from_base(void)
{
       struct tla_attributes *attributes = tla_attributes_create();
       struct tla_attribute_bonus *bonus = tla_attribute_bonus_create();

       assert(attributes != NULL);
       assert(bonus != NULL);

       tla_attribute_bonus_set(bonus, 5, 2, -1, 3);
       tla_attributes_add_bonus(attributes, bonus);

       // Effective values include the bonus...
       assert(tla_attributes_get_strength(attributes) == 6);
       assert(tla_attributes_get_agility(attributes) == 3);
       assert(tla_attributes_get_endurance(attributes) == 0);
       assert(tla_attributes_get_mind(attributes) == 4);

       // ...while the base values are left untouched.
       assert(tla_attributes_get_base_strength(attributes) == TLA_DEFAULT_ATTRIBUTE_VALUE);
       assert(tla_attributes_get_base_agility(attributes) == TLA_DEFAULT_ATTRIBUTE_VALUE);
       assert(tla_attributes_get_base_endurance(attributes) == TLA_DEFAULT_ATTRIBUTE_VALUE);
       assert(tla_attributes_get_base_mind(attributes) == TLA_DEFAULT_ATTRIBUTE_VALUE);

       tla_attributes_remove_bonus(attributes, bonus);

       assert(tla_attributes_get_strength(attributes) == TLA_DEFAULT_ATTRIBUTE_VALUE);
       assert(tla_attributes_get_agility(attributes) == TLA_DEFAULT_ATTRIBUTE_VALUE);
       assert(tla_attributes_get_endurance(attributes) == TLA_DEFAULT_ATTRIBUTE_VALUE);
       assert(tla_attributes_get_mind(attributes) == TLA_DEFAULT_ATTRIBUTE_VALUE);

       tla_attribute_bonus_destroy(bonus);
       tla_attributes_destroy(attributes);
}

/**
 * @brief Tests that removing a bonus after clamping cannot lose information.
 *
 * With base 1 and max 99, a +150 bonus shows 99. Removing the 60 above the
 * clamp must leave 91 (base 1 + remaining bonus 90), not drift downwards.
 */
static void test_attributes_bonus_remove_is_lossless(void)
{
       struct tla_attributes *attributes = tla_attributes_create();
       struct tla_attribute_bonus *bonus = tla_attribute_bonus_create();

       assert(attributes != NULL);
       assert(bonus != NULL);

       tla_attribute_bonus_set(bonus, 150, 150, 150, 150);
       tla_attributes_add_bonus(attributes, bonus);

       assert(tla_attributes_get_strength(attributes) == TLA_MAX_ATTRIBUTE_VALUE);
       assert(tla_attributes_get_agility(attributes) == TLA_MAX_ATTRIBUTE_VALUE);
       assert(tla_attributes_get_endurance(attributes) == TLA_MAX_ATTRIBUTE_VALUE);
       assert(tla_attributes_get_mind(attributes) == TLA_MAX_ATTRIBUTE_VALUE);

       tla_attribute_bonus_set(bonus, 60, 60, 60, 60);
       tla_attributes_remove_bonus(attributes, bonus);

       assert(tla_attributes_get_strength(attributes) == 91);
       assert(tla_attributes_get_agility(attributes) == 91);
       assert(tla_attributes_get_endurance(attributes) == 91);
       assert(tla_attributes_get_mind(attributes) == 91);

       tla_attribute_bonus_set(bonus, 90, 90, 90, 90);
       tla_attributes_remove_bonus(attributes, bonus);

       assert(tla_attributes_get_strength(attributes) == TLA_DEFAULT_ATTRIBUTE_VALUE);
       assert(tla_attributes_get_agility(attributes) == TLA_DEFAULT_ATTRIBUTE_VALUE);
       assert(tla_attributes_get_endurance(attributes) == TLA_DEFAULT_ATTRIBUTE_VALUE);
       assert(tla_attributes_get_mind(attributes) == TLA_DEFAULT_ATTRIBUTE_VALUE);

       tla_attribute_bonus_destroy(bonus);
       tla_attributes_destroy(attributes);
}

/**
 * @brief Tests whether attributes are clamped to the maximum allowed value.
 */
static void test_attributes_max_limit(void)
{
       struct tla_attributes *attributes = tla_attributes_create();
       struct tla_attribute_bonus *bonus = tla_attribute_bonus_create();

       assert(attributes != NULL);
       assert(bonus != NULL);

       tla_attribute_bonus_set(
           bonus,
           TLA_MAX_ATTRIBUTE_VALUE,
           TLA_MAX_ATTRIBUTE_VALUE,
           TLA_MAX_ATTRIBUTE_VALUE,
           TLA_MAX_ATTRIBUTE_VALUE);

       tla_attributes_add(attributes, bonus);

       assert(tla_attributes_get_strength(attributes) == TLA_MAX_ATTRIBUTE_VALUE);

       assert(tla_attributes_get_agility(attributes) == TLA_MAX_ATTRIBUTE_VALUE);

       assert(tla_attributes_get_endurance(attributes) == TLA_MAX_ATTRIBUTE_VALUE);

       assert(tla_attributes_get_mind(attributes) == TLA_MAX_ATTRIBUTE_VALUE);

       tla_attribute_bonus_destroy(bonus);
       tla_attributes_destroy(attributes);
}

/**
 * @brief Tests whether attributes are clamped to the minimum allowed value.
 */
static void test_attributes_min_limit(void)
{
       struct tla_attributes *attributes = tla_attributes_create();
       struct tla_attribute_bonus *bonus = tla_attribute_bonus_create();

       assert(attributes != NULL);
       assert(bonus != NULL);

       tla_attribute_bonus_set(
           bonus,
           TLA_MIN_ATTRIBUTE_VALUE - TLA_DEFAULT_ATTRIBUTE_VALUE,
           TLA_MIN_ATTRIBUTE_VALUE - TLA_DEFAULT_ATTRIBUTE_VALUE,
           TLA_MIN_ATTRIBUTE_VALUE - TLA_DEFAULT_ATTRIBUTE_VALUE,
           TLA_MIN_ATTRIBUTE_VALUE - TLA_DEFAULT_ATTRIBUTE_VALUE);

       tla_attributes_add(attributes, bonus);

       assert(tla_attributes_get_strength(attributes) == TLA_MIN_ATTRIBUTE_VALUE);

       assert(tla_attributes_get_agility(attributes) == TLA_MIN_ATTRIBUTE_VALUE);

       assert(tla_attributes_get_endurance(attributes) == TLA_MIN_ATTRIBUTE_VALUE);

       assert(tla_attributes_get_mind(attributes) == TLA_MIN_ATTRIBUTE_VALUE);

       tla_attribute_bonus_destroy(bonus);
       tla_attributes_destroy(attributes);
}

/**
 * @brief Tests whether getters handle NULL pointers safely.
 */
static void test_attributes_null_getters(void)
{
       assert(tla_attributes_get_strength(NULL) == 0);
       assert(tla_attributes_get_agility(NULL) == 0);
       assert(tla_attributes_get_endurance(NULL) == 0);
       assert(tla_attributes_get_mind(NULL) == 0);

       assert(tla_attributes_get_base_strength(NULL) == 0);
       assert(tla_attributes_get_base_agility(NULL) == 0);
       assert(tla_attributes_get_base_endurance(NULL) == 0);
       assert(tla_attributes_get_base_mind(NULL) == 0);
}

/**
 * @brief Tests whether bonus operations handle NULL pointers safely.
 */
static void test_attribute_bonus_null(void)
{
       tla_attribute_bonus_set(NULL, 5, 2, -1, 3);
       tla_attribute_bonus_destroy(NULL);
       tla_attributes_add(NULL, NULL);
       tla_attributes_add_bonus(NULL, NULL);
       tla_attributes_remove_bonus(NULL, NULL);
}

/**
 * @brief Runs all attribute tests.
 *
 * @return 0 if all tests pass.
 */
int main(void)
{
       test_attributes_create();
       test_attribute_bonus_create();
       test_attributes_add();
       test_attributes_bonus_is_separate_from_base();
       test_attributes_bonus_remove_is_lossless();
       test_attributes_max_limit();
       test_attributes_min_limit();
       test_attributes_null_getters();
       test_attribute_bonus_null();

       printf("All attribute tests passed!\n");

       return 0;
}
