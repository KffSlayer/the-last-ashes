/**
 * @file attributes.c
 * @brief Implements character attribute operations.
 *
 * Contains the private representation and internal logic for
 * creating, modifying, accessing and clamping character attributes.
 */

#include <tla/configs/attributes.h>
#include <tla/systems/attributes.h>

#include <stdlib.h>

/**
 * @brief Represents the internal character attributes structure.
 */
struct tla_attributes
{
    // Permanent values (character creation, level-ups). Stored unbounded and
    // clamped only when read, so a later subtraction cannot lose information.
    int base_strength;
    int base_agility;
    int base_endurance;
    int base_mind;

    // Temporary modifiers (equipment, buffs). Kept separate from the base so
    // adding and removing them is always exact.
    int bonus_strength;
    int bonus_agility;
    int bonus_endurance;
    int bonus_mind;
};

/**
 * @brief Represents the internal attribute bonus structure.
 */
struct tla_attribute_bonus
{
    int strength;
    int agility;
    int endurance;
    int mind;
};

/**
 * @brief Clamps an attribute value to the allowed range.
 *
 * @param value The attribute value to clamp.
 * @return The clamped attribute value.
 */
static int tla_attribute_clamp(int value)
{
    // Keep attributes within the game's allowed range.
    if (value < TLA_MIN_ATTRIBUTE_VALUE)
        return TLA_MIN_ATTRIBUTE_VALUE;

    if (value > TLA_MAX_ATTRIBUTE_VALUE)
        return TLA_MAX_ATTRIBUTE_VALUE;

    return value;
}

/**
 * @brief Combines a base value and its bonuses into the effective value.
 *
 * @param base Base attribute value.
 * @param bonus Accumulated temporary bonus.
 * @return The clamped effective value.
 */
static int tla_attribute_effective(int base, int bonus)
{
    return tla_attribute_clamp(base + bonus);
}

struct tla_attributes *tla_attributes_create(void)
{
    struct tla_attributes *attributes = malloc(sizeof(*attributes));

    if (attributes == NULL)
        return NULL;

    attributes->base_strength = TLA_DEFAULT_ATTRIBUTE_VALUE;
    attributes->base_agility = TLA_DEFAULT_ATTRIBUTE_VALUE;
    attributes->base_endurance = TLA_DEFAULT_ATTRIBUTE_VALUE;
    attributes->base_mind = TLA_DEFAULT_ATTRIBUTE_VALUE;

    attributes->bonus_strength = 0;
    attributes->bonus_agility = 0;
    attributes->bonus_endurance = 0;
    attributes->bonus_mind = 0;

    return attributes;
}

void tla_attributes_destroy(struct tla_attributes *attributes)
{
    free(attributes);
}

struct tla_attribute_bonus *tla_attribute_bonus_create(void)
{
    struct tla_attribute_bonus *bonus = malloc(sizeof(*bonus));

    if (bonus == NULL)
        return NULL;

    bonus->strength = 0;
    bonus->agility = 0;
    bonus->endurance = 0;
    bonus->mind = 0;

    return bonus;
}

void tla_attribute_bonus_destroy(struct tla_attribute_bonus *bonus)
{
    free(bonus);
}

void tla_attribute_bonus_set(struct tla_attribute_bonus *bonus, int strength, int agility, int endurance, int mind)
{
    if (bonus == NULL)
        return;

    bonus->strength = strength;
    bonus->agility = agility;
    bonus->endurance = endurance;
    bonus->mind = mind;
}

void tla_attributes_add(struct tla_attributes *attributes, const struct tla_attribute_bonus *bonus)
{
    if (attributes == NULL || bonus == NULL)
        return;

    // Permanent growth: keep the raw value and clamp on read so a later
    // subtraction restores the exact original value.
    attributes->base_strength += bonus->strength;
    attributes->base_agility += bonus->agility;
    attributes->base_endurance += bonus->endurance;
    attributes->base_mind += bonus->mind;
}

void tla_attributes_add_bonus(struct tla_attributes *attributes, const struct tla_attribute_bonus *bonus)
{
    if (attributes == NULL || bonus == NULL)
        return;

    attributes->bonus_strength += bonus->strength;
    attributes->bonus_agility += bonus->agility;
    attributes->bonus_endurance += bonus->endurance;
    attributes->bonus_mind += bonus->mind;
}

void tla_attributes_remove_bonus(struct tla_attributes *attributes, const struct tla_attribute_bonus *bonus)
{
    if (attributes == NULL || bonus == NULL)
        return;

    attributes->bonus_strength -= bonus->strength;
    attributes->bonus_agility -= bonus->agility;
    attributes->bonus_endurance -= bonus->endurance;
    attributes->bonus_mind -= bonus->mind;
}

int tla_attributes_get_base_strength(const struct tla_attributes *attributes)
{
    return attributes != NULL ? attributes->base_strength : 0;
}

int tla_attributes_get_base_agility(const struct tla_attributes *attributes)
{
    return attributes != NULL ? attributes->base_agility : 0;
}

int tla_attributes_get_base_endurance(const struct tla_attributes *attributes)
{
    return attributes != NULL ? attributes->base_endurance : 0;
}

int tla_attributes_get_base_mind(const struct tla_attributes *attributes)
{
    return attributes != NULL ? attributes->base_mind : 0;
}

int tla_attributes_get_strength(const struct tla_attributes *attributes)
{
    if (attributes == NULL)
        return 0;

    return tla_attribute_effective(attributes->base_strength, attributes->bonus_strength);
}

int tla_attributes_get_agility(const struct tla_attributes *attributes)
{
    if (attributes == NULL)
        return 0;

    return tla_attribute_effective(attributes->base_agility, attributes->bonus_agility);
}

int tla_attributes_get_endurance(const struct tla_attributes *attributes)
{
    if (attributes == NULL)
        return 0;

    return tla_attribute_effective(attributes->base_endurance, attributes->bonus_endurance);
}

int tla_attributes_get_mind(const struct tla_attributes *attributes)
{
    if (attributes == NULL)
        return 0;

    return tla_attribute_effective(attributes->base_mind, attributes->bonus_mind);
}
