/**
 * @file attributes.h
 * @brief Defines the public interface for character attributes.
 *
 * This module provides operations for creating, accessing,
 * modifying and destroying character attributes and bonuses.
 */

#ifndef TLA_SYSTEMS_ATTRIBUTES_H
#define TLA_SYSTEMS_ATTRIBUTES_H

/**
 * @brief Represents an opaque character attributes structure.
 */
struct tla_attributes;

/**
 * @brief Represents an opaque attribute bonus structure.
 */
struct tla_attribute_bonus;

/**
 * @brief Creates and initializes a character attributes structure.
 *
 * @return Pointer to the created structure, or NULL on failure.
 */
struct tla_attributes *tla_attributes_create(void);

/**
 * @brief Releases the memory allocated for an attributes structure.
 *
 * @param attributes Pointer to the attributes structure.
 */
void tla_attributes_destroy(struct tla_attributes *attributes);

/**
 * @brief Creates an attribute bonus structure.
 *
 * @return Pointer to the created structure, or NULL on failure.
 */
struct tla_attribute_bonus *tla_attribute_bonus_create(void);

/**
 * @brief Releases the memory allocated for an attribute bonus structure.
 *
 * @param bonus Pointer to the bonus structure.
 */
void tla_attribute_bonus_destroy(struct tla_attribute_bonus *bonus);

/**
 * @brief Sets the values of an attribute bonus.
 *
 * @param bonus Pointer to the bonus structure.
 * @param strength Strength bonus.
 * @param agility Agility bonus.
 * @param endurance Endurance bonus.
 * @param mind Mind bonus.
 */
void tla_attribute_bonus_set(struct tla_attribute_bonus *bonus, int strength, int agility, int endurance, int mind);

/**
 * @brief Permanently increases the base attributes.
 *
 * Intended for character creation and level-ups, where the change is part of
 * the character's permanent growth. Use tla_attributes_add_bonus for temporary
 * modifiers such as equipment or buffs.
 *
 * The base values are stored as-is and only clamped when read through the
 * effective getters, so a later subtraction cannot lose information that was
 * cut off by a previous clamp.
 *
 * @param attributes Pointer to the attributes structure to modify.
 * @param bonus Pointer to the base attribute increase to apply.
 */
void tla_attributes_add(struct tla_attributes *attributes, const struct tla_attribute_bonus *bonus);

/**
 * @brief Adds a temporary bonus to the derived attributes.
 *
 * Bonuses are stored separately from the base attributes. Removing a bonus is
 * therefore always an exact inverse of adding it, even if the derived value was
 * clamped in the meantime. Use this for equipment, buffs and debuffs.
 *
 * @param attributes Pointer to the attributes structure to modify.
 * @param bonus Pointer to the bonus attributes to add.
 */
void tla_attributes_add_bonus(struct tla_attributes *attributes, const struct tla_attribute_bonus *bonus);

/**
 * @brief Removes a temporary bonus previously added with tla_attributes_add_bonus.
 *
 * @param attributes Pointer to the attributes structure to modify.
 * @param bonus Pointer to the bonus attributes to remove.
 */
void tla_attributes_remove_bonus(struct tla_attributes *attributes, const struct tla_attribute_bonus *bonus);

/**
 * @brief Returns the character's base strength, ignoring bonuses.
 *
 * @param attributes Pointer to the attributes structure.
 * @return Base strength value.
 */
int tla_attributes_get_base_strength(const struct tla_attributes *attributes);

/**
 * @brief Returns the character's base agility, ignoring bonuses.
 *
 * @param attributes Pointer to the attributes structure.
 * @return Base agility value.
 */
int tla_attributes_get_base_agility(const struct tla_attributes *attributes);

/**
 * @brief Returns the character's base endurance, ignoring bonuses.
 *
 * @param attributes Pointer to the attributes structure.
 * @return Base endurance value.
 */
int tla_attributes_get_base_endurance(const struct tla_attributes *attributes);

/**
 * @brief Returns the character's base mind, ignoring bonuses.
 *
 * @param attributes Pointer to the attributes structure.
 * @return Base mind value.
 */
int tla_attributes_get_base_mind(const struct tla_attributes *attributes);

/**
 * @brief Returns the character's effective strength (base + bonuses, clamped).
 *
 * @param attributes Pointer to the attributes structure.
 * @return Strength value.
 */
int tla_attributes_get_strength(const struct tla_attributes *attributes);

/**
 * @brief Returns the character's effective agility (base + bonuses, clamped).
 *
 * @param attributes Pointer to the attributes structure.
 * @return Agility value.
 */
int tla_attributes_get_agility(const struct tla_attributes *attributes);

/**
 * @brief Returns the character's effective endurance (base + bonuses, clamped).
 *
 * @param attributes Pointer to the attributes structure.
 * @return Endurance value.
 */
int tla_attributes_get_endurance(const struct tla_attributes *attributes);

/**
 * @brief Returns the character's effective mind (base + bonuses, clamped).
 *
 * @param attributes Pointer to the attributes structure.
 * @return Mind value.
 */
int tla_attributes_get_mind(const struct tla_attributes *attributes);

#endif
